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
// feature: support for request discovery
// feature: agent for vbs
// feature: Unified Transport Abstraction Layer Unified Transport Abstraction Layer
// feature: change idl check from md5 to crc16
// feature: add dynamic type lookup service
// ------------------------------------------------------------------

#include <edds/rtps/builtin/data/WriterProxyData.h>

#include <elog/Log.hpp>
#include <transport/TransportFactory.hpp>
#include <edds/dds/core/policy/ParameterList.hpp>
#include <edds/dds/core/policy/QosPoliciesSerializer.hpp>

#include "ProxyDataFilters.hpp"
#include <rtps/participant/RTPSParticipantImpl.h>

using ParameterList = evbs::edds::dds::ParameterList;

namespace evbs {
namespace ertps {
namespace rtps {

WriterProxyData::WriterProxyData(const size_t max_unicast_locators, const size_t max_multicast_locators)
#if HAVE_SECURITY
    : security_attributes_(0U),
      plugin_security_attributes_(0U),
      m_auth_token(),
      remote_locators_(max_unicast_locators, max_multicast_locators)
#else
    : remote_locators_(max_unicast_locators, max_multicast_locators)
#endif  // if HAVE_SECURITY
      ,
      m_userDefinedId(0U),
      m_typeMaxSerialized(0U),
      m_topicKind(NO_KEY) {
}

WriterProxyData::WriterProxyData(const size_t max_unicast_locators, const size_t max_multicast_locators,
                                 const VariableLengthDataLimits& data_limits)
    : WriterProxyData(max_unicast_locators, max_multicast_locators) {
    m_qos.m_partition.set_max_size(static_cast<uint32_t>(data_limits.max_partitions));
    m_properties.set_max_size(static_cast<uint32_t>(data_limits.max_properties));
}

WriterProxyData::WriterProxyData(const WriterProxyData& writerInfo)
#if HAVE_SECURITY
    : security_attributes_(writerInfo.security_attributes_),
      plugin_security_attributes_(writerInfo.plugin_security_attributes_),
      m_auth_token(writerInfo.m_auth_token),
      m_guid(writerInfo.m_guid)
#else
    : m_guid(writerInfo.m_guid)
#endif  // if HAVE_SECURITY
      ,
      remote_locators_(writerInfo.remote_locators_),
      m_key(writerInfo.m_key),
      m_RTPSParticipantKey(writerInfo.m_RTPSParticipantKey),
      m_typeName(writerInfo.m_typeName),
      m_topicName(writerInfo.m_topicName),
      m_userDefinedId(writerInfo.m_userDefinedId),
      m_typeMaxSerialized(writerInfo.m_typeMaxSerialized),
      m_topicKind(writerInfo.m_topicKind),
      persistence_guid_(writerInfo.persistence_guid_),
      m_properties(writerInfo.m_properties) {
    m_qos.setQos(writerInfo.m_qos, true);
}

WriterProxyData::~WriterProxyData() {
    logDebug(RTPS_PROXY_DATA, "WriterProxyData destructor: " << m_guid << " topicname: " << topicName());
}

WriterProxyData& WriterProxyData::operator=(const WriterProxyData& writerInfo) {
#if HAVE_SECURITY
    security_attributes_ = writerInfo.security_attributes_;
    plugin_security_attributes_ = writerInfo.plugin_security_attributes_;
    m_auth_token = writerInfo.m_auth_token;
#endif  // if HAVE_SECURITY
    m_guid = writerInfo.m_guid;
    remote_locators_ = writerInfo.remote_locators_;
    m_key = writerInfo.m_key;
    m_RTPSParticipantKey = writerInfo.m_RTPSParticipantKey;
    m_typeName = writerInfo.m_typeName;
    m_topicName = writerInfo.m_topicName;
    m_userDefinedId = writerInfo.m_userDefinedId;
    m_typeMaxSerialized = writerInfo.m_typeMaxSerialized;
    m_topicKind = writerInfo.m_topicKind;
    persistence_guid_ = writerInfo.persistence_guid_;
    m_qos.setQos(writerInfo.m_qos, true);
    m_properties = writerInfo.m_properties;
    m_crc16Idl = writerInfo.m_crc16Idl;
    return *this;
}

uint32_t WriterProxyData::get_serialized_size(bool include_encapsulation) const {
    uint32_t ret_val = include_encapsulation ? 4U : 0U;

    // PID_UNICAST_LOCATOR
    ret_val += static_cast<uint32_t>((4U + PARAMETER_LOCATOR_LENGTH) * remote_locators_.unicast.size());

    // PID_MULTICAST_LOCATOR
    ret_val += static_cast<uint32_t>((4U + PARAMETER_LOCATOR_LENGTH) * remote_locators_.multicast.size());

    // PID_PARTICIPANT_GUID
    ret_val += 4U + PARAMETER_GUID_LENGTH;

    // PID_TOPIC_NAME
    ret_val += edds::dds::ParameterSerializer<Parameter_t>::cdr_serialized_size(m_topicName);

    // PID_TYPE_NAME
    ret_val += edds::dds::ParameterSerializer<Parameter_t>::cdr_serialized_size(m_typeName);

    // PID_KEY_HASH
    ret_val += 4U + 16U;

    // PID_ENDPOINT_GUID
    ret_val += 4U + PARAMETER_GUID_LENGTH;

    // PID_TYPE_MAX_SIZE_SERIALIZED
    ret_val += 4U + 4U;

    // PID_PROTOCOL_VERSION
    ret_val += 4U + 4U;

    // PID_VENDORID
    ret_val += 4U + 4U;

    if (persistence_guid_ != c_Guid_Unknown) {
        // PID_PERSISTENCE_GUID
        ret_val += 4U + PARAMETER_GUID_LENGTH;
    }
    // if (m_qos.m_durability.hasChanged)
    { ret_val += edds::dds::QosPoliciesSerializer<DurabilityQosPolicy>::cdr_serialized_size(m_qos.m_durability); }
    // if (m_qos.m_deadline.hasChanged)
    { ret_val += edds::dds::QosPoliciesSerializer<DeadlineQosPolicy>::cdr_serialized_size(m_qos.m_deadline); }
    // if (m_qos.m_liveliness.hasChanged)
    { ret_val += edds::dds::QosPoliciesSerializer<LivelinessQosPolicy>::cdr_serialized_size(m_qos.m_liveliness); }
    // if (m_qos.m_reliability.hasChanged)
    { ret_val += edds::dds::QosPoliciesSerializer<ReliabilityQosPolicy>::cdr_serialized_size(m_qos.m_reliability); }
    // if (m_qos.m_ownership.hasChanged)
    { ret_val += edds::dds::QosPoliciesSerializer<OwnershipQosPolicy>::cdr_serialized_size(m_qos.m_ownership); }
    if (m_qos.m_ownershipStrength.hasChanged) {
        ret_val += edds::dds::QosPoliciesSerializer<OwnershipStrengthQosPolicy>::cdr_serialized_size(
            m_qos.m_ownershipStrength);
    }
    if (m_qos.m_partition.hasChanged) {
        ret_val += edds::dds::QosPoliciesSerializer<PartitionQosPolicy>::cdr_serialized_size(m_qos.m_partition);
    }

    if (m_properties.size() > 0U) {
        // PID_PROPERTY_LIST
        ret_val += edds::dds::ParameterSerializer<ParameterPropertyList_t>::cdr_serialized_size(m_properties);
    }

    // string m_crc16Idl
    ret_val += evbs::edds::dds::ParameterSerializer<Parameter_t>::cdr_serialized_size(m_crc16Idl);

    // PID_E2E_PROTECTION
    ret_val += 4U + PARAMETER_E2E_ENABLE_LENGTH;

#if HAVE_SECURITY
    if ((this->security_attributes_ != 0UL) || (this->plugin_security_attributes_ != 0UL)) {
        ret_val += 4 + PARAMETER_ENDPOINT_SECURITY_INFO_LENGTH;
    }
#endif  // if HAVE_SECURITY

    // PID_SENTINEL
    return ret_val + 4;
}

bool WriterProxyData::writeToCDRMessage(CDRMessage_t* msg, bool write_encapsulation) const {
    if (write_encapsulation) {
        if (!ParameterList::writeEncapsulationToCDRMsg(msg)) {
            return false;
        }
    }

    for (const Locator_t& locator : remote_locators_.unicast) {
        ParameterLocator_t p(edds::dds::PID_UNICAST_LOCATOR, PARAMETER_LOCATOR_LENGTH, locator);
        if (!edds::dds::ParameterSerializer<ParameterLocator_t>::add_to_cdr_message(p, msg)) {
            return false;
        }
    }
    for (const Locator_t& locator : remote_locators_.multicast) {
        ParameterLocator_t p(edds::dds::PID_MULTICAST_LOCATOR, PARAMETER_LOCATOR_LENGTH, locator);
        if (!edds::dds::ParameterSerializer<ParameterLocator_t>::add_to_cdr_message(p, msg)) {
            return false;
        }
    }
    {
        ParameterGuid_t p(edds::dds::PID_PARTICIPANT_GUID, PARAMETER_GUID_LENGTH, m_RTPSParticipantKey);
        if (!edds::dds::ParameterSerializer<ParameterGuid_t>::add_to_cdr_message(p, msg)) {
            return false;
        }
    }
    {
        ParameterString_t p(edds::dds::PID_TOPIC_NAME, 0U, m_topicName);
        if (!edds::dds::ParameterSerializer<ParameterString_t>::add_to_cdr_message(p, msg)) {
            return false;
        }
    }
    {
        ParameterString_t p(edds::dds::PID_TYPE_NAME, 0U, m_typeName);
        if (!edds::dds::ParameterSerializer<ParameterString_t>::add_to_cdr_message(p, msg)) {
            return false;
        }
    }
    {
        ParameterKey_t p(edds::dds::PID_KEY_HASH, 16U, m_key);
        if (!edds::dds::ParameterSerializer<ParameterKey_t>::add_to_cdr_message(p, msg)) {
            return false;
        }
    }
    {
        ParameterGuid_t p(edds::dds::PID_ENDPOINT_GUID, 16U, m_guid);
        if (!edds::dds::ParameterSerializer<ParameterGuid_t>::add_to_cdr_message(p, msg)) {
            return false;
        }
    }
    {
        ParameterPort_t p(edds::dds::PID_TYPE_MAX_SIZE_SERIALIZED, 4U, m_typeMaxSerialized);
        if (!edds::dds::ParameterSerializer<ParameterPort_t>::add_to_cdr_message(p, msg)) {
            return false;
        }
    }
    {
        ParameterProtocolVersion_t p(edds::dds::PID_PROTOCOL_VERSION, 4U);
        if (!edds::dds::ParameterSerializer<ParameterProtocolVersion_t>::add_to_cdr_message(p, msg)) {
            return false;
        }
    }
    {
        ParameterVendorId_t p(edds::dds::PID_VENDORID, 4U);
        if (!edds::dds::ParameterSerializer<ParameterVendorId_t>::add_to_cdr_message(p, msg)) {
            return false;
        }
    }
    if (persistence_guid_ != c_Guid_Unknown) {
        ParameterGuid_t p(edds::dds::PID_PERSISTENCE_GUID, 16U, persistence_guid_);
        if (!edds::dds::ParameterSerializer<ParameterGuid_t>::add_to_cdr_message(p, msg)) {
            return false;
        }
    }
    // if (m_qos.m_durability.hasChanged)
    {
        if (!edds::dds::QosPoliciesSerializer<DurabilityQosPolicy>::add_to_cdr_message(m_qos.m_durability, msg)) {
            return false;
        }
    }
    // if (m_qos.m_deadline.hasChanged)
    {
        if (!edds::dds::QosPoliciesSerializer<DeadlineQosPolicy>::add_to_cdr_message(m_qos.m_deadline, msg)) {
            return false;
        }
    }
    // if (m_qos.m_liveliness.hasChanged)
    {
        if (!edds::dds::QosPoliciesSerializer<LivelinessQosPolicy>::add_to_cdr_message(m_qos.m_liveliness, msg)) {
            return false;
        }
    }
    // if (m_qos.m_reliability.hasChanged)
    {
        if (!edds::dds::QosPoliciesSerializer<ReliabilityQosPolicy>::add_to_cdr_message(m_qos.m_reliability, msg)) {
            return false;
        }
    }
    // if (m_qos.m_ownership.hasChanged)
    {
        if (!edds::dds::QosPoliciesSerializer<OwnershipQosPolicy>::add_to_cdr_message(m_qos.m_ownership, msg)) {
            return false;
        }
    }
    if (m_qos.m_ownershipStrength.hasChanged) {
        if (!edds::dds::QosPoliciesSerializer<OwnershipStrengthQosPolicy>::add_to_cdr_message(m_qos.m_ownershipStrength,
                                                                                              msg)) {
            return false;
        }
    }
    if (m_qos.m_partition.hasChanged) {
        if (!edds::dds::QosPoliciesSerializer<PartitionQosPolicy>::add_to_cdr_message(m_qos.m_partition, msg)) {
            return false;
        }
    }

    if (m_properties.size() > 0U) {
        if (!edds::dds::ParameterSerializer<ParameterPropertyList_t>::add_to_cdr_message(m_properties, msg)) {
            return false;
        }
    }

    {
        // string m_crc16Idl
        ParameterString_t p_crc16(edds::dds::PID_CRC16_IDL, 0U, m_crc16Idl);
        (void)evbs::edds::dds::ParameterSerializer<ParameterString_t>::add_to_cdr_message(p_crc16, msg);
    }

    {
        ParameterE2eProtection_t p(edds::dds::PID_E2E_PROTECTION, PARAMETER_E2E_ENABLE_LENGTH,
                                   static_cast<uint32_t>(m_qos.m_e2eProtecion.enabled));
        if (!edds::dds::ParameterSerializer<ParameterE2eProtection_t>::add_to_cdr_message(p, msg)) {
            return false;
        }
    }

    if (m_qos.m_agent_flag != 0) {
        if (!ParameterList::writeUint32ToCDRMsg(msg, edds::dds::PID_AGENT_ENDPOINT, 4, m_qos.m_agent_flag)) {
            return false;
        }
    }
#if HAVE_SECURITY
    if ((security_attributes_ != 0UL) || (plugin_security_attributes_ != 0UL)) {
        ParameterEndpointSecurityInfo_t p;
        p.security_attributes = security_attributes_;
        p.plugin_security_attributes = plugin_security_attributes_;
        if (!edds::dds::ParameterSerializer<ParameterEndpointSecurityInfo_t>::add_to_cdr_message(p, msg)) {
            return false;
        }
    }
#endif  // if HAVE_SECURITY

    return edds::dds::ParameterSerializer<Parameter_t>::add_parameter_sentinel(msg);
}

bool WriterProxyData::readFromCDRMessage(CDRMessage_t* msg_cdr, RTPSParticipantImpl* localParticipant) {
    bool are_shm_default_locators_present = false;
    bool is_shm_transport_possible = false;
    bool is_shm_transport_available = localParticipant->has_shm_transport();

    auto param_process = [this, localParticipant, &is_shm_transport_available, &is_shm_transport_possible,
                          &are_shm_default_locators_present](CDRMessage_t* msg, const ParameterId_t& pid,
                                                             uint16_t plength) {
        switch (pid) {
            case edds::dds::PID_VENDORID: {
                ParameterVendorId_t p(pid, plength);
                if (!edds::dds::ParameterSerializer<ParameterVendorId_t>::read_from_cdr_message(p, msg, plength)) {
                    return false;
                }

                is_shm_transport_available &= (p.vendorId == c_VendorId_vbs);
                break;
            }
            case edds::dds::PID_DURABILITY: {
                if (!edds::dds::QosPoliciesSerializer<DurabilityQosPolicy>::read_from_cdr_message(m_qos.m_durability,
                                                                                                  msg, plength)) {
                    return false;
                }
                break;
            }
            case edds::dds::PID_DEADLINE: {
                if (!edds::dds::QosPoliciesSerializer<DeadlineQosPolicy>::read_from_cdr_message(m_qos.m_deadline, msg,
                                                                                                plength)) {
                    return false;
                }
                break;
            }
            case edds::dds::PID_LIVELINESS: {
                if (!edds::dds::QosPoliciesSerializer<LivelinessQosPolicy>::read_from_cdr_message(m_qos.m_liveliness,
                                                                                                  msg, plength)) {
                    return false;
                }
                break;
            }
            case edds::dds::PID_RELIABILITY: {
                if (!edds::dds::QosPoliciesSerializer<ReliabilityQosPolicy>::read_from_cdr_message(m_qos.m_reliability,
                                                                                                   msg, plength)) {
                    return false;
                }
                break;
            }
            case edds::dds::PID_OWNERSHIP: {
                if (!edds::dds::QosPoliciesSerializer<OwnershipQosPolicy>::read_from_cdr_message(m_qos.m_ownership, msg,
                                                                                                 plength)) {
                    return false;
                }
                break;
            }
            case edds::dds::PID_OWNERSHIP_STRENGTH: {
                if (!edds::dds::QosPoliciesSerializer<OwnershipStrengthQosPolicy>::read_from_cdr_message(
                        m_qos.m_ownershipStrength, msg, plength)) {
                    return false;
                }
                break;
            }
            case edds::dds::PID_PARTITION: {
                if (!edds::dds::QosPoliciesSerializer<PartitionQosPolicy>::read_from_cdr_message(m_qos.m_partition, msg,
                                                                                                 plength)) {
                    return false;
                }
                break;
            }
            case edds::dds::PID_TOPIC_NAME: {
                ParameterString_t p(pid, plength);
                if (!edds::dds::ParameterSerializer<ParameterString_t>::read_from_cdr_message(p, msg, plength)) {
                    return false;
                }

                m_topicName = p.getName();
                break;
            }
            case edds::dds::PID_TYPE_NAME: {
                ParameterString_t p(pid, plength);
                if (!edds::dds::ParameterSerializer<ParameterString_t>::read_from_cdr_message(p, msg, plength)) {
                    return false;
                }

                m_typeName = p.getName();
                break;
            }
            case edds::dds::PID_PARTICIPANT_GUID: {
                ParameterGuid_t p(pid, plength);
                if (!edds::dds::ParameterSerializer<ParameterGuid_t>::read_from_cdr_message(p, msg, plength)) {
                    return false;
                }

                m_RTPSParticipantKey = p.guid;
                break;
            }
            case edds::dds::PID_ENDPOINT_GUID: {
                ParameterGuid_t p(pid, plength);
                if (!edds::dds::ParameterSerializer<ParameterGuid_t>::read_from_cdr_message(p, msg, plength)) {
                    return false;
                }

                m_guid = p.guid;
                m_key = p.guid;
                break;
            }
            case edds::dds::PID_PERSISTENCE_GUID: {
                ParameterGuid_t p(pid, plength);
                if (!edds::dds::ParameterSerializer<ParameterGuid_t>::read_from_cdr_message(p, msg, plength)) {
                    return false;
                }

                persistence_guid_ = p.guid;
                break;
            }
            case edds::dds::PID_UNICAST_LOCATOR: {
                ParameterLocator_t p(pid, plength);
                if (!edds::dds::ParameterSerializer<ParameterLocator_t>::read_from_cdr_message(p, msg, plength)) {
                    return false;
                }
                elogInfo(RTPS_WRITER_PROXY,
                         "Remote writer Locator carried in the message: " << p.locator << " guid: " << m_guid);
                if (p.locator.kind == LOCATOR_KIND_SHM) {
                    break;
                }
                if (p.locator.kind == LOCATOR_KIND_DSF) {
                    remote_locators_.add_unicast_locator(p.locator);
                    break;
                } else if (p.locator.kind == LOCATOR_KIND_UDS) {
                    bool bRegistered = localParticipant->registed_user_transport(
                        vbs::RemoteEndpointInfo::LocatorType::LOCATOR_TYPE_UDS);
                    if (!bRegistered) {
                        remote_locators_.add_unicast_locator(p.locator);
                        break;
                    }
                    is_filtered(vbs::RemoteEndpointInfo::LocatorType::LOCATOR_TYPE_UDS, true);
                } else if (p.locator.kind == LOCATOR_KIND_UDPv4) {
                    bool bRegistered = localParticipant->registed_user_transport(
                        vbs::RemoteEndpointInfo::LocatorType::LOCATOR_TYPE_UDP);
                    if (!bRegistered) {
                        remote_locators_.add_unicast_locator(p.locator);
                        break;
                    }
                    is_filtered(vbs::RemoteEndpointInfo::LocatorType::LOCATOR_TYPE_UDP, true);
                }
                Locator_t temp_locator;
                if (localParticipant->network_factory()->transform_remote_locator(
                        localParticipant->get_transport_name(), p.locator, temp_locator) &&
                    localParticipant->is_valid_remote_locator(p.locator)) {
                    ProxyDataFilters::filter_locators(is_shm_transport_available, &is_shm_transport_possible,
                                                      &are_shm_default_locators_present, &remote_locators_,
                                                      temp_locator, true);
                }
                break;
            }
            case edds::dds::PID_MULTICAST_LOCATOR: {
                ParameterLocator_t p(pid, plength);
                if (!edds::dds::ParameterSerializer<ParameterLocator_t>::read_from_cdr_message(p, msg, plength)) {
                    return false;
                }

                Locator_t temp_locator;
                if (localParticipant->network_factory()->transform_remote_locator(
                        localParticipant->get_transport_name(), p.locator, temp_locator)) {
                    ProxyDataFilters::filter_locators(is_shm_transport_available, &is_shm_transport_possible,
                                                      &are_shm_default_locators_present, &remote_locators_,
                                                      temp_locator, false);
                }
                break;
            }
            case edds::dds::PID_KEY_HASH: {
                ParameterKey_t p(pid, plength);
                if (!edds::dds::ParameterSerializer<ParameterKey_t>::read_from_cdr_message(p, msg, plength)) {
                    return false;
                }

                m_key = p.key;
                vbsutil::xmlparser::iHandle2GUID(m_guid, m_key);
                break;
            }
            case edds::dds::PID_DISABLE_POSITIVE_ACKS: {
                if (!edds::dds::QosPoliciesSerializer<DisablePositiveACKsQosPolicy>::read_from_cdr_message(
                        m_qos.m_disablePositiveACKs, msg, plength)) {
                    return false;
                }
                break;
            }
#if HAVE_SECURITY
            case edds::dds::PID_ENDPOINT_SECURITY_INFO: {
                ParameterEndpointSecurityInfo_t p(pid, plength);
                if (!edds::dds::ParameterSerializer<ParameterEndpointSecurityInfo_t>::read_from_cdr_message(p, msg,
                                                                                                            plength)) {
                    return false;
                }

                security_attributes_ = p.security_attributes;
                plugin_security_attributes_ = p.plugin_security_attributes;
                break;
            }
#endif  // if HAVE_SECURITY

            case edds::dds::PID_PROPERTY_LIST: {
                if (!edds::dds::ParameterSerializer<ParameterPropertyList_t>::read_from_cdr_message(m_properties, msg,
                                                                                                    plength)) {
                    return false;
                }
                break;
            }
            case edds::dds::PID_CRC16_IDL: {
                plength = 12U;
                ParameterString_t p(pid, plength);
                if (!edds::dds::ParameterSerializer<ParameterString_t>::read_from_cdr_message(p, msg, plength)) {
                    return false;
                }

                std::string crc16_input = p.getName();
                setIdlCrc16(std::move(crc16_input));
                break;
            }
            case edds::dds::PID_E2E_PROTECTION: {
                m_qos.m_e2eProtecion.needCheckEnableFlag = true;
                plength = PARAMETER_E2E_ENABLE_LENGTH;
                ParameterE2eProtection_t p(pid, plength);
                if (!edds::dds::ParameterSerializer<ParameterE2eProtection_t>::read_from_cdr_message(p, msg, plength)) {
                    return false;
                }
                m_qos.m_e2eProtecion.enabled = static_cast<bool>(p.e2eEnable);
                break;
            }
            case edds::dds::PID_AGENT_ENDPOINT: {
                uint32_t agent_flag = 0;
                if (plength != PARAMETER_AGENT_FLAG_LENGTH) {
                    return false;
                }
                if (!ertps::rtps::CDRMessage::readUInt32(msg, &agent_flag)) {
                    return false;
                }
                m_qos.m_agent_flag = agent_flag & 0xff;
                break;
            }
            default: {
                break;
            }
        }

        return true;
    };

    uint32_t qos_size;
    clear();
    try {
        if (ParameterList::readParameterListfromCDRMsg(*msg_cdr, param_process, true, qos_size)) {
            if (0x03U == (m_guid.entityId.value[3] & 0x0FU)) {
                m_topicKind = NO_KEY;
            } else if (0x02U == (m_guid.entityId.value[3] & 0x0FU)) {
                m_topicKind = WITH_KEY;
            }

            /* Some vendors (i.e. CycloneDDS) do not follow DDSI-RTPS and omit PID_PARTICIPANT_GUID
             * In that case we use a default value relying on the prefix from m_guid and the default
             * participant entity id
             */
            if (!m_RTPSParticipantKey.isDefined()) {
                GUID_t tmp_guid = m_guid;
                tmp_guid.entityId = c_EntityId_RTPSParticipant;
                m_RTPSParticipantKey = tmp_guid;
            }

            return true;
        }
    } catch (std::bad_alloc& ba) {
        elogWarning(XTYPES, "readFromCDRMessage(Writer proxy) " << m_topicName << " bad_alloc caught: " << ba.what());
    }

    return false;
}

void WriterProxyData::clear() {
#if HAVE_SECURITY
    security_attributes_ = 0UL;
    plugin_security_attributes_ = 0UL;
    m_auth_token.reset();
#endif  // if HAVE_SECURITY
    m_guid = c_Guid_Unknown;
    remote_locators_.unicast.clear();
    remote_locators_.multicast.clear();
    m_key = InstanceHandle_t();
    m_RTPSParticipantKey = InstanceHandle_t();
    m_typeName = "";
    m_topicName = "";
    m_userDefinedId = 0U;
    m_qos.clear();
    m_typeMaxSerialized = 0U;
    m_topicKind = NO_KEY;
    persistence_guid_ = c_Guid_Unknown;
    m_properties.clear();
    m_properties.length = 0U;
    m_crc16Idl = "";
    set_host_id(0);
    set_pid(0);
}

void WriterProxyData::copy(WriterProxyData* wdata) {
#if HAVE_SECURITY
    m_auth_token = wdata->m_auth_token;
#endif
    m_guid = wdata->m_guid;
    remote_locators_ = wdata->remote_locators_;
    m_key = wdata->m_key;
    m_RTPSParticipantKey = wdata->m_RTPSParticipantKey;
    m_typeName = wdata->m_typeName;
    m_topicName = wdata->m_topicName;
    m_userDefinedId = wdata->m_userDefinedId;
    m_qos = wdata->m_qos;
    m_typeMaxSerialized = wdata->m_typeMaxSerialized;
    m_topicKind = wdata->m_topicKind;
    persistence_guid_ = wdata->persistence_guid_;
    m_properties = wdata->m_properties;
    m_crc16Idl = wdata->m_crc16Idl;
    set_host_id(wdata->m_hostId);
    set_pid(wdata->m_pid);
}

bool WriterProxyData::is_update_allowed(const WriterProxyData& wdata) const {
    if ((m_guid != wdata.m_guid) || (persistence_guid_ != wdata.persistence_guid_) ||
#if HAVE_SECURITY
        (security_attributes_ != wdata.security_attributes_) ||
        (plugin_security_attributes_ != wdata.security_attributes_) ||
#endif  // if HAVE_SECURITY
        (m_typeName != wdata.m_typeName) || (m_topicName != wdata.m_topicName)) {
        return false;
    }

    return m_qos.canQosBeUpdated(wdata.m_qos);
}

void WriterProxyData::update(WriterProxyData* wdata) {
    remote_locators_ = wdata->remote_locators_;
    m_qos.setQos(wdata->m_qos, false);
}

void WriterProxyData::add_unicast_locator(const Locator_t& locator) {
    remote_locators_.add_unicast_locator(locator);
}

void WriterProxyData::set_announced_unicast_locators(const LocatorList_t& locators) {
    remote_locators_.unicast.clear();
    for (const Locator_t& locator : locators) {
        remote_locators_.add_unicast_locator(locator);
    }
}

void WriterProxyData::add_multicast_locator(const Locator_t& locator) {
    remote_locators_.add_multicast_locator(locator);
}

void WriterProxyData::set_remote_unicast_locators(const LocatorList_t& locators, RTPSParticipantImpl* participant) {
    Locator_t local_locator;
    remote_locators_.unicast.clear();
    for (const Locator_t& locator : locators) {
        if (participant->network_factory()->transform_remote_locator(participant->get_transport_name(), locator,
                                                                     local_locator)) {
            remote_locators_.add_unicast_locator(local_locator);
        }
    }
}

void WriterProxyData::set_multicast_locators(const LocatorList_t& locators, RTPSParticipantImpl* participant) {
    Locator_t local_locator;
    remote_locators_.multicast.clear();
    for (const Locator_t& locator : locators) {
        if (participant->network_factory()->transform_remote_locator(participant->get_transport_name(), locator,
                                                                     local_locator)) {
            remote_locators_.add_multicast_locator(locator);
        }
    }
}

void WriterProxyData::set_locators(const RemoteLocatorList& locators) {
    remote_locators_ = locators;
}

void WriterProxyData::set_remote_locators(const RemoteLocatorList& locators, RTPSParticipantImpl* participant,
                                          bool use_multicast_locators) {
    Locator_t local_locator;
    remote_locators_.unicast.clear();
    remote_locators_.multicast.clear();

    for (const Locator_t& locator : locators.unicast) {
        if (participant->network_factory()->transform_remote_locator(participant->get_transport_name(), locator,
                                                                     local_locator)) {
            remote_locators_.add_unicast_locator(local_locator);
        }
    }

    if (use_multicast_locators) {
        for (const Locator_t& locator : locators.multicast) {
            if (participant->network_factory()->transform_remote_locator(participant->get_transport_name(), locator,
                                                                         local_locator)) {
                remote_locators_.add_multicast_locator(locator);
            }
        }
    }
}

bool WriterProxyData::has_udp_locators() const {
    for (const auto& loc : remote_locators_.unicast) {
        if (loc.kind == LOCATOR_KIND_UDPv4) {
            return true;
        }
    }
    return false;
}

void WriterProxyData::is_filtered(vbs::RemoteEndpointInfo::LocatorType type, bool filter) {
    is_filtered_[type] = filter;
}

bool WriterProxyData::is_filtered(vbs::RemoteEndpointInfo::LocatorType type) const {
    return is_filtered_[type];
}

} /* namespace rtps */
} /* namespace ertps */
} /* namespace evbs */
