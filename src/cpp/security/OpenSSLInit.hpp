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

#ifndef SRC_CPP_SECURITY_OPENSSLINIT_HPP_
#define SRC_CPP_SECURITY_OPENSSLINIT_HPP_

#include <memory>

#include <openssl/evp.h>
#include <openssl/engine.h>
#include <openssl/rand.h>
#include <openssl/err.h>

namespace evbs {
namespace ertps {
namespace rtps {
namespace security {

class OpenSSLInit {
 public:
    OpenSSLInit() {
        uint64_t opts = OPENSSL_INIT_NO_ATEXIT;
        OPENSSL_init_crypto(opts, NULL);
    }

    ~OpenSSLInit() { OPENSSL_cleanup(); }

    static std::shared_ptr<OpenSSLInit> get_instance() {
        static auto instance = std::make_shared<OpenSSLInit>();
        return instance;
    }
};

}  // namespace security
}  // namespace rtps
}  // namespace ertps
}  // namespace evbs

#endif  // SRC_CPP_SECURITY_OPENSSLINIT_HPP_
