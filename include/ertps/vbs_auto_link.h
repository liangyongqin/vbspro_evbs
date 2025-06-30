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

#ifndef INCLUDE_ERTPS_VBS_AUTO_LINK_H_
#define INCLUDE_ERTPS_VBS_AUTO_LINK_H_

#if defined(_MSC_VER)
#define VBS_STRINGIZE(X) VBS_DO_STRINGIZE(X)
#define VBS_DO_STRINGIZE(X) #X

#if defined(_DEBUG)
#define VBS_LIB_DEBUG_TAG "d"
#else
#define VBS_LIB_DEBUG_TAG
#endif  // _DEBUG

// Select linkage option.
#if (defined(_DLL) || defined(_RTLDLL)) && defined(VBS_DYN_LINK)
#define VBS_LIB_PREFIX
#elif defined(VBS_DYN_LINK)
#error "Mixing a dll evbs library with a static runtime is a bad idea"
#else
#define VBS_LIB_PREFIX "lib"
#endif

// Include library
#if defined(VBS_LIB_NAME) && defined(VBS_LIB_PREFIX) && defined(VBS_LIB_DEBUG_TAG) && defined(ERTPS_VERSION_MAJOR) && \
    defined(ERTPS_VERSION_MINOR)
#pragma comment(lib, VBS_LIB_PREFIX VBS_STRINGIZE(VBS_LIB_NAME) VBS_LIB_DEBUG_TAG \
                "-" VBS_STRINGIZE(ERTPS_VERSION_MAJOR) "." VBS_STRINGIZE(ERTPS_VERSION_MINOR) ".lib")
#else
#error "Some required macros where not defined"
#endif

#endif  // _MSC_VER

// Undef macros
#ifdef VBS_LIB_PREFIX
#undef VBS_LIB_PREFIX
#endif

#ifdef VBS_LIB_NAME
#undef VBS_LIB_NAME
#endif

#ifdef VBS_LIB_DEBUG_TAG
#undef VBS_LIB_DEBUG_TAG
#endif

#endif  // INCLUDE_ERTPS_VBS_AUTO_LINK_H_
