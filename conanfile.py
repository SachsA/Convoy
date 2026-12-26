from conan import ConanFile
from conan.tools.cmake import CMakeDeps, CMakeToolchain, cmake_layout


class ConvoyConan(ConanFile):
    settings = "os", "arch", "compiler", "build_type"

    def requirements(self):
        # Not on ConanCenter: export conan/recipes/openrti first (see README.md).
        self.requires("openrti/0.11.0-dev.20260108")

    def build_requirements(self):
        self.test_requires("gtest/1.15.0")

    def layout(self):
        cmake_layout(self)

    def generate(self):
        CMakeDeps(self).generate()
        tc = CMakeToolchain(self)
        tc.cache_variables["CMAKE_EXPORT_COMPILE_COMMANDS"] = True
        tc.generate()
