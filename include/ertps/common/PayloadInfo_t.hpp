// Copyright 2020 Proyectos y Sistemas de Mantenimiento SL (eProsima).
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
// feature: Remove remaining DSF_CLOSE macro
// feature: evbs tools CMakeLists.txt adapt use SharingPayloadPool while transport_type is SHM
// feature: develop dispatcher
// feature: support batch send
// ------------------------------------------------------------------

#ifndef RTPS_COMMON_PAYLOADINFO_T_HPP_
#define RTPS_COMMON_PAYLOADINFO_T_HPP_

#include <history/CacheChange.h>
#include <ertps/rtps/common/SerializedPayload.h>

#include <cassert>

namespace evbs {
namespace ertps {
namespace rtps {
namespace detail {

struct PayloadInfo_t {
    SerializedPayload_t payload;
    IPayloadPool* payload_owner = nullptr;

    ~PayloadInfo_t() {
        // Avoid payload.data to be freed
        payload.data = nullptr;
        payload.length = 0;
    }

    inline void move_from_change(CacheChange_t& change) {
        assert(payload_owner == nullptr);
        assert(payload.data == nullptr);
        assert(payload.length == 0);

        payload_owner = change.payload_owner();
        change.payload_owner(nullptr);

        payload = change.serializedPayload;
        change.serializedPayload.data = nullptr;
        change.serializedPayload.length = 0;
        change.serializedPayload.pos = 0;
        change.serializedPayload.max_size = 0;
#if !defined(_WIN32)
        change.serializedPayload.mbuf = nullptr;
#endif
    }

    inline void move_into_change(CacheChange_t& change, bool serialized) {
        if (serialized) {
            assert(change.payload_owner() == nullptr);
            assert(change.serializedPayload.data == nullptr);
            assert(change.serializedPayload.length == 0);
        }

        change.payload_owner(payload_owner);
        payload_owner = nullptr;

        if (serialized) {
            change.serializedPayload = payload;
        } else {
            change.nonSerializedPayload = payload;
        }
        payload.data = nullptr;
        payload.length = 0;
        payload.pos = 0;
        payload.max_size = 0;
#if !defined(_WIN32)
        payload.mbuf = nullptr;
#endif
    }
};

}  // namespace detail
}  // namespace rtps
}  // namespace ertps
}  // namespace evbs

#endif  // RTPS_COMMON_PAYLOADINFO_T_HPP_
