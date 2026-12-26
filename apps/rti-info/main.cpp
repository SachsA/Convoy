// Prints the RTI this build is linked against.
#include "hlacore/rti_info.h"

#include <iostream>

int main() {
    const auto info = convoy::hlacore::rtiInfo();
    std::cout << info.name << ' ' << info.version << '\n';
}
