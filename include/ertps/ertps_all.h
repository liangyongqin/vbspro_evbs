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
// feature: listener code decoupling
// feature: develop dispatcher
// ------------------------------------------------------------------

#ifndef INCLUDE_ERTPS_ERTPS_ALL_H_
#define INCLUDE_ERTPS_ERTPS_ALL_H_

// USER THIS HEADER TO CREATE RAPID PROTOTYPES AND TESTS
// DO NOT INCLUDE IN PROJETCTS WERE COMPILATION TIME OR SIZE IS REVELANT
// SINCE IT INCLUDES ALL NECESSARY HEADERS.

#include <edds/rtps/common/all_common.h>

#include <ertps/Domain.h>

#include <ertps/participant/Participant.h>
#include <history/ParticipantListener.h>
#include <ertps/publisher/Publisher.h>
#include <ertps/subscriber/Subscriber.h>
#include <ertps/publisher/PublisherListener.h>
#include <ertps/subscriber/SubscriberListener.h>

#include <ertps/attributes/ParticipantAttributes.h>
#include <ertps/attributes/PublisherAttributes.h>
#include <ertps/attributes/SubscriberAttributes.h>

#include <ertps/subscriber/SampleInfo.h>
#include <ertps/TopicDataType.h>

#include <deps/common/IPFinder.h>
#include <ertps/utils/TimeConversion.h>

#include <ertps/qos/QosPolicies.h>

#include <elog/log/Log.h>

#endif  // INCLUDE_ERTPS_ERTPS_ALL_H_
