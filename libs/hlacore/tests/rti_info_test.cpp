#include "hlacore/rti_info.h"

#include <RTI/RTI1516.h>
#include <gtest/gtest.h>

namespace convoy::hlacore {
namespace {

TEST(RtiInfo, NamesTheLinkedRti) {
    const RtiInfo info = rtiInfo();
    EXPECT_FALSE(info.name.empty());
    EXPECT_FALSE(info.version.empty());
}

// Proves that the RTI library links and loads, before any federation exists.
TEST(RtiInfo, FactoryCreatesAnAmbassador) {
    rti1516e::RTIambassadorFactory factory;
    EXPECT_NE(factory.createRTIambassador(), nullptr);
}

} // namespace
} // namespace convoy::hlacore
