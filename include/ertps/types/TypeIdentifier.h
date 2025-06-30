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
// feature: content filter topic
// ------------------------------------------------------------------

#ifndef INCLUDE_ERTPS_TYPES_TYPEIDENTIFIER_H_
#define INCLUDE_ERTPS_TYPES_TYPEIDENTIFIER_H_

#include <deps/type/TypeIdentifier.h>

namespace evbs {
namespace ertps {
namespace types {
using TypeIdentifier = vbs::common::types::TypeIdentifier;
typedef std::vector<TypeIdentifier> TypeIdentifierSeq;

}  // namespace types
}  // namespace ertps
}  // namespace evbs

#endif  // INCLUDE_ERTPS_TYPES_TYPEIDENTIFIER_H_
