#include "hlacore/wide_string.h"

#include <bit>
#include <cstddef>
#include <cstdint>

namespace convoy::hlacore {

namespace {

static_assert(sizeof(wchar_t) == 4, "UTF-16 wchar_t (Windows) is not supported");

constexpr std::uint32_t kReplacement = 0xFFFD;

constexpr bool isScalarValue(std::uint32_t cp) {
    return cp <= 0x10FFFF && (cp < 0xD800 || cp > 0xDFFF);
}

void appendUtf8(std::string& out, std::uint32_t cp) {
    const auto byte = [&out](std::uint32_t value) { out.push_back(static_cast<char>(value)); };
    if (cp < 0x80) {
        byte(cp);
    } else if (cp < 0x800) {
        byte(0xC0 | (cp >> 6));
        byte(0x80 | (cp & 0x3F));
    } else if (cp < 0x10000) {
        byte(0xE0 | (cp >> 12));
        byte(0x80 | ((cp >> 6) & 0x3F));
        byte(0x80 | (cp & 0x3F));
    } else {
        byte(0xF0 | (cp >> 18));
        byte(0x80 | ((cp >> 12) & 0x3F));
        byte(0x80 | ((cp >> 6) & 0x3F));
        byte(0x80 | (cp & 0x3F));
    }
}

} // namespace

std::string toUtf8(std::wstring_view wide) {
    std::string out;
    out.reserve(wide.size());
    for (const wchar_t c : wide) {
        const auto cp = std::bit_cast<std::uint32_t>(c);
        appendUtf8(out, isScalarValue(cp) ? cp : kReplacement);
    }
    return out;
}

std::wstring toWide(std::string_view utf8) {
    std::wstring out;
    out.reserve(utf8.size());

    std::size_t i = 0;
    while (i < utf8.size()) {
        const auto    lead     = static_cast<unsigned char>(utf8[i++]);
        std::uint32_t cp       = lead;
        int           trailing = 0;
        std::uint32_t minimum  = 0; // smallest value this length may encode
        if (lead >= 0xF0 && lead < 0xF8) {
            cp       = lead & 0x07U;
            trailing = 3;
            minimum  = 0x10000;
        } else if (lead >= 0xE0 && lead < 0xF0) {
            cp       = lead & 0x0FU;
            trailing = 2;
            minimum  = 0x800;
        } else if (lead >= 0xC0 && lead < 0xE0) {
            cp       = lead & 0x1FU;
            trailing = 1;
            minimum  = 0x80;
        } else if (lead >= 0x80) {
            cp = kReplacement;
        }

        while (trailing > 0 && i < utf8.size() &&
               (static_cast<unsigned char>(utf8[i]) & 0xC0U) == 0x80U) {
            cp = (cp << 6) | (static_cast<unsigned char>(utf8[i++]) & 0x3FU);
            --trailing;
        }
        const bool valid = trailing == 0 && cp >= minimum && isScalarValue(cp);
        out.push_back(static_cast<wchar_t>(valid ? cp : kReplacement));
    }
    return out;
}

} // namespace convoy::hlacore
