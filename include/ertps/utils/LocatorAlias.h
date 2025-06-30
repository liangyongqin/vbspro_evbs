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

#ifndef _VBS_UTILS_LOCATORALIAS_H_
#define _VBS_UTILS_LOCATORALIAS_H_

#include <deps/common/IPLocator.h>
#include <deps/common/LocatorsIterator.hpp>
#include <deps/common/LocatorList.hpp>
#include <deps/common/Locator.h>

namespace evbs {
namespace ertps {
namespace rtps {
using LocatorListIterator = vbsutil::xmlparser::LocatorListIterator;
using LocatorListConstIterator = vbsutil::xmlparser::LocatorListConstIterator;
using Locator_t = vbsutil::xmlparser::Locator_t;
using LocatorsIterator = vbsutil::xmlparser::LocatorsIterator;
using Locators = vbsutil::xmlparser::Locators;
using LocatorList_t = vbsutil::xmlparser::LocatorList;
using IPLocator = vbsutil::xmlparser::IPLocator;
}  // namespace rtps
}  // namespace ertps
}  // namespace evbs

namespace evbs {
namespace edds {
namespace rtps {
using Locator = vbsutil::xmlparser::Locator_t;
using LocatorsIterator = vbsutil::xmlparser::LocatorsIterator;
using LocatorList = vbsutil::xmlparser::LocatorList;
}  // namespace rtps
}  // namespace edds
}  // namespace evbs

#endif
