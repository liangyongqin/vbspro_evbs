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

#ifndef INCLUDE_EDDS_DDS_CORE_POLICY_PARAMETERTYPES_HPP_
#define INCLUDE_EDDS_DDS_CORE_POLICY_PARAMETERTYPES_HPP_
#ifndef DOXYGEN_SHOULD_SKIP_THIS_PUBLIC

#include <edds/dds/core/policy/ParameterTypes.hpp>

#include <edds/rtps/common/all_common.h>
#include <edds/rtps/common/Token.h>

#include <ertps/utils/fixed_size_string.hpp>
#if HAVE_SECURITY
#include <edds/rtps/security/accesscontrol/ParticipantSecurityAttributes.h>
#include <edds/rtps/security/accesscontrol/EndpointSecurityAttributes.h>
#endif

#include <string>
#include <vector>

namespace evbs {
namespace ertps {

using ParameterId_t = edds::dds::ParameterId_t;
using Parameter_t = edds::dds::Parameter_t;
using ParameterKey_t = edds::dds::ParameterKey_t;
using ParameterLocator_t = edds::dds::ParameterLocator_t;
using ParameterString_t = edds::dds::ParameterString_t;
using ParameterPort_t = edds::dds::ParameterPort_t;
using ParameterGuid_t = edds::dds::ParameterGuid_t;
using ParameterProtocolVersion_t = edds::dds::ParameterProtocolVersion_t;
using ParameterVendorId_t = edds::dds::ParameterVendorId_t;
using ParameterTime_t = edds::dds::ParameterTime_t;
using ParameterBuiltinEndpointSet_t = edds::dds::ParameterBuiltinEndpointSet_t;
using ParameterPropertyList_t = edds::dds::ParameterPropertyList_t;
using ParameterE2eProtection_t = edds::dds::ParameterE2eProtection_t;
using ParameterTransportType_t = edds::dds::ParameterTransportType_t;
#if HAVE_SECURITY
using ParameterToken_t = edds::dds::ParameterToken_t;
using ParameterParticipantSecurityInfo_t = edds::dds::ParameterParticipantSecurityInfo_t;
using ParameterEndpointSecurityInfo_t = edds::dds::ParameterEndpointSecurityInfo_t;
#endif

}  // namespace ertps
}  // end of namespace evbs

#endif
#endif  // INCLUDE_EDDS_DDS_CORE_POLICY_PARAMETERTYPES_HPP_
