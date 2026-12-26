import os

from conan import ConanFile
from conan.errors import ConanInvalidConfiguration
from conan.tools.apple import fix_apple_shared_install_name
from conan.tools.build import check_min_cppstd
from conan.tools.cmake import CMake, CMakeToolchain, cmake_layout
from conan.tools.files import copy, replace_in_file, rmdir
from conan.tools.scm import Git

required_conan_version = ">=2.0"


class OpenRTIConan(ConanFile):
    name = "openrti"
    description = "Open source HLA run-time infrastructure (IEEE 1516-2010, HLA Evolved API only)"
    license = "MPL-2.0"  # OpenRTI is offered under LGPL-2.1, LGPL-3.0 or MPL-2.0
    homepage = "https://sourceforge.net/projects/openrti/"
    topics = ("hla", "rti", "simulation", "ieee-1516")
    # Shared only: every RTI ships the same librti1516e, that is how they are swapped.
    package_type = "shared-library"
    settings = "os", "arch", "compiler", "build_type"

    # Conan version -> upstream commit. The last tagged release (0.10.0, 2022)
    # declares cmake_minimum_required(2.6), which CMake 4 refuses to configure,
    # so we pin a commit of the 0.11.0 development branch.
    _commits = {"0.11.0-dev.20260108": "6e31e0cd50de1852813a98679e8731ad2c97e54b"}

    def validate(self):
        if self.settings.os not in ("Linux", "Macos"):
            raise ConanInvalidConfiguration("This recipe is only tested on Linux and macOS")
        # From C++17 on the headers use std::unique_ptr and noexcept instead of
        # std::auto_ptr and dynamic exception specifications, both removed.
        check_min_cppstd(self, 17)

    def layout(self):
        cmake_layout(self, src_folder="src")

    def source(self):
        git = Git(self)
        git.clone("https://git.code.sf.net/p/openrti/OpenRTI", target=".")
        git.checkout(self._commits[str(self.version)])
        # The upstream test suite takes several minutes: not part of packaging.
        replace_in_file(self, "CMakeLists.txt", "add_subdirectory(tests)", "")

    def generate(self):
        tc = CMakeToolchain(self)
        tc.cache_variables["OPENRTI_BUILD_SHARED"] = True
        tc.cache_variables["OPENRTI_ENABLE_RTI13"] = False
        tc.cache_variables["OPENRTI_ENABLE_RTI1516"] = False
        tc.cache_variables["OPENRTI_ENABLE_RTI1516E"] = True
        tc.cache_variables["OPENRTI_ENABLE_PYTHON_BINDINGS"] = False
        tc.generate()

    def build(self):
        cmake = CMake(self)
        cmake.configure()
        cmake.build()

    def package(self):
        for pattern in ("LICENSE", "mpl-2.0.txt"):
            copy(self, pattern, self.source_folder, os.path.join(self.package_folder, "licenses"))
        CMake(self).install()
        rmdir(self, os.path.join(self.package_folder, "lib", "pkgconfig"))
        fix_apple_shared_install_name(self)

    def package_info(self):
        self.cpp_info.set_property("cmake_file_name", "OpenRTI")

        core = self.cpp_info.components["core"]
        core.set_property("cmake_target_name", "OpenRTI::core")
        core.libs = ["OpenRTI"]
        core.includedirs = []
        if self.settings.os == "Linux":
            core.system_libs = ["pthread", "rt"]

        fedtime = self.cpp_info.components["fedtime1516e"]
        fedtime.set_property("cmake_target_name", "OpenRTI::fedtime1516e")
        fedtime.libs = ["fedtime1516e"]
        fedtime.includedirs = [os.path.join("include", "rti1516e")]

        rti = self.cpp_info.components["rti1516e"]
        rti.set_property("cmake_target_name", "OpenRTI::rti1516e")
        rti.libs = ["rti1516e"]
        rti.includedirs = [os.path.join("include", "rti1516e")]
        rti.requires = ["fedtime1516e", "core"]
