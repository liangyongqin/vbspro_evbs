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

#ifndef INCLUDE_ERTPS_RTPS_READER_READERLISTENER_H_
#define INCLUDE_ERTPS_RTPS_READER_READERLISTENER_H_

#include <history/ReaderListener.h>
#include <edds/rtps/writer/WriterDiscoveryInfo.h>

namespace evbs {
namespace ertps {
namespace rtps {
using ReaderListener = vbs::common::ReaderListener;
}
}  // namespace ertps
}  // namespace evbs

#endif  // INCLUDE_ERTPS_RTPS_READER_READERLISTENER_H_
