// Copyright 2022 Proyectos y Sistemas de Mantenimiento SL (eProsima).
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
// feature: content filter topic
// ------------------------------------------------------------------

#ifndef _EDDS_TOPIC_DDSSQLFILTER_DDSFILTEREMPTYEXPRESSION_HPP_
#define _EDDS_TOPIC_DDSSQLFILTER_DDSFILTEREMPTYEXPRESSION_HPP_

#include <edds/rtps/interfaces/IContentFilter.hpp>

namespace evbs {
namespace ertps {
namespace rtps {
namespace DDSSQLFilter {

/**
 * An IContentFilter for empty expressions that always evaluates to true.
 */
class DDSFilterEmptyExpression final : public IContentFilter {

 public:
    bool evaluate(void* data) const final {
        static_cast<void>(data);
        return true;
    }
};

}  // namespace DDSSQLFilter
}  // namespace rtps
}  // namespace ertps
}  // namespace evbs

#endif  // _EDDS_TOPIC_DDSSQLFILTER_DDSFILTEREMPTYEXPRESSION_HPP_
