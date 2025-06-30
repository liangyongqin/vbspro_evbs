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

#ifndef _RTPS_FLOWCONTROL_FLOWCONTROLLER_HPP_
#define _RTPS_FLOWCONTROL_FLOWCONTROLLER_HPP_

#include <chrono>

namespace evbs {

namespace ertps {
namespace rtps {
class RTPSWriter;
//struct CacheChange_t;
}  // namespace rtps
}  // namespace ertps
using vbs::common::CacheChange_t;
namespace edds {
namespace rtps {

/*!
 * Interface used by writers to control the usage of network bandwidth.
 */
class FlowController {
 public:
    virtual ~FlowController() {}

    /*!
     * Initializes the flow controller.
     */
    virtual void init() = 0;

    /*!
     * Registers a writer.
     * This object will only manage a CacheChange_t if the corresponding writer was previously
     * registered with this method.
     *
     * @param writer Pointer to the writer to be registered. Cannot be nullptr.
     */
    virtual void register_writer(ertps::rtps::RTPSWriter* writer) = 0;

    /*!
     * Unregister a writer.
     *
     * @pre Writer must have removed all its CacheChange_t from this object.
     * @param writer Pointer to the writer to be unregistered. Cannot be nullptr.
     */
    virtual void unregister_writer(ertps::rtps::RTPSWriter* writer) = 0;

    /*!
     * Adds a CacheChange_t to be managed by this object.
     * The CacheChange_t has to be a new one, that is, it should have just been added to the
     * writer's history before this call. This method should be called by
     * RTPSWriter::unsent_change_added_to_history().
     *
     * @param Pointer to the writer that owns the added CacheChange_t. Cannot be nullptr.
     * @param change Pointer to the new CacheChange_t to be managed by this object. Cannot be
     * nullptr.
     * @param max_blocking_time Maximum time this method has to complete the task.
     * @return true if the sample could be added. false otherwise.
     */
    virtual bool add_new_sample(ertps::rtps::RTPSWriter* writer, vbs::common::CacheChange_t* change,
                                const std::chrono::time_point<std::chrono::steady_clock>& max_blocking_time) = 0;

    /*!
     * Adds a CacheChange_t to be managed by this object.
     * The CacheChange_t has to be an old one, that is, it was already in the writer's history and
     * for some reason has to be sent again.
     *
     * @param Pointer to the writer that owns the added change. Cannot be nullptr.
     * @param change Pointer to the old change to be managed by this object. Cannot be nullptr.
     * @return true if the sample could be added. false otherwise.
     */
    virtual bool add_old_sample(ertps::rtps::RTPSWriter* writer, vbs::common::CacheChange_t* change) = 0;

    /*!
     * If the CacheChange_t is currently managed by this object, remove it.
     * This method should be called whenever a CacheChange_t is removed from the writer's history.
     *
     * @param Pointer to the change which should be removed if it is currently managed by this
     * object.
     */
    virtual void remove_change(vbs::common::CacheChange_t* change) = 0;

    /*!
     * Return the maximum number of bytes can be used by the flow controller to generate a RTPS
     * message.
     *
     * @return Maximum number of bytes of a RTPS message.
     */
    virtual uint32_t get_max_payload() = 0;
};

}  // namespace rtps
}  // namespace edds
}  // namespace evbs

#endif  // _RTPS_FLOWCONTROL_FLOWCONTROLLER_HPP_
