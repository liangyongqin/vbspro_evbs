// Copyright 2021 Proyectos y Sistemas de Mantenimiento SL (eProsima).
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

#ifndef XMLPARSER_FLOWCONTROLLERDESCRIPTOR_HPP_
#define XMLPARSER_FLOWCONTROLLERDESCRIPTOR_HPP_
#include <string>

namespace vbsutil {
namespace xmlparser {

enum class FlowControllerSchedulerPolicy : int32_t {
    //! FIFO scheduler policy: first written sample by user, first sample scheduled to be sent to
    //! network.
    FIFO,
    //! Round Robin scheduler policy: schedules one sample of each DataWriter in circular order.
    ROUND_ROBIN,
    //! High priority scheduler policy: samples with highest priority are scheduled first to be sent
    //! to network.
    HIGH_PRIORITY,
    //! Priority with reservation scheduler policy: guarantee each DataWriter's minimum reservation
    //! of throughput. Samples not fitting the reservation are scheduled by priority.
    PRIORITY_WITH_RESERVATION
};
/*!
 * Configuration values for creating flow controllers.
 *
 * This descriptor is used to define the configuration applied in the creation of a flow controller.
 * @since 2.4.0
 */
struct FlowControllerDescriptor {
    //! Name of the flow controller.
    const char* name = nullptr;

    //! Scheduler policy used by the flow controller.
    //!
    //! Default value: FlowControllerScheduler::FIFO_SCHEDULER
    FlowControllerSchedulerPolicy scheduler = FlowControllerSchedulerPolicy::FIFO;

    //! Maximum number of bytes to be sent to network per period.
    //!
    //! Range of bytes: [1, 2147483647];
    //! 0 value means no limit.
    //! Default value: 0
    int32_t max_bytes_per_period = 0;

    //! Period time in milliseconds.
    //!
    //! Period of time on which the flow controller is allowed to send max_bytes_per_period.
    //! Default value: 100ms.
    uint64_t period_ms = 100U;

    std::string flowname;
};

}  // namespace xmlparser
}  // namespace vbsutil

#endif  // INCLUDE_EDDS_RTPS_FLOWCONTROL_FLOWCONTROLLERDESCRIPTOR_HPP_
