// Copyright 2018 Proyectos y Sistemas de Mantenimiento SL (eProsima).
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

#ifndef INCLUDE_ERTPS_UTILS_TIMEDCONDITIONVARIABLE_HPP_
#define INCLUDE_ERTPS_UTILS_TIMEDCONDITIONVARIABLE_HPP_
#include <ertps/config.h>
#include <deps/common/TimedConditionVariable.hpp>

namespace evbs {
namespace ertps {

#if HAVE_STRICT_REALTIME && (/*defined(_WIN32) ||*/ defined(__unix__))
using vbs::TimedConditionVariable;

#else
using TimedConditionVariable = std::condition_variable_any;
#endif  // HAVE_STRICT_REALTIME && (/*defined(_WIN32)*/ || defined(__unix__))

}  // namespace ertps
}  // namespace evbs

#endif  // INCLUDE_ERTPS_UTILS_TIMEDCONDITIONVARIABLE_HPP_
