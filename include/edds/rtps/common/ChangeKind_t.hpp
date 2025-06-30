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
// feature: Code style modification
// ------------------------------------------------------------------

#ifndef INCLUDE_EDDS_RTPS_COMMON_CHANGEKIND_T_HPP_
#define INCLUDE_EDDS_RTPS_COMMON_CHANGEKIND_T_HPP_

#include <deps/base/ChangeKind_t.hpp>

namespace evbs {
namespace ertps {
namespace rtps {

using ChangeKind_t = vbs::common::ChangeKind_t;
using vbs::common::ChangeKind_t::ALIVE;
using vbs::common::ChangeKind_t::NOT_ALIVE_DISPOSED;
using vbs::common::ChangeKind_t::NOT_ALIVE_DISPOSED_UNREGISTERED;
using vbs::common::ChangeKind_t::NOT_ALIVE_UNREGISTERED;

}  // namespace rtps
}  // namespace ertps
}  // namespace evbs

#endif  // INCLUDE_EDDS_RTPS_COMMON_CHANGEKIND_T_HPP_
