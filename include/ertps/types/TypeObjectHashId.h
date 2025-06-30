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

#ifndef INCLUDE_ERTPS_TYPES_TYPEOBJECTHASHID_H_
#define INCLUDE_ERTPS_TYPES_TYPEOBJECTHASHID_H_
#include <deps/type/TypeObjectHashId.h>

// The types in this file shall be serialized with XCDR encoding version 2
namespace evbs {
namespace ertps {

namespace types {

// First 14 bytes of MD5 of the serialized TypeObject using XCDR
// version 2 with Little Endian encoding
using vbs::common::types::EquivalenceHash;
using TypeObjectHashId = vbs::common::types::TypeObjectHashId;

}  // namespace types
}  // namespace ertps
}  // namespace evbs

#endif  // INCLUDE_ERTPS_TYPES_TYPEOBJECTHASHID_H_
