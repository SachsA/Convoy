#include "hlacore/wide_string.h"

#include <gtest/gtest.h>

namespace convoy::hlacore {
namespace {

TEST(WideString, RoundTripsEveryUtf8Length) {
    // 1, 2, 3 and 4 byte sequences.
    const std::string utf8 = "Leopard 2 \xC3\xA9 \xE2\x82\xAC \xF0\x9F\x9A\x9A";
    EXPECT_EQ(toUtf8(toWide(utf8)), utf8);
    EXPECT_EQ(toWide(utf8), L"Leopard 2 \u00E9 \u20AC \U0001F69A");
}

TEST(WideString, HandlesEmptyStrings) {
    EXPECT_TRUE(toUtf8(L"").empty());
    EXPECT_TRUE(toWide("").empty());
}

TEST(WideString, ReplacesInvalidUtf8) {
    EXPECT_EQ(toWide("a\x80z"), L"a\uFFFDz");     // stray continuation byte
    EXPECT_EQ(toWide("a\xE2\x82"), L"a\uFFFD");   // truncated sequence
    EXPECT_EQ(toWide("\xC0\x80"), L"\uFFFD");     // overlong NUL
    EXPECT_EQ(toWide("\xED\xA0\x80"), L"\uFFFD"); // encoded surrogate
}

TEST(WideString, ReplacesInvalidCodePoints) {
    EXPECT_EQ(toUtf8(std::wstring(1, static_cast<wchar_t>(0xD800))), "\xEF\xBF\xBD");
    EXPECT_EQ(toUtf8(std::wstring(1, static_cast<wchar_t>(0x110000))), "\xEF\xBF\xBD");
}

} // namespace
} // namespace convoy::hlacore
