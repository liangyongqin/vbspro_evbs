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
// feature: agent for vbs
// feature: support batch send
// feature: E2E protection
// ------------------------------------------------------------------

#include <elog/Log.hpp>
#include <xmlparser/qos/XMLWriterQos.hpp>

namespace vbsutil {
namespace xmlparser {

WriterQos::WriterQos() {
    m_durability.kind = TRANSIENT_LOCAL_DURABILITY_QOS;
    m_e2eProtecion.enabled = false;
}

WriterQos::~WriterQos() {}

void WriterQos::setQos(const WriterQos& qos, bool first_time) {
    if (first_time) {
        m_durability = qos.m_durability;
        m_durability.hasChanged = true;
    }
    if (first_time || (m_deadline.period != qos.m_deadline.period)) {
        m_deadline = qos.m_deadline;
        m_deadline.hasChanged = true;
    }
    if (first_time) {
        m_liveliness = qos.m_liveliness;
        m_liveliness.hasChanged = true;
    }
    if (first_time) {
        m_reliability = qos.m_reliability;
        m_reliability.hasChanged = true;
    }
    if (first_time) {
        m_ownership = qos.m_ownership;
        m_ownership.hasChanged = true;
    }
    if (first_time || (qos.m_partition.names().size() > 0U)) {
        m_partition = qos.m_partition;
        m_partition.hasChanged = true;
    }
    if (qos.m_ownershipStrength.value != m_ownershipStrength.value) {
        m_ownershipStrength = qos.m_ownershipStrength;
        m_ownershipStrength.hasChanged = true;
    }
    if (first_time) {
        m_disablePositiveACKs = qos.m_disablePositiveACKs;
        m_disablePositiveACKs.hasChanged = true;
    }
    if (first_time) {
        m_e2eProtecion = qos.m_e2eProtecion;
        m_e2eProtecion.hasChanged = true;
    }
    if (first_time) {
        m_batch = qos.m_batch;
        m_batch.hasChanged = true;
    }
    m_ipc_mode = qos.m_ipc_mode;
    m_agent_flag = qos.m_agent_flag;
}

bool WriterQos::canQosBeUpdated(const WriterQos& qos) const {
    bool updatable = true;
    if (m_durability.kind != qos.m_durability.kind) {
        updatable = false;
        logWarning(RTPS_QOS_CHECK, "Durability kind cannot be changed after the creation of a publisher.");
    }

    if (m_liveliness.kind != qos.m_liveliness.kind) {
        updatable = false;
        logWarning(RTPS_QOS_CHECK, "Liveliness Kind cannot be changed after the creation of a publisher.");
    }

    if (m_liveliness.lease_duration != qos.m_liveliness.lease_duration) {
        updatable = false;
        logWarning(RTPS_QOS_CHECK, "Liveliness lease duration cannot be changed after the creation of a publisher.");
    }

    if (m_liveliness.announcement_period != qos.m_liveliness.announcement_period) {
        updatable = false;
        logWarning(RTPS_QOS_CHECK, "Liveliness announcement cannot be changed after the creation of a publisher.");
    }

    if (m_reliability.kind != qos.m_reliability.kind) {
        updatable = false;
        logWarning(RTPS_QOS_CHECK, "Reliability Kind cannot be changed after the creation of a publisher.");
    }
    if (m_ownership.kind != qos.m_ownership.kind) {
        updatable = false;
        logWarning(RTPS_QOS_CHECK, "Ownership Kind cannot be changed after the creation of a publisher.");
    }
    if (m_e2eProtecion.enabled != qos.m_e2eProtecion.enabled) {
        updatable = false;
        logWarning(RTPS_QOS_CHECK, "E2E protection cannot be changed after the creation of a publisher.");
    }
    if (m_batch.enable != qos.m_batch.enable) {
        updatable = false;
        logWarning(RTPS_QOS_CHECK, "batch enable cannot be changed after the creation of a publisher.");
    }
    return updatable;
}

void WriterQos::clear() {
    m_durability.clear();
    m_deadline.clear();
    m_liveliness.clear();
    m_reliability.clear();
    m_ownership.clear();
    m_partition.clear();
    m_disablePositiveACKs.clear();
    m_ownershipStrength.clear();
    m_publishMode.clear();
    m_e2eProtecion.clear();
    m_batch.clear();
    m_reliability.kind = RELIABLE_RELIABILITY_QOS;
    m_ipc_mode = 0;
    m_agent_flag = 0;
}

}  // namespace xmlparser
}  // namespace vbsutil
