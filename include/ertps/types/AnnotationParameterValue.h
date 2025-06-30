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

#ifndef INCLUDE_ERTPS_TYPES_ANNOTATIONPARAMETERVALUE_H_
#define INCLUDE_ERTPS_TYPES_ANNOTATIONPARAMETERVALUE_H_

#if _MSC_VER

#if defined(max)
#pragma push_macro("max")
#undef max
#define EDDS_RESTORE_MAX
#endif  // defined(max)

#if defined(min)
#pragma push_macro("min")
#undef min
#define EDDS_RESTORE_MIN
#endif  // defined(min)

#endif  // if _MSC_VER

#include <deps/type/AnnotationParameterValue.h>
namespace evbs {
namespace ertps {

namespace types {
using AppliedAnnotation = vbs::common::types::AppliedAnnotation;
using AppliedAnnotationParameter = vbs::common::types::AppliedAnnotationParameter;
using AnnotationParameterValue = vbs::common::types::AnnotationParameterValue;
using AppliedAnnotationSeq = vbs::common::types::AppliedAnnotationSeq;
}  // namespace types
}  // namespace ertps
}  // namespace evbs

#if _MSC_VER

#if defined(EDDS_RESTORE_MIN)
#pragma pop_macro("min")
#undef EDDS_RESTORE_MIN
#endif  // defined(EDDS_RESTORE_MIN)

#if defined(EDDS_RESTORE_MAX)
#pragma pop_macro("max")
#undef EDDS_RESTORE_MAX
#endif  // defined(EDDS_RESTORE_MAX)

#endif  // if _MSC_VER

#endif  // INCLUDE_ERTPS_TYPES_ANNOTATIONPARAMETERVALUE_H_
