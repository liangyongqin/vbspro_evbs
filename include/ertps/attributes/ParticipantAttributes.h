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

#ifndef INCLUDE_ERTPS_ATTRIBUTES_PARTICIPANTATTRIBUTES_H_
#define INCLUDE_ERTPS_ATTRIBUTES_PARTICIPANTATTRIBUTES_H_

#include <edds/rtps/attributes/RTPSParticipantAttributes.h>

#include <xmlparser/attributes/XMLParticipantAttributes.h>

namespace evbs {
namespace ertps {

/**
 * Class ParticipantAttributes, used by the user to define the attributes of a Participant.
 * The Participants in the Publisher-Subscriber layer are only a container to a RTPSParticipant, so
 * their attributes are the same. Still to maintain the equivalence this class is used to define
 * them.
 * @ingroup ERTPS_ATTRIBUTES_MODULE
 */
class ParticipantAttributes {
 public:
    //! DomainId to be used by the associated RTPSParticipant (default: 0)
    uint32_t domainId = 0U;

    //! Attributes of the associated RTPSParticipant.
    rtps::RTPSParticipantAttributes rtps;

    ParticipantAttributes() {}

    virtual ~ParticipantAttributes() {}

    bool operator==(const ParticipantAttributes& b) const {
        return ((this->domainId == b.domainId) && (this->rtps == b.rtps));
    }

    ParticipantAttributes& operator=(vbsutil::xmlparser::ParticipantAttributes& xmlAttr) {
        domainId = xmlAttr.domainId;
        rtps = xmlAttr.rtps;
        return *this;
    }
};

}  // namespace ertps
}  // namespace evbs

#endif  // INCLUDE_ERTPS_ATTRIBUTES_PARTICIPANTATTRIBUTES_H_
