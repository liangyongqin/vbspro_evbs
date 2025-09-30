// Copyright 2016 Proyectos y Sistemas de Mantenimiento SL (eProsima).
//
// Licensed under the Apache License, Version 2.0 (the "License");
// you may not use this file except in compliance with the License.
// You may obtain a copy of the License at
//
//     http://www.apache.org/licenses/LICENSE-2.0
//
// Unless required by applicable law or agreed to in writing, software
// distributed under the License is distributed on an "AS IS" BASIS,
// WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
// See the License for the specific language governing permissions and
// limitations under the License.
// ------------------------------------------------------------------
// Modification history:
// feature: Unified Transport Abstraction Layer Unified Transport Abstraction Layer
// ------------------------------------------------------------------

#include "UDSStreamTransportInterface.h"
#include <transport/TransportFactory.hpp>
#include <deps/common/System.h>
#include "UDSStreamChannelResource.h"
#include "UDSStreamAcceptor.h"
#include "UDSStreamSenderResource.hpp"
#include <transport/UDSStreamTransportDescriptor.h>

#include <arpa/inet.h>
#include <deps/common/IPLocator.h>

#include <utility>
#include <cstring>
#include <algorithm>
#include <chrono>
#include <thread>

#include <asio.hpp>
#include <asio/steady_timer.hpp>
#include <elog/Log.hpp>
#include <ertps/utils/LocatorAlias.h>

using namespace std;
using namespace asio;

