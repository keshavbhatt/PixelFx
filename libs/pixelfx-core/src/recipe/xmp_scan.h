// SPDX-License-Identifier: Apache-2.0
// Finds properties in an XMP packet by their prefix ("exif:", "crs:"), as attributes and as
// elements. Loops only, never std::regex: its matcher calls itself for every character, so a
// value or a run of spaces of some twenty thousand characters overflows a thread's stack.
#pragma once

#include <cstddef>
#include <optional>
#include <string>
#include <string_view>

namespace pfx::detail {

// name="value" or name='value'. Views point into the scanned text; the name has no prefix.
struct XmpAttribute
{
    std::size_t begin = 0; // the prefix's first letter
    std::size_t end = 0;   // after the closing quote
    std::string_view name;
    std::string_view value;
};

// <prefix:name ...>body</prefix:name>, or <prefix:name .../> with an empty body.
struct XmpElement
{
    std::size_t begin = 0; // the opening "<"
    std::size_t end = 0;   // after the closing ">"
    std::string_view name;
    std::string_view attributes; // what stands between the name and the ">" or "/>"
    std::string_view body;
    bool selfClosed = false;
};

// The next one at or after `from` whose name starts with `prefix`; anything malformed or left
// open is passed over. An element ends at the first closing tag of its name.
[[nodiscard]] std::optional<XmpAttribute> nextXmpAttribute(std::string_view text, std::string_view prefix,
                                                           std::size_t from);
[[nodiscard]] std::optional<XmpElement> nextXmpElement(std::string_view text, std::string_view prefix,
                                                       std::size_t from);

// The text without the attributes (and the spaces before them) and elements of `prefix` whose
// name starts with `name`.
[[nodiscard]] std::string withoutXmpProperties(std::string_view text, std::string_view prefix,
                                               std::string_view name);

// Without the spaces, tabs and line ends at both ends.
[[nodiscard]] std::string_view trimXmp(std::string_view text);

} // namespace pfx::detail
