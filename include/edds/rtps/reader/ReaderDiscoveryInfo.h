// Copyright 2018 Proyectos y Sistemas de Mantenimiento SL (eProsima).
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
// feature: listener code decoupling
// ------------------------------------------------------------------

#ifndef INCLUDE_EDDS_RTPS_READER_READERDISCOVERYINFO_H_
#define INCLUDE_EDDS_RTPS_READER_READERDISCOVERYINFO_H_

#include <ertps/ertps_dll.h>
#include <edds/rtps/builtin/data/ReaderProxyData.h>
#include <deps/core/status/BaseStatus.hpp>
#include <history/BaseDiscoveryInfo.h>

namespace evbs {
namespace ertps {
namespace rtps {

/**
 * Class ReaderDiscoveryInfo with discovery information of the reader.
 * @ingroup RTPS_MODULE
 */
class ReaderDiscoveryInfo : public vbs::BaseReaderDiscoveryInfo {
 public:
    using READER_DISCOVERY_STATUS = evbs::edds::dds::READER_DISCOVERY_STATUS;

    ReaderDiscoveryInfo(const ReaderProxyData& data) : status(READER_DISCOVERY_STATUS::DISCOVERED_READER), info(data) {}

    virtual ~ReaderDiscoveryInfo() {}

    //! Status
    READER_DISCOVERY_STATUS status;

    //! Participant discovery info
    const ReaderProxyData info;
};

}  // namespace rtps
}  // namespace ertps
}  // namespace evbs

#endif  // INCLUDE_EDDS_RTPS_READER_READERDISCOVERYINFO_H_
