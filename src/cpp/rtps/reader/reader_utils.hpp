// Copyright 2024 Proyectos y Sistemas de Mantenimiento SL (eProsima).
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

#ifndef _FASTDDS_RTPS_READER_READERUTILS_H_
#define _FASTDDS_RTPS_READER_READERUTILS_H_

#include <history/CacheChange.h>
#include <edds/rtps/common/Guid.h>
#include <edds/rtps/interfaces/IReaderDataFilter.hpp>
#include <edds/rtps/common/ChangeKind_t.hpp>

namespace evbs {
namespace ertps {
namespace rtps {

/**
 * @brief Check if a change is relevant for a reader.
 *
 * @param change The CacheChange_t to be evaluated.
 * @param reader_guid Reader's GUID_t.
 * @param filter The IReaderDataFilter to be used.
 *
 * @return true if relevant, false otherwise.
 */
bool change_is_relevant_for_filter(const CacheChange_t& change, const GUID_t& reader_guid,
                                   const IReaderDataFilter* filter);

}  // namespace rtps
}  // namespace ertps
}  // namespace evbs

#endif  // _FASTDDS_RTPS_READER_READERUTILS_H_
