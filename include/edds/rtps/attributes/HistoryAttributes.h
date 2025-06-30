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
// feature: Support Cache fast application and slow release mechanism
// feature: the default memory policy change from PREALLOCATED_MEMORY_MODE to PREALLOCATED_WITH_REALLOC_MEMORY_MODE
// ------------------------------------------------------------------

#ifndef INCLUDE_EDDS_RTPS_ATTRIBUTES_HISTORYATTRIBUTES_H_
#define INCLUDE_EDDS_RTPS_ATTRIBUTES_HISTORYATTRIBUTES_H_

#include <deps/attributes/HistoryAttributes.h>
namespace evbs {
namespace ertps {
namespace rtps {
using HistoryAttributes = vbs::common::HistoryAttributes;

}  // namespace rtps
}  // namespace ertps
}  // namespace evbs

#endif  // INCLUDE_EDDS_RTPS_ATTRIBUTES_HISTORYATTRIBUTES_H_
