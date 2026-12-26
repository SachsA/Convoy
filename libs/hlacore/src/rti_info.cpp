#include "hlacore/rti_info.h"

#include "hlacore/wide_string.h"

#include <RTI/RTI1516.h>

namespace convoy::hlacore {

RtiInfo rtiInfo() {
    return {.name = toUtf8(rti1516e::rtiName()), .version = toUtf8(rti1516e::rtiVersion())};
}

} // namespace convoy::hlacore