namespace vbs {
namespace transport {
using octet = ertps::rtps::octet;
using IPLocator = ertps::rtps::IPLocator;
using SenderResource = vbs::transport::SenderResource;
using PortParameters = vbsutil::xmlparser::PortParameters;
using IPFinder = vbsutil::xmlparser::IPFinder;
using Log = vbsutil::elog::Log;

TransportInterface* UDSStreamTransportDescriptor::create_transport() const {
    try {
        return new UDSStreamTransportInterface(*this);
    } catch (const asio::invalid_service_owner& e) {
        elogError(IP_LOCATOR, RetCode_t::RETCODE_BAD_PARAMETER,
                  "new UDSStreamTransport(*this) catch invalid_service_owner: " << e.what());
        return nullptr;
    } catch (const asio::system_error& e) {
        elogError(IP_LOCATOR, RetCode_t::RETCODE_ERROR,
                  "new UDSStreamTransport(*this) catch system_error: " << e.what());
        return nullptr;
    } catch (const asio::service_already_exists& e) {
        elogError(IP_LOCATOR, RetCode_t::RETCODE_PRECONDITION_NOT_MET,
                  "new UDSStreamTransport(*this) catch asio::service_already_exists: " << e.what());
        return nullptr;
    } catch (const std::exception& e) {
        elogError(IP_LOCATOR, RetCode_t::RETCODE_ERROR,
                  "new UDSStreamTransport(*this) catch other error: " << e.what());
        return nullptr;
    }
}

TransmitorType UDSStreamTransportDescriptor::get_type() const {
    return TransmitorType::TRANSMITOR_TYPE_UDS_STREAM;
}

UDSStreamTransportInterface::UDSStreamTransportInterface(const UDSStreamTransportDescriptor& descriptor)
    : TransportInterface(LOCATOR_KIND_UDS_STREAM), configuration_(descriptor) {}

UDSStreamTransportInterface::~UDSStreamTransportInterface() {
    try {
        clean();
    } catch (const std::exception& e) {
        logError(UDSSTREAM, "Exception caught in destructor clean(): " << e.what());
    } catch (...) {
        logError(UDSSTREAM, "Unknown exception caught in destructor clean()");
    }
}

bool UDSStreamTransportInterface::is_locator_allowed(const Locator& locator) const {
    return (locator.kind == LOCATOR_KIND_UDS_STREAM);
}

void UDSStreamTransportInterface::clean() {
    // assert(receiver_resources_.size() == 0);
    alive_.store(false);
    logDebug(UDSSTREAM, "UDSStreamTransportInterface clean alive_:" << alive_.load());
    {
        std::unique_lock<std::mutex> scopedLock(send_resources_mutex_);
        logDebug(UDSSTREAM, "Clean channel_resources_ send_resources_mutex_ get lock");
        for (auto it = channel_resources_.begin(); it != channel_resources_.end();) {
            it->second->disconnect();
            it->second->clear();
            std::string path = IPLocator::getPathFromLocator(it->first);
            it = channel_resources_.erase(it);
            logDebug(UDSSTREAM, "Clean channel_resources_ disconnect:" << path << " success, channel_resources_ size:"
                                                                       << channel_resources_.size());
        }
        logDebug(UDSSTREAM, "Clean channel_resources_ send_resources_mutex_ unlock");
    }
    if (io_service_thread_) {
        io_service_.stop();
        io_service_thread_->join();
        io_service_thread_ = nullptr;
        logDebug(UDSSTREAM, "io_service_thread_ join success");
    }
}

bool UDSStreamTransportInterface::CloseInputChannel(const Locator& locator) {
    bool bClosed = false;
    {
        std::unique_lock<std::mutex> scopedLock(acceptors_mutex_);
        auto acceptor = acceptors_.find(locator);
        if (acceptor != acceptors_.end()) {
            // acceptor->second->cancel();
            // acceptor->second->close();
            acceptors_.erase(acceptor);
            // acceptors_[locator] = nullptr;

            logDebug(UDSSTREAM,
                     "CloseInputChannel acceptors_ erase:" << IPLocator::getPathFromLocator(locator) << " success");
        }
    }

    {
        std::unique_lock<std::mutex> scopedLock(receiver_resources_mutex_);
        std::string path = IPLocator::getPathFromLocator(locator);
        auto receiverIt = receiver_resources_.find(path);
        if (receiverIt != receiver_resources_.end()) {
            bClosed = true;
            (void)receiver_resources_.erase(receiverIt);
            logDebug(UDSSTREAM, "CloseInputChannel receiver_resources_ erase:" << path << " success");
        }
    }

    // TODO 清理channel_resources_
    return bClosed;
}

void UDSStreamTransportInterface::CloseOutputChannel(std::shared_ptr<UDSStreamChannelResource>& channel) {
    Locator physical_locator = channel->remote_locator();
    channel.reset();  //释放智能指针
    logDebug(UDSSTREAM, "CloseOutputChannel channel reset success");
    std::unique_lock<std::mutex> scopedLock(send_resources_mutex_);
    logDebug(UDSSTREAM, "CloseOutputChannel send_resources_mutex_ get lock success");

    auto channel_resource = channel_resources_.find(physical_locator);
    if (channel_resource != channel_resources_.end()) {
        channel_resource->second->disconnect();
        channel_resource->second->clear();
        logDebug(UDSSTREAM, "UDSStreamChannelResource status:" << channel_resource->second->connection_status());
        channel_resources_.erase(channel_resource);
        logDebug(UDSSTREAM, "CloseOutputChannel:" << IPLocator::getPathFromLocator(physical_locator) << " success");
    } else {
        logDebug(UDSSTREAM, "CloseOutputChannel:" << IPLocator::getPathFromLocator(physical_locator) << " failed"
                                                  << "channel resource size:" << channel_resources_.size());
        //遍历channel_resources_，并打印
        for (auto it = channel_resources_.begin(); it != channel_resources_.end(); ++it) {
            logDebug(UDSSTREAM, "CloseOutputChannel channel_resources_:" << IPLocator::getPathFromLocator(it->first));
        }
    }
}

bool UDSStreamTransportInterface::IsLocatorSupported(const Locator& locator) const {
    return locator.kind == transport_kind_;
}

bool UDSStreamTransportInterface::is_input_path_open(std::string path) const {
    std::unique_lock<std::mutex> scopedLock(receiver_resources_mutex_);
    return receiver_resources_.find(path) != receiver_resources_.end();
}

bool UDSStreamTransportInterface::IsInputChannelOpen(const Locator& locator) const {
    return IsLocatorSupported(locator) && is_input_path_open(IPLocator::getPathFromLocator(locator));
}

bool UDSStreamTransportInterface::OpenOutputChannel(
    std::map<Locator_t, std::shared_ptr<SenderResource>>& send_resource_map, const Locator_t& remote_locator,
    Locator_t& local_locator) {
    if (!IsLocatorSupported(remote_locator)) {
        return false;
    }
    bool success = false;
    std::string path = IPLocator::getPathFromLocator(remote_locator);
    if (path.size() != 0) {
        // We try to find a SenderResource that can be reuse to this locator.
        // Note: This is done in this level because if we do in NetworkFactory level, we have to
        // mantain what transport already reuses a SenderResource.
        auto sender_resource = send_resource_map.find(remote_locator);
        if (sender_resource != send_resource_map.end()) {
            UDSStreamSenderResource* uds_sender_resource =
                UDSStreamSenderResource::cast(*this, sender_resource->second.get());

            if (uds_sender_resource && remote_locator == uds_sender_resource->channel()->remote_locator()) {
                //  当前传进来的locator与需要发送过去的locator匹配上了
                auto existing_channel = channel_resources_.find(remote_locator);
                // 存在当前这个信道，但是存在的这个信道不是当前这个信道
                if (existing_channel != channel_resources_.end() &&
                    existing_channel->second != uds_sender_resource->channel()) {
                    // Disconnect the old channel
                    existing_channel->second->disconnect();
                    existing_channel->second->clear();
                    // Update sender resource with new channel
                    existing_channel->second = uds_sender_resource->channel();
                }
                local_locator = uds_sender_resource->channel()->locator();
                //TODO uds_sender_resource->channel()存在，但是channel_resources_中没有该channel？
                return true;
            }
        }

        // At this point, if there no SenderResource to reuse, the channel was created for reception
        // (through an acceptor) or we have to create a new one.

        std::unique_lock<std::mutex> scopedLock(send_resources_mutex_);
        logDebug(UDSSTREAM, "Called to OpenOutputChannel, TODO only the path is useful, (remote_locator: "
                                << IPLocator::getPathFromLocator(remote_locator)
                                << "; local_locator: " << IPLocator::getPathFromLocator(local_locator) << ")");

        auto channel_resource = channel_resources_.find(remote_locator);

        std::shared_ptr<UDSStreamChannelResource> channel;

        if (channel_resource != channel_resources_.end()) {  //发送资源找不到，从接收资源map中找
            channel = channel_resource->second;
            success = true;
        } else {  //找不到就创建
            // Create output channel
            logDebug(OpenOutputChannel, "OpenOutputChannel (path: " << IPLocator::getPathFromLocator(remote_locator)
                                                                    << "; "
                                                                    << ")");

            //TODO local locator need deal
            channel.reset(new UDSStreamChannelResource(this, io_service_, local_locator, remote_locator,
                                                       configuration()->maxMessageSize));
            success = channel->connect(channel);
        }
        if (success) {  //最后加进去的key是还有搜索的key都是remote_locator
            channel_resources_[remote_locator] = channel;
            send_resource_map[remote_locator] =
                std::shared_ptr<SenderResource>(new UDSStreamSenderResource(*this, channel));
            local_locator = channel->locator();
            logInfo(UDSSTREAM, "OpenOutputChannel success, local_locator: "
                                   << IPLocator::getPathFromLocator(local_locator)
                                   << " remote_locator: " << IPLocator::getPathFromLocator(remote_locator));
        } else {
            logError(UDSSTREAM, "OpenOutputChannel failed, local_locator: "
                                    << IPLocator::getPathFromLocator(local_locator)
                                    << " remote_locator: " << IPLocator::getPathFromLocator(remote_locator));
        }
    } else {
        logError(UDSSTREAM, "OpenOutputChannel path size is 0");
    }
    return success;
}

const UDSStreamTransportDescriptor* UDSStreamTransportInterface::configuration() const {
    return &configuration_;
}

UDSStreamTransportDescriptor* UDSStreamTransportInterface::configuration() {
    return &configuration_;
}

bool UDSStreamTransportInterface::OpenInputChannel(const Locator& locator, std::shared_ptr<ReceiverResource> receiver,
                                                   uint32_t) {
    bool success = false;
    if (IsLocatorSupported(locator)) {
        std::string path = IPLocator::getPathFromLocator(locator);
        //如果没有配置listening_paths，则是client模式
        if (configuration()->listening_paths.empty()) {
            //查看channel的状态
            std::unique_lock<std::mutex> scopedLock(send_resources_mutex_);
            auto it = channel_resources_.begin();
            for (; it != channel_resources_.end(); ++it) {
                if (it->second->locator() == locator) {
                    if (it->second->connection_status() ==
                        UDSStreamChannelResource::UDSConnectionStatus::eDisconnected) {
                        return success;
                    } else {
                        logInfo(UDSSTREAM, "OpenInputChannel channel_resource is connected");
                        break;
                    }
                }
            }

            if (it == channel_resources_.end()) {
                logError(UDSSTREAM, "OpenInputChannel channel_resource not found");
                return success;
            }
        }

        if (!is_input_path_open(path)) {
            success = true;
            {
                std::unique_lock<std::mutex> scopedLock(receiver_resources_mutex_);
                receiver_resources_[path] = std::move(receiver);
            }

            logDebug(UDSSTREAM, " OpenInputChannel (path: " << IPLocator::getPathFromLocator(locator) << ")");
        }

        // (void)create_acceptor_socket(locator);
        for (std::string p : configuration()->listening_paths) {
            Locator locator_tmp;
            IPLocator::setPathToLocator(p, locator_tmp);
            (void)create_acceptor_socket(locator_tmp);
        }
    }
    return success;
}

bool UDSStreamTransportInterface::create_acceptor_socket(const Locator& locator) {
    try {
        std::unique_lock<std::mutex> scopedLock(acceptors_mutex_);
        std::string path = std::string(reinterpret_cast<const char*>(locator.address));
        if (std::remove(path.c_str()) != 0 && errno != ENOENT) {
            logError(UDSSTREAM, "Failed to remove socket file: " << path << ", error: " << strerror(errno));
            return false;
        }
        std::shared_ptr<UDSStreamAcceptor> acceptor = std::make_shared<UDSStreamAcceptor>(io_service_, locator);
        acceptors_[locator] = acceptor;
        acceptor->accept(this);
        logDebug(UDSSTREAM, " OpenAndBindInput (path: " << IPLocator::getPathFromLocator(locator) << ")");
    } catch (asio::system_error const& e) {
        (void)e;
        logError(UDSSTREAM, "udsTransport system_error binding at path: (" << IPLocator::getPathFromLocator(locator)
                                                                           << ")"
                                                                           << " with msg: " << e.what());
        return false;
    } catch (const asio::error_code& code) {
        (void)code;
        logError(UDSSTREAM, "udsTransport error_code binding at path: (" << IPLocator::getPathFromLocator(locator)
                                                                         << ")"
                                                                         << " with code: " << code);
        return false;
    }

    return true;
}

void UDSStreamTransportInterface::set_receive_buffer_size(uint32_t size) {
    configuration_.receiveBufferSize = size;
}

void UDSStreamTransportInterface::set_send_buffer_size(uint32_t size) {
    configuration_.sendBufferSize = size;
}

bool UDSStreamTransportInterface::init() {
    if ((configuration()->sendBufferSize == 0) || (configuration()->receiveBufferSize == 0)) {
        // Check system buffer sizes.
        asio::local::stream_protocol::socket socket(io_service_);
        socket.open(asio::local::stream_protocol());

        if (configuration()->sendBufferSize == 0) {
            socket_base::send_buffer_size option;
            socket.get_option(option);
            set_send_buffer_size(option.value());

            if (configuration()->sendBufferSize < s_minimumSocketBuffer) {
                set_send_buffer_size(s_minimumSocketBuffer);
            }
        }

        if (configuration()->receiveBufferSize == 0) {
            socket_base::receive_buffer_size option;
            socket.get_option(option);
            set_receive_buffer_size(option.value());

            if (configuration()->receiveBufferSize < s_minimumSocketBuffer) {
                set_receive_buffer_size(s_minimumSocketBuffer);
            }
        }

        socket.close();
    }

    if (configuration()->maxMessageSize > s_maximumMessageSize) {
        logError(UDSSTREAM, "maxMessageSize cannot be greater than 65000");
        return false;
    }

    if (configuration()->maxMessageSize > configuration()->sendBufferSize) {
        logError(UDSSTREAM, "maxMessageSize cannot be greater than send_buffer_size");
        return false;
    }

    if (configuration()->maxMessageSize > configuration()->receiveBufferSize) {
        logError(UDSSTREAM, "maxMessageSize cannot be greater than receive_buffer_size");
        return false;
    }

    // TODO(Ricardo) Create an event that update this list.
    // get_ips(current_interfaces_);

    auto ioServiceFunction = [&]() {
#if ASIO_VERSION >= 101200
        asio::executor_work_guard<asio::io_service::executor_type> work(io_service_.get_executor());
#else
        io_service::work work(io_service_);
#endif  // if ASIO_VERSION >= 101200
        (void)io_service_.run();
    };
    io_service_thread_ = std::make_shared<std::thread>(ioServiceFunction);

    return true;
}

bool UDSStreamTransportInterface::DoInputLocatorsMatch(const Locator& l, const Locator& r) const {
    return IPLocator::getPathFromLocator(l) == IPLocator::getPathFromLocator(r);
}

bool receive_header(std::shared_ptr<UDSStreamChannelResource>& channel, RTCPHeader& rtcp_header, octet* receive_buffer,
                    uint32_t& receive_buffer_capacity, size_t& body_length, asio::error_code& ec) {

    if (rtcp_header.get_length() == 0 || rtcp_header.get_length() < RTCP_HEADER_MIN_SIZE ||
        receive_buffer_capacity < rtcp_header.get_length()) {
        return false;
    }

    octet* read_pos = receive_buffer;
    (void)memset(read_pos, 0, rtcp_header.get_length());
    size_t bytes_needed = RTCP_HEADER_ID_SIZE;

    logInfo(UDSSTREAM, "rtcp header: " << std::hex << std::setw(2) << std::setfill('0')
                                       << static_cast<int>(static_cast<unsigned char>(rtcp_header.get_rtcp()[0])) << " "
                                       << static_cast<int>(static_cast<unsigned char>(rtcp_header.get_rtcp()[1])) << " "
                                       << static_cast<int>(static_cast<unsigned char>(rtcp_header.get_rtcp()[2])) << " "
                                       << static_cast<int>(static_cast<unsigned char>(rtcp_header.get_rtcp()[3])));

    // Wait for sync
    while (bytes_needed > 0) {
        size_t bytes_read = channel->read(read_pos, bytes_needed, ec);
        if (bytes_read > 0) {
            logDebug(UDSSTREAM,
                     "rtcp header: " << std::hex << std::setw(2) << std::setfill('0')
                                     << static_cast<int>(static_cast<unsigned char>(receive_buffer[0])) << " "
                                     << static_cast<int>(static_cast<unsigned char>(receive_buffer[1])) << " "
                                     << static_cast<int>(static_cast<unsigned char>(receive_buffer[2])) << " "
                                     << static_cast<int>(static_cast<unsigned char>(receive_buffer[3])));
            read_pos += bytes_read;
            bytes_needed -= bytes_read;
            if (0 == bytes_needed) {
                size_t skip =  // Text   Next possible match   Skip to next match
                    (receive_buffer[0] != rtcp_header.get_rtcp()[0]) ? 1 :  // X---   XRTCP                 1
                        (receive_buffer[1] != rtcp_header.get_rtcp()[1]) ? 1
                                                                         :  // RX--   RRTCP                 1
                        (receive_buffer[2] != rtcp_header.get_rtcp()[2]) ? 2
                                                                         :  // RTX-   RTRTCP                2
                        (receive_buffer[3] != rtcp_header.get_rtcp()[3]) ? 3
                                                                         : 0;  // RTCX   RTCRTCP               3

                if (skip) {
                    logInfo(UDSSTREAM, "skip: " << skip);
                    (void)memmove(receive_buffer, &receive_buffer[skip], RTCP_HEADER_ID_SIZE - skip);
                }

                read_pos -= skip;
                bytes_needed = skip;
            }
        } else if (ec) {
            return false;
        } else if (!channel->connection_status()) {
            logError(UDSSTREAM, "Channel disconnected while reading RTCP header");
            return false;
        }
    }

    bytes_needed = rtcp_header.get_length() - RTCP_HEADER_ID_SIZE;
    while (bytes_needed > 0) {
        size_t bytes_read = channel->read(read_pos, bytes_needed, ec);
        if (bytes_read > 0) {
            read_pos += bytes_read;
            bytes_needed -= bytes_read;
        } else if (ec) {
            return false;
        } else if (!channel->connection_status()) {
            return false;
        }
    }

    //TODO 解析rtcp_header
    body_length = *reinterpret_cast<uint32_t*>(receive_buffer + rtcp_header.get_offset());

    logInfo(UDSSTREAM, "rtcp_header body_length: " << body_length);

    if (!rtcp_header.is_used_default_header()) {
        // 如果使用自定义的header，需要将头部上传到用户态
        receive_buffer_capacity -= rtcp_header.get_length();
    }
    return true;
}

void UDSStreamTransportInterface::close_uds_socket(std::shared_ptr<UDSStreamChannelResource>& channel) {
    channel->disconnect();
    channel->change_status(UDSStreamChannelResource::UDSConnectionStatus::eDisconnected);
}

bool UDSStreamTransportInterface::read_body(ertps::rtps::octet* receive_buffer, uint32_t receive_buffer_capacity,
                                            uint32_t* bytes_received,
                                            std::shared_ptr<UDSStreamChannelResource>& channel, std::size_t body_size) {
    (void)receive_buffer_capacity;
    asio::error_code ec;

    *bytes_received = channel->read(receive_buffer, body_size, ec);

    if (ec) {
        logWarning(UDSSTREAM, "Error reading RTCP body: " << ec.message());
        return false;
    } else if (*bytes_received != body_size) {
        logError(UDSSTREAM, "Bad RTCP body size: " << *bytes_received << " (expected: " << body_size << ")");
        return false;
    }

    return true;
}

bool UDSStreamTransportInterface::Receive(std::shared_ptr<UDSStreamChannelResource>& channel,
                                          ertps::rtps::octet* receive_buffer, uint32_t receive_buffer_capacity,
                                          uint32_t& receive_buffer_size, Locator& remote_locator,
                                          RTCPHeader& rtcp_header) {

    (void)remote_locator;
    bool success = false;
    size_t body_size;

    try {
        success = true;

        // Read the header
        // octet header[TCPHEADER_SIZE];
        // TCPHeader tcp_header;
        asio::error_code ec;

        bool header_found = false;

        do {
            header_found = receive_header(channel, rtcp_header, receive_buffer, receive_buffer_capacity, body_size, ec);
        } while (!header_found && !ec && channel->connection_status());

        if (ec) {
            if (ec != asio::error::eof) {
                logWarning(DEBUG, "Failed to read TCP header: " << ec.message());
            }
            close_uds_socket(channel);
            success = false;
        } else if (!channel->connection_status()) {
            logWarning(DEBUG, "Failed to read TCP header: channel disconnected while reading.");
            success = false;
            close_uds_socket(channel);
        } else {

            // size_t body_size = tcp_header.length - static_cast<uint32_t>(TCPHeader::size());
            if (body_size > receive_buffer_capacity) {
                logError(UDSSTREAM_MSG_IN, "Size of incoming UDS message is bigger than buffer capacity: "
                                               << static_cast<uint32_t>(body_size) << " vs. " << receive_buffer_capacity
                                               << ". "
                                               << "The full message will be dropped.");
                success = false;
                // Drop the message
                size_t to_read = body_size;
                size_t read_block = receive_buffer_capacity;
                uint32_t readed;
                while (read_block > 0) {
                    (void)read_body(receive_buffer, receive_buffer_capacity, &readed, channel, read_block);
                    to_read -= readed;
                    read_block = (to_read >= receive_buffer_capacity) ? receive_buffer_capacity : to_read;
                }
            } else {
                if (!rtcp_header.is_used_default_header()) {
                    // 偏移receive_buffer的地址
                    receive_buffer += rtcp_header.get_length();
                }

                success = read_body(receive_buffer, receive_buffer_capacity, &receive_buffer_size, channel, body_size);
                // Error message already shown by read_body method.
                if (!rtcp_header.is_used_default_header()) {
                    // 偏移receive_buffer的地址
                    receive_buffer_size += rtcp_header.get_length();
                }
            }
        }
    } catch (const asio::error_code& code) {
        if ((code == asio::error::eof) || (code == asio::error::connection_reset)) {
            // Close the channel
            logError(UDSSTREAM_MSG_IN, "ASIO [RECEIVE]: " << code.message());
            // channel->ConnectionLost();
            close_uds_socket(channel);
        }
        success = false;
    } catch (const asio::system_error& error) {
        (void)error;
        // Close the channel
        logError(UDSSTREAM_MSG_IN, "ASIO SYSTEM_ERROR [RECEIVE]: " << error.what());
        // channel->ConnectionLost();
        close_uds_socket(channel);
        success = false;
    }

    success = success && receive_buffer_size > 0;

    return success;
}

bool UDSStreamTransportInterface::send(ertps::rtps::octet* send_buffer, uint32_t send_buffer_size,
                                       std::shared_ptr<UDSStreamChannelResource>& channel,
                                       ertps::rtps::LocatorsIterator* destination_locators_begin,
                                       ertps::rtps::LocatorsIterator* destination_locators_end) {
    ertps::rtps::LocatorsIterator& it = *destination_locators_begin;

    bool ret = true;

    while (it != *destination_locators_end) {
        if (IsLocatorSupported(*it)) {
            ret &= send(send_buffer, send_buffer_size, channel, *it);
        }

        ++it;
    }

    return ret;
}

bool UDSStreamTransportInterface::send(ertps::rtps::octet* send_buffer, uint32_t send_buffer_size,
                                       std::shared_ptr<UDSStreamChannelResource>& channel,
                                       const Locator& remote_locator) {
    bool locator_mismatch = false;
    Locator channel_remote_locator = channel->remote_locator();
    octet* header = nullptr;
    size_t header_size = 0;
    size_t need_send_size = send_buffer_size;
    TCPHeader tcp_header;

    if (channel_remote_locator != remote_locator) {
        locator_mismatch = true;  //未匹配上
    }

    if (locator_mismatch || send_buffer_size > configuration()->sendBufferSize) {

        logWarning(UDSSTREAM,
                   "SEND [UDSSTREAM] Failed: Not connect: " << IPLocator::getPathFromLocator(remote_locator));
        return false;
    }

    if (send_buffer_size <= 0) {
        logWarning(UDSSTREAM, "send_buffer_size is too small:" << send_buffer_size);
        return false;
    }

    if (!configuration()->rtcp_header_.is_used_default_header()) {
        if (send_buffer_size < configuration()->rtcp_header_.get_length()) {
            logWarning(UDSSTREAM, "send_buffer_size is too small:" << send_buffer_size << "  header_size:"
                                                                   << configuration()->rtcp_header_.get_length());
            return false;
        }
    }

    bool success = false;
    if (channel->connection_established()) {
        if (configuration()->rtcp_header_.is_used_default_header()) {
            tcp_header.set_length(send_buffer_size);
            header = tcp_header.address();
            header_size = tcp_header.size();
            need_send_size = send_buffer_size + header_size;
        }
        {
            asio::error_code ec;
            size_t sent = channel->send(header, header_size, send_buffer, send_buffer_size, ec);

            if (sent != need_send_size || ec) {
                logWarning(DEBUG, "Failed to send UDS message (" << sent << " of " << need_send_size
                                                                 << " b): " << ec.message());
                success = false;
            } else {
                success = true;
            }
        }
    }
    return success;
}

bool UDSStreamTransportInterface::async_send(octet* send_buffer, uint32_t send_buffer_size,
                                             std::shared_ptr<UDSStreamChannelResource>& channel,
                                             ertps::rtps::LocatorsIterator* destination_locators_begin,
                                             ertps::rtps::LocatorsIterator* destination_locators_end,
                                             AsyncSendHandler handler) {
    ertps::rtps::LocatorsIterator& it = *destination_locators_begin;

    bool ret = true;

    while (it != *destination_locators_end) {
        if (IsLocatorSupported(*it)) {
            ret &= async_send(send_buffer, send_buffer_size, channel, *it, handler);
        }

        ++it;
    }

    return ret;
}

bool UDSStreamTransportInterface::async_send(ertps::rtps::octet* send_buffer, uint32_t send_buffer_size,
                                             std::shared_ptr<UDSStreamChannelResource>& channel,
                                             const Locator& remote_locator, AsyncSendHandler handler) {
    bool locator_mismatch = false;
    Locator channel_remote_locator = channel->remote_locator();
    octet* header = nullptr;
    size_t header_size = 0;
    TCPHeader tcp_header;
    if (channel_remote_locator != remote_locator) {
        locator_mismatch = true;
    }

    if (locator_mismatch || send_buffer_size > configuration()->sendBufferSize) {

        logWarning(UDSSTREAM,
                   "SEND [UDSSTREAM] Failed: Not connect: " << IPLocator::getPathFromLocator(remote_locator));
        return false;
    }

    if (send_buffer_size <= 0) {
        logWarning(UDSSTREAM, "send_buffer_size is too small:" << send_buffer_size);
        return false;
    }

    if (!configuration()->rtcp_header_.is_used_default_header()) {
        if (send_buffer_size < configuration()->rtcp_header_.get_length()) {
            logWarning(UDSSTREAM, "send_buffer_size is too small:" << send_buffer_size << "  header_size:"
                                                                   << configuration()->rtcp_header_.get_length());
            return false;
        }
    }

    bool success = false;
    if (channel->connection_established()) {
        // uint16_t physical_port = IPLocator::getPhysicalPort(remote_locator);
        if (configuration()->rtcp_header_.is_used_default_header()) {
            tcp_header.set_length(send_buffer_size);
            header = tcp_header.address();
            header_size = tcp_header.size();
        }
        {
            channel->async_send(header, header_size, send_buffer, send_buffer_size, std::move(handler),
                                configuration()->rtcp_header_.is_used_default_header());
            success = true;
        }
    }

    return success;
}

void UDSStreamTransportInterface::endpoint_to_locator(const asio::local::stream_protocol::endpoint& endpoint,
                                                      Locator& locator) const {
    IPLocator::setPathToLocator(endpoint.path(), locator);
}

void UDSStreamTransportInterface::perform_listen_operation(std::weak_ptr<UDSStreamChannelResource> channel_weak) {
    Locator remote_locator;
    std::shared_ptr<UDSStreamChannelResource> channel;
    std::string path;
    RTCPHeader& rtcp_header = configuration()->rtcp_header_;

    channel = channel_weak.lock();

    if (channel) {
        try {
            endpoint_to_locator(channel->remote_endpoint(), remote_locator);
        } catch (const std::exception& e) {
            logError(UDSSTREAM, "endpoint_to_locator failed: " << e.what());
        }
    }

    while (channel && (UDSStreamChannelResource::UDSConnectionStatus::eConnecting < channel->connection_status())) {
        logDebug(UDSSTREAM, "UDSStreamChannelResource status:" << channel->connection_status());
        // Blocking receive.
        unsigned char* buffer = channel->message_buffer();
        uint32_t length = 0;
        if (!Receive(channel, buffer, channel->buffer_size(), length, remote_locator, rtcp_header)) {
            continue;
        }

        // print the message
        if (UDSStreamChannelResource::UDSConnectionStatus::eConnecting < channel->connection_status()) {
            path = IPLocator::getPathFromLocator(channel->locator());
            logInfo(UDSSTREAM, "path: " << path << " length: " << length);
            std::unique_lock<std::mutex> scopedLock(receiver_resources_mutex_);
            auto it = receiver_resources_.find(path);

            if (it != receiver_resources_.end()) {
                std::shared_ptr<ReceiverResource> receiver = it->second;
                receiver->OnDataReceived(buffer, length, channel->locator(), remote_locator);
            } else {
                logInfo(UDSSTREAM_MSG_IN, "Received Message, but no receiver attached");
            }
        }
    }

    if (channel) {
        path = IPLocator::getPathFromLocator(channel->locator());
        std::unique_lock<std::mutex> scopedLock(receiver_resources_mutex_);
        auto it = receiver_resources_.find(path);

        if (it != receiver_resources_.end()) {
            std::shared_ptr<ReceiverResource> receiver = it->second;
            receiver->OnDisconnected(channel->locator(), remote_locator);
        } else {
            logInfo(UDSSTREAM_MSG_IN, "Remote:" << IPLocator::getPathFromLocator(remote_locator)
                                                << " Disconnected, but no receiver attached");
        }
    }
    logDebug(UDSSTREAM, "End PerformListenOperation, path: " << IPLocator::getPathFromLocator(remote_locator));
}

void UDSStreamTransportInterface::SocketAccepted(std::shared_ptr<asio::local::stream_protocol::socket> socket,
                                                 const Locator& locator, const asio::error_code& error) {
    Locator_t remote_locator;
    bool new_connection = false;
    std::shared_ptr<ReceiverResource> receiver;
    std::shared_ptr<UDSStreamChannelResource> channel = nullptr;
    logDebug(UDSSTREAM, "SocketAccepted[alive_:" << alive_.load() << " error:" << error.value() << "]");
    if (alive_.load()) {
        if (!error.value()) {
            // Store the new connection.
            try {
                endpoint_to_locator(socket->remote_endpoint(), remote_locator);
            } catch (const std::exception& e) {
                logError(UDSSTREAM, "endpoint_to_locator failed: " << e.what());
                return;
            }

            {
                std::unique_lock<std::mutex> scopedLock(acceptors_mutex_);
                std::shared_ptr<UDSStreamAcceptor> acceptor = acceptors_[locator];
                if (acceptor == nullptr) {
                    logDebug(UDSSTREAM,
                             "locator:" << IPLocator::getPathFromLocator(locator) << " in acceptors_ is removed");
                    return;
                }
            }
            channel = make_shared<UDSStreamChannelResource>(this, io_service_, socket, locator, remote_locator,
                                                            configuration()->maxMessageSize, true);

            {
                std::unique_lock<std::mutex> scopedLock(send_resources_mutex_);
                channel_resources_[channel->remote_locator()] = channel;
                logDebug(UDSSTREAM, "SocketAccepted[channel_resources_ size:" << channel_resources_.size() << "]");
            }

            //通知上层有新的连接
            std::string path = IPLocator::getPathFromLocator(channel->locator());
            {
                std::unique_lock<std::mutex> scopedLock(receiver_resources_mutex_);
                auto it = receiver_resources_.find(path);

                if (it != receiver_resources_.end()) {
                    receiver = it->second;
                    new_connection = true;
                    logInfo(UDSSTREAM_MSG_IN, "Received Message, return OnNewAccepted");
                } else {
                    logInfo(UDSSTREAM_MSG_IN, "Received Message, but no receiver attached");
                }
            }

            if (new_connection) {
                receiver->OnNewAccepted(channel->locator(), remote_locator);
            }

            channel->set_options(configuration());
            std::weak_ptr<UDSStreamChannelResource> channel_weak_ptr = channel;
            (void)channel->change_status(UDSStreamChannelResource::UDSConnectionStatus::eEstablished);
            channel->thread(
                std::thread(&UDSStreamTransportInterface::perform_listen_operation, this, channel_weak_ptr));
            try {
                logDebug(UDSSTREAM, " Accepted connection (local: " << IPLocator::getPathFromLocator(locator)
                                                                    << ", remote: " << channel->remote_endpoint().path()
                                                                    << ")");
            } catch (const asio::system_error& e) {
                logWarning(UDSSTREAM, "catch err: " << e.what());
            }
        } else {
            logDebug(UDSSTREAM, " Accepting connection (" << error.message() << ")");
            std::this_thread::sleep_for(std::chrono::milliseconds(200));  // Wait a little to accept again.
        }

        if (error.value() != eSocketErrorCodes::eConnectionAborted)  // Operation Aborted
        {
            std::unique_lock<std::mutex> scopedLock(acceptors_mutex_);
            std::shared_ptr<UDSStreamAcceptor> acceptor = acceptors_[locator];
            if (acceptor != nullptr) {
                UDSStreamAcceptor* UdsAccept = dynamic_cast<UDSStreamAcceptor*>(acceptor.get());
                if (nullptr != UdsAccept) {
                    UdsAccept->accept(this);
                }
            } else {
                logDebug(UDSSTREAM, "SocketAccepted[acceptor == nullptr] channel disable");
                std::unique_lock<std::mutex> scopedLock(send_resources_mutex_);
                logDebug(UDSSTREAM, "send_resources_mutex_ get lock success");
                if (channel && channel.get() != nullptr) {
                    // channel->change_status(TCPChannelResource::UDSConnectionStatus::eDisconnected);
                    channel->disconnect();
                    channel->clear();
                    logDebug(UDSSTREAM, "SocketAccepted clear channel status" << channel->connection_status());
                } else {
                    logDebug(UDSSTREAM, "SocketAccepted channel is nullptr");
                }
            }
        }
    }
}

void UDSStreamTransportInterface::SocketConnected(const std::weak_ptr<UDSStreamChannelResource>& channel_weak_ptr,
                                                  const asio::error_code& error) {
    if (alive_.load()) {
        auto channel = channel_weak_ptr.lock();

        if (channel) {
            if (!error) {

                //创建收包资源
                // OpenInputChannel(channel->locator());
                if (UDSStreamChannelResource::UDSConnectionStatus::eDisconnected < channel->connection_status()) {
                    (void)channel->change_status(UDSStreamChannelResource::UDSConnectionStatus::eEstablished);
                    channel->set_options(configuration());
                    channel->thread(
                        std::thread(&UDSStreamTransportInterface::perform_listen_operation, this, channel_weak_ptr));
                }
            } else {
                channel->disconnect();
            }
        }
    }
}

void UDSStreamTransportInterface::update_network_interfaces() {}

}  // namespace transport
}  // namespace vbs
