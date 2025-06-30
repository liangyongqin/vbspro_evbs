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

#ifndef XMLPARSER_READERATTRIBUTES_H_
#define XMLPARSER_READERATTRIBUTES_H_

#include <deps/common/Time_t.h>

#include <xmlparser/qos/XMLQosPolicies.hpp>

#include <deps/common/collections/ResourceLimitedContainerConfig.hpp>

namespace vbsutil {
namespace xmlparser {

/**
 * Class ReaderTimes, defining the times associated with the Reliable Readers events.
 * @ingroup RTPS_ATTRIBUTES_MODULE
 */
class ReaderTimes {
 public:
    ReaderTimes() {
        initialAcknackDelay.nanosec = 70U * 1000U * 1000U;
        heartbeatResponseDelay.nanosec = 5U * 1000U * 1000U;
    }

    virtual ~ReaderTimes() {}

    ReaderTimes(const ReaderTimes&) = default;
    ReaderTimes& operator=(const ReaderTimes&) = default;
    ReaderTimes(ReaderTimes&&) noexcept = default;

    ReaderTimes& operator=(ReaderTimes&& other) noexcept {
        if (this != &other) {
            this->initialAcknackDelay = std::move(other.initialAcknackDelay);
            this->heartbeatResponseDelay = std::move(other.heartbeatResponseDelay);
        }
        return *this;
    }

    bool operator==(const ReaderTimes& b) const {
        return (this->initialAcknackDelay == b.initialAcknackDelay) &&
               (this->heartbeatResponseDelay == b.heartbeatResponseDelay);
    }

    //! Initial AckNack delay. Default value 70ms.
    Duration_t initialAcknackDelay;
    //! Delay to be applied when a HEARTBEAT message is received, default value 5ms.
    Duration_t heartbeatResponseDelay;
};

}  // namespace xmlparser
}  // namespace vbsutil

#endif
