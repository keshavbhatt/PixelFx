#pragma once

#include <QString>

namespace pixelfx::core {

/// Where PixelFx points people on the web.
[[nodiscard]] inline QString sourceUrl()
{
    return QStringLiteral("https://github.com/keshavbhatt/PixelFx");
}
[[nodiscard]] inline QString issuesUrl()
{
    return QStringLiteral("https://github.com/keshavbhatt/PixelFx/issues");
}
/// The online guide is the repository's wiki.
[[nodiscard]] inline QString guideUrl()
{
    return QStringLiteral("https://github.com/keshavbhatt/PixelFx/wiki");
}

} // namespace pixelfx::core
