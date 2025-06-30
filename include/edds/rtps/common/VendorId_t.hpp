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
// feature: authentication-free shared key and token derivation between clients
// feature: support get guid info
// ------------------------------------------------------------------

#ifndef INCLUDE_EDDS_RTPS_COMMON_VENDORID_T_HPP_
#define INCLUDE_EDDS_RTPS_COMMON_VENDORID_T_HPP_

#include <deps/common/VendorId_t.hpp>

namespace evbs {
namespace edds {
namespace rtps {

using VendorId_t = vbsutil::xmlparser::VendorId_t;
using vbsutil::xmlparser::c_VendorId_mvbs;
using vbsutil::xmlparser::c_VendorId_Unknown;
using vbsutil::xmlparser::c_VendorId_vbs;

}  // namespace rtps
}  // namespace edds
}  // namespace evbs

#endif  // INCLUDE_EDDS_RTPS_COMMON_VENDORID_T_HPP_
