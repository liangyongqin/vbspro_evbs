/*
 * Copyright (c) 2025 Li Auto Inc. and its affiliates
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#ifndef XMLPARSER_DLL_H_
#define XMLPARSER_DLL_H_

#include <xmlparser/config.h>

// enable dynamic linking

#if defined(_WIN32)
#if defined(VBS_ALL_DYN_LINK) || defined(ERTPS_DYN_LINK)
#if defined(ertpsEXPORTS)
#define RTPS_DllAPI __declspec(dllexport)
#else
#define RTPS_DllAPI __declspec(dllimport)
#endif  // ERTPS_SOURCE
#else
#define RTPS_DllAPI
#endif
#else
#define RTPS_DllAPI
#endif  // _WIN32
#endif  // INCLUDE_ERTPS_ERTPS_DLL_H_
