#pragma once

#include <string>
#include <string_view>

namespace convoy::hlacore {

// The HLA C++ API speaks std::wstring everywhere. We keep UTF-8 std::string in
// our own code and convert at the boundary. Assumes a 32-bit wchar_t (Linux and
// macOS). Invalid input becomes U+FFFD, it never throws.
std::string  toUtf8(std::wstring_view wide);
std::wstring toWide(std::string_view utf8);

} // namespace convoy::hlacore
