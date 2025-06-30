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
// feature: develop dispatcher
// feature: Split history as an independent common module
// ------------------------------------------------------------------

#ifndef INCLUDE_EDDS_RTPS_RTPS_ALL_H_
#define INCLUDE_EDDS_RTPS_RTPS_ALL_H_

#include <edds/rtps/common/all_common.h>

#include <edds/rtps/attributes/WriterAttributes.h>
#include <edds/rtps/attributes/ReaderAttributes.h>

#include <edds/rtps/RTPSDomain.h>

#include <edds/rtps/participant/RTPSParticipant.h>
#include <history/ParticipantListener.h>
#include <edds/rtps/writer/RTPSWriter.h>
#include <history/WriterListener.h>
#include <history/WriterHistory.h>

#include <edds/rtps/reader/RTPSReader.h>
#include <history/ReaderListener.h>
#include <history/ReaderHistory.h>

#include <deps/common/IPFinder.h>
#include <ertps/utils/TimeConversion.h>

#include <ertps/qos/QosPolicies.h>

#include <elog/Log.hpp>

#endif  // INCLUDE_EDDS_RTPS_RTPS_ALL_H_
