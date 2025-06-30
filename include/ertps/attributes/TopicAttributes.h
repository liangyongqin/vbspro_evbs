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
// feature: simplify xml profile
// feature: support multiple sending based on topic
// feature: change idl check from md5 to crc16
// ------------------------------------------------------------------

#ifndef INCLUDE_ERTPS_ATTRIBUTES_TOPICATTRIBUTES_H_
#define INCLUDE_ERTPS_ATTRIBUTES_TOPICATTRIBUTES_H_

#include <xmlparser/attributes/XMLTopicAttributes.h>
namespace evbs {
namespace ertps {
using TopicAttributes = vbsutil::xmlparser::TopicAttributes;
} /* namespace ertps */
} /* namespace evbs */

#endif  // INCLUDE_ERTPS_ATTRIBUTES_TOPICATTRIBUTES_H_
