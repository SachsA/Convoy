#pragma once

#include <string>

namespace convoy::hlacore {

struct RtiInfo {
    std::string name;
    std::string version;
};

// Which RTI we are linked against. Needs no running RTI.
RtiInfo rtiInfo();

} // namespace convoy::hlacore
