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
// feature: Unified Transport Abstraction Layer Unified Transport Abstraction Layer
// ------------------------------------------------------------------

#ifndef INCLUDE_VBS_TRANSPORT_UDPV4TRANSPORTDESCRIPTOR_H_
#define INCLUDE_VBS_TRANSPORT_UDPV4TRANSPORTDESCRIPTOR_H_

#include <transport/UDPTransportDescriptor.h>

namespace vbs {
namespace transport {

/**
 * UDPv4 Transport configuration
 * The kind value for UDPv4TransportDescriptor is given by \c evbs::ertps::rtps::LOCATOR_KIND_UDPv4.
 *
 * @ingroup TRANSPORT_MODULE
 */
struct UDPv4TransportDescriptor : public UDPTransportDescriptor {
    //! Destructor
    virtual ~UDPv4TransportDescriptor() = default;

    TransportInterface* create_transport() const override;

    //! Constructor
    RTPS_DllAPI UDPv4TransportDescriptor();

    //! Copy constructor
    RTPS_DllAPI UDPv4TransportDescriptor(const UDPv4TransportDescriptor& t) = default;

    //! Copy assignment
    RTPS_DllAPI UDPv4TransportDescriptor& operator=(const UDPv4TransportDescriptor& t) = default;

    RTPS_DllAPI bool operator==(const UDPv4TransportDescriptor& t) const;
};

}  // namespace transport
}  // namespace vbs

#endif  // INCLUDE_VBS_TRANSPORT_UDPV4TRANSPORTDESCRIPTOR_H_
