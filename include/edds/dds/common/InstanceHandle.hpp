// Copyright 2021 Proyectos y Sistemas de Mantenimiento SL (eProsima).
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
// feature: adapt move edds from vui to vmw
// ------------------------------------------------------------------

#ifndef INCLUDE_EDDS_DDS_COMMON_INSTANCEHANDLE_HPP_
#define INCLUDE_EDDS_DDS_COMMON_INSTANCEHANDLE_HPP_

#include <edds/rtps/common/InstanceHandle.h>
#include <ertps/ertps_dll.h>

namespace evbs {
namespace edds {
namespace dds {

using InstanceHandle_t = vbs::InstanceHandle_t;

extern RTPS_DllAPI const InstanceHandle_t HANDLE_NIL;

}  // namespace dds
}  // namespace edds
}  // namespace evbs

#endif  // INCLUDE_EDDS_DDS_COMMON_INSTANCEHANDLE_HPP_
