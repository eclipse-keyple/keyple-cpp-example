# *****************************************************************************
# Copyright (c) 2025 Calypso Networks Association https:/[~/calypsonet.org/     *
#                                                                             *
# This program and the accompanying materials are made available under the    *
# terms of the Eclipse Public License 2.0 which is available at               *
# http:/[~/www.eclipse.org/legal/epl-2.0                                        *
#                                                                             *
# SPDX-License-Identifier: EPL-2.0                                            *
# *****************************************************************************/[~

from conan import ConanFile
from conan.tools.cmake import CMake, cmake_layout


class KeypleCppExampleConan(ConanFile):
    # Plain application: built with `conan build`, never packaged.
    settings = "os", "arch", "compiler", "build_type"
    generators = "CMakeDeps", "CMakeToolchain"

    options = {
        "with_tests": [True, False]
    }

    default_options = {
        "with_tests": False
    }

    def requirements(self):
        self.requires("keyple-card-calypso-cpp-lib/[~3.2.2]")
        self.requires("keyple-card-calypso-crypto-legacysam-cpp-lib/[~1.0.1]")
        self.requires("keyple-card-calypso-crypto-pki-cpp-lib/[~0.2.4]")
        self.requires("keyple-card-generic-cpp-lib/[~4.0.0]")
        self.requires("keyple-common-cpp-api/[~2.0.2]")
        self.requires("keyple-plugin-cpp-api/[~2.3.2]")
        self.requires("keyple-plugin-stub-cpp-lib/[~2.2.2]")
        self.requires("keyple-plugin-pcsc-cpp-lib/[~2.6.3]")
        self.requires("keyple-service-cpp-lib/[~3.4.1]")
        self.requires("keyple-service-resource-cpp-lib/[~3.1.1]")
        self.requires("keyple-util-cpp-lib/[~2.4.1]")
        self.requires("keypop-card-cpp-api/[~2.0.1]")
        self.requires("keypop-reader-cpp-api/[~2.1.0]")

    def layout(self):
        cmake_layout(self)

    def build(self):
        cmake = CMake(self)
        cmake.configure()
        cmake.build()
