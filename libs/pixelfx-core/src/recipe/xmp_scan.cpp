// SPDX-License-Identifier: Apache-2.0
#include "recipe/xmp_scan.h"

#include <algorithm>

namespace pfx::detail {

namespace {

constexpr std::string_view kSpaces = " \t\r\n\f\v";

bool isNameLetter(char c)
{
    return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9');
}

std::size_t skipName(std::string_view text, std::size_t at)
{
    while (at < text.size() && isNameLetter(text[at])) {
        ++at;
    }
    return at;
}

std::size_t skipSpaces(std::string_view text, std::size_t at)
{
    return std::min(text.find_first_not_of(kSpaces, at), text.size());
}

// Where the first </qualified> at or after `from` starts and ends.
struct ClosingTag
{
    std::size_t begin = 0;
    std::size_t end = 0;
};

std::optional<ClosingTag> closingTag(std::string_view text, std::string_view qualified, std::size_t from)
{
    const std::string open = "</" + std::string(qualified);
    for (std::size_t at = text.find(open, from); at != std::string_view::npos;
         at = text.find(open, at + open.size())) {
        const std::size_t end = skipSpaces(text, at + open.size());
        if (end < text.size() && text[end] == '>') {
            return ClosingTag{at, end + 1};
        }
    }
    return std::nullopt;
}

} // namespace

std::optional<XmpAttribute> nextXmpAttribute(std::string_view text, std::string_view prefix, std::size_t from)
{
    for (std::size_t at = text.find(prefix, from); at != std::string_view::npos;
         at = text.find(prefix, at + prefix.size())) {
        const std::size_t nameAt = at + prefix.size();
        const std::size_t nameEnd = skipName(text, nameAt);
        const std::size_t equals = skipSpaces(text, nameEnd);
        if (nameEnd == nameAt || equals >= text.size() || text[equals] != '=') {
            continue;
        }
        const std::size_t quote = skipSpaces(text, equals + 1);
        if (quote >= text.size() || (text[quote] != '"' && text[quote] != '\'')) {
            continue;
        }
        const std::size_t close = text.find(text[quote], quote + 1);
        if (close == std::string_view::npos) {
            continue;
        }
        return XmpAttribute{at, close + 1, text.substr(nameAt, nameEnd - nameAt),
                            text.substr(quote + 1, close - quote - 1)};
    }
    return std::nullopt;
}

std::optional<XmpElement> nextXmpElement(std::string_view text, std::string_view prefix, std::size_t from)
{
    const std::string open = "<" + std::string(prefix);
    for (std::size_t at = text.find(open, from); at != std::string_view::npos;
         at = text.find(open, at + open.size())) {
        const std::size_t nameAt = at + open.size();
        const std::size_t nameEnd = skipName(text, nameAt);
        const std::size_t tagEnd = text.find('>', nameEnd);
        if (nameEnd == nameAt || tagEnd == std::string_view::npos ||
            (text[nameEnd] != '>' && text[nameEnd] != '/' &&
             kSpaces.find(text[nameEnd]) == std::string_view::npos)) {
            continue;
        }
        const std::string_view name = text.substr(nameAt, nameEnd - nameAt);
        if (tagEnd > nameEnd && text[tagEnd - 1] == '/') {
            return XmpElement{at, tagEnd + 1, name, text.substr(nameEnd, tagEnd - 1 - nameEnd), {}, true};
        }
        const auto close = closingTag(text, text.substr(at + 1, nameEnd - at - 1), tagEnd + 1);
        if (!close) {
            continue;
        }
        return XmpElement{at,
                          close->end,
                          name,
                          text.substr(nameEnd, tagEnd - nameEnd),
                          text.substr(tagEnd + 1, close->begin - tagEnd - 1),
                          false};
    }
    return std::nullopt;
}

std::string withoutXmpProperties(std::string_view text, std::string_view prefix, std::string_view name)
{
    std::string attributesGone;
    std::size_t copied = 0;
    std::size_t from = 0;
    while (const auto a = nextXmpAttribute(text, prefix, from)) {
        from = a->end;
        // An attribute stands after a space; without one this is text that only looks like it.
        const std::string_view before = text.substr(copied, a->begin - copied);
        const std::size_t kept = before.find_last_not_of(kSpaces) + 1; // npos + 1 is 0
        if (a->name.starts_with(name) && kept < before.size()) {
            attributesGone.append(before.substr(0, kept));
            copied = a->end;
        }
    }
    attributesGone.append(text.substr(copied));

    std::string out;
    const std::string_view rest = attributesGone;
    copied = 0;
    from = 0;
    while (const auto e = nextXmpElement(rest, prefix, from)) {
        if (!e->name.starts_with(name)) {
            from = e->begin + 1; // it may hold one
            continue;
        }
        out.append(rest.substr(copied, e->begin - copied));
        copied = e->end;
        from = e->end;
    }
    out.append(rest.substr(copied));
    return out;
}

std::string_view trimXmp(std::string_view text)
{
    const std::size_t first = text.find_first_not_of(kSpaces);
    if (first == std::string_view::npos) {
        return {};
    }
    return text.substr(first, text.find_last_not_of(kSpaces) - first + 1);
}

} // namespace pfx::detail
