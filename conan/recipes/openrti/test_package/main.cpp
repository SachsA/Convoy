#include <RTI/RTI1516.h>

#include <iostream>

int main() {
    rti1516e::RTIambassadorFactory factory;
    const auto                     ambassador = factory.createRTIambassador();
    std::wcout << rti1516e::rtiName() << L" " << rti1516e::rtiVersion() << L"\n";
    return ambassador ? 0 : 1;
}
