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

#ifndef INCLUDE_EDDS_RTPS_ATTRIBUTES_ENDPOINTATTRIBUTES_H_
#define INCLUDE_EDDS_RTPS_ATTRIBUTES_ENDPOINTATTRIBUTES_H_

#include <edds/rtps/attributes/PropertyPolicy.h>
#include <ertps/qos/QosPolicies.h>

#include <edds/rtps/common/Guid.h>
#include <ertps/utils/LocatorAlias.h>
#include <edds/rtps/common/Types.h>

#if HAVE_SECURITY
#include <edds/rtps/security/accesscontrol/EndpointSecurityAttributes.h>
#endif  // HAVE_SECURITY

#include <edds/rtps/attributes/ExternalLocators.hpp>
#include <deps/attributes/BaseWriterAttributes.h>

namespace evbs {
namespace ertps {
namespace rtps {

using EndpointAttributes = vbs::EndpointAttributes;
} /* namespace rtps */
} /* namespace ertps */
} /* namespace evbs */

#endif  // INCLUDE_EDDS_RTPS_ATTRIBUTES_ENDPOINTATTRIBUTES_H_
