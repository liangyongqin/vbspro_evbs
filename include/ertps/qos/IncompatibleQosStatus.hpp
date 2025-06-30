// Copyright 2019 Proyectos y Sistemas de Mantenimiento SL (eProsima).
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

#ifndef INCLUDE_ERTPS_QOS_INCOMPATIBLEQOSSTATUS_HPP_
#define INCLUDE_ERTPS_QOS_INCOMPATIBLEQOSSTATUS_HPP_

#include <deps/core/status/IncompatibleQosStatus.hpp>

namespace evbs {
namespace ertps {

using IncompatibleQosStatus = edds::dds::IncompatibleQosStatus;

typedef IncompatibleQosStatus RequestedIncompatibleQosStatus;
typedef IncompatibleQosStatus OfferedIncompatibleQosStatus;

}  // end of namespace ertps
}  // end of namespace evbs

#endif  // INCLUDE_ERTPS_QOS_INCOMPATIBLEQOSSTATUS_HPP_
