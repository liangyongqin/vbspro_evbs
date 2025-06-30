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

#ifndef _EDDS_ENTITYRTPS_INSTANCEHANDLE_H_
#define _EDDS_ENTITYRTPS_INSTANCEHANDLE_H_

#include <array>

#include <ertps/ertps_dll.h>
#include <edds/rtps/common/Types.h>
#include <edds/rtps/common/Guid.h>
#include <deps/common/InstanceHandle.h>

namespace evbs {
namespace ertps {
namespace rtps {

using InstanceHandleValue_t = vbsutil::xmlparser::InstanceHandleValue_t;
using InstanceHandle_t = vbsutil::xmlparser::InstanceHandle_t;
using vbsutil::xmlparser::c_InstanceHandle_Unknown;

}  // namespace rtps
}  // namespace ertps
}  // namespace evbs

#endif /* _EDDS_ENTITYRTPS_INSTANCEHANDLE_H_ */
