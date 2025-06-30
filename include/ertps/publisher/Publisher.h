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
// feature: Code style modification
// ------------------------------------------------------------------

#ifndef INCLUDE_ERTPS_PUBLISHER_PUBLISHER_H_
#define INCLUDE_ERTPS_PUBLISHER_PUBLISHER_H_

#include <ertps/ertps_dll.h>
#include <edds/rtps/common/Guid.h>
#include <edds/rtps/common/Time_t.h>
#include <ertps/attributes/PublisherAttributes.h>
#include <ertps/qos/DeadlineMissedStatus.h>
#include <ertps/qos/LivelinessLostStatus.h>

namespace evbs {
namespace ertps {

namespace rtps {
using vbsutil::xmlparser::GUID_t;
class WriteParams;
}  // namespace rtps

} /* namespace ertps */
} /* namespace evbs */

#endif  // INCLUDE_ERTPS_PUBLISHER_PUBLISHER_H_
