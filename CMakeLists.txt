# *****************************************************************************
# Copyright (c) 2025 Calypso Networks Association https://calypsonet.org/     *
#                                                                             *
# See the NOTICE file(s) distributed with this work for additional            *
# information regarding copyright ownership.                                  *
#                                                                             *
# This program and the accompanying materials are made available under the    *
# terms of the Eclipse                                                        *
#                                                                             *
# Public License 2.0 which is available at                                    *
# http://www.eclipse.org/legal/epl-2.0                                        *
#                                                                             *
# SPDX-License-Identifier: EPL-2.0                                            *
# *****************************************************************************/

CMAKE_MINIMUM_REQUIRED(VERSION 3.24)

PROJECT(KeypleCppExample
        VERSION 2026.03.16
        LANGUAGES C CXX)

SET(CMAKE_PROJECT_VERSION_MAJOR "2026")
SET(CMAKE_PROJECT_VERSION_MINOR "03")
SET(CMAKE_PROJECT_VERSION_PATCH "16")

SET(CMAKE_PROJECT_VERSION "${CMAKE_PROJECT_VERSION_MAJOR}.
                           ${CMAKE_PROJECT_VERSION_MINOR}.
                           ${CMAKE_PROJECT_VERSION_PATCH}")

SET(PACKAGE_NAME "KeypleCppExample")
SET(PACKAGE_VERSION ${CMAKE_PROJECT_VERSION})
SET(PACKAGE_STRING "${PACKAGE_NAME} ${PACKAGE_VERSION}")

SET(CMAKE_LEGACY_CYGWIN_WIN32 0)
SET(CMAKE_CXX_STANDARD 11)
SET(CMAKE_CXX_STANDARD_REQUIRED ON)

# Compilers
SET(CMAKE_C_COMPILER_WORKS 1)
SET(CMAKE_CXX_COMPILER_WORKS 1)

# Compiler warnings (compiler/OS selection itself is now handled by the
# Conan profile in use).
IF(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang|AppleClang")
    ADD_COMPILE_OPTIONS(-Wall -Wextra -Wdeprecated -Wno-overloaded-virtual -pedantic -pedantic-errors -Werror)
ELSEIF(MSVC)
    ADD_COMPILE_OPTIONS(/W4 /WX /EHsc)
ENDIF()

# Set common output directory
SET(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
SET(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

# Dependencies are supplied by Conan (requires) via CMakeDeps
FIND_PACKAGE(keyple-card-calypso-cpp-lib REQUIRED CONFIG)
FIND_PACKAGE(keyple-card-calypso-crypto-legacysam-cpp-lib REQUIRED CONFIG)
FIND_PACKAGE(keyple-card-calypso-crypto-pki-cpp-lib REQUIRED CONFIG)
FIND_PACKAGE(keyple-card-generic-cpp-lib REQUIRED CONFIG)
FIND_PACKAGE(keyple-common-cpp-api REQUIRED CONFIG)
FIND_PACKAGE(keyple-plugin-cpp-api REQUIRED CONFIG)
FIND_PACKAGE(keyple-plugin-stub-cpp-lib REQUIRED CONFIG)
FIND_PACKAGE(keyple-plugin-pcsc-cpp-lib REQUIRED CONFIG)
FIND_PACKAGE(keyple-service-cpp-lib REQUIRED CONFIG)
FIND_PACKAGE(keyple-service-resource-cpp-lib REQUIRED CONFIG)
FIND_PACKAGE(keyple-util-cpp-lib REQUIRED CONFIG)
FIND_PACKAGE(keypop-card-cpp-api REQUIRED CONFIG)
FIND_PACKAGE(keypop-reader-cpp-api REQUIRED CONFIG)

# Add projects
ADD_SUBDIRECTORY(${CMAKE_CURRENT_SOURCE_DIR}/Example_Card_Calypso)
ADD_SUBDIRECTORY(${CMAKE_CURRENT_SOURCE_DIR}/Example_Plugin_PCSC)
ADD_SUBDIRECTORY(${CMAKE_CURRENT_SOURCE_DIR}/Example_Service)
ADD_SUBDIRECTORY(${CMAKE_CURRENT_SOURCE_DIR}/Example_Service_Resource)
