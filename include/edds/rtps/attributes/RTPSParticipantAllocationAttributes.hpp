// Copyright 2019 Proyectos y Sistemas de Mantenimiento SL (eProsima).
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

#ifndef INCLUDE_EDDS_RTPS_ATTRIBUTES_RTPSPARTICIPANTALLOCATIONATTRIBUTES_HPP_
#define INCLUDE_EDDS_RTPS_ATTRIBUTES_RTPSPARTICIPANTALLOCATIONATTRIBUTES_HPP_

#include <ertps/utils/collections/ResourceLimitedContainerConfig.hpp>

#include <xmlparser/attributes/XMLRTPSParticipantAllocationAttributes.hpp>
namespace evbs {
namespace ertps {
namespace rtps {
using RemoteLocatorsAllocationAttributes = vbsutil::xmlparser::RemoteLocatorsAllocationAttributes;

using SendBuffersAllocationAttributes = vbsutil::xmlparser::SendBuffersAllocationAttributes;

using VariableLengthDataLimits = vbsutil::xmlparser::VariableLengthDataLimits;

using RTPSParticipantAllocationAttributes = vbsutil::xmlparser::RTPSParticipantAllocationAttributes;

using vbsutil::xmlparser::c_default_RTPSParticipantAllocationAttributes;

} /* namespace rtps */
} /* namespace ertps */
} /* namespace evbs */

#endif  // INCLUDE_EDDS_RTPS_ATTRIBUTES_RTPSPARTICIPANTALLOCATIONATTRIBUTES_HPP_
