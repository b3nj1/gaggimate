#include "OtaUrl.h"

std::string buildOtaReleaseUrl(const std::string &customUrl, const std::string &defaultUrl, const std::string &channel) {
    std::string base = customUrl.empty() ? defaultUrl : customUrl;
    if (base.empty() || base.back() != '/') {
        base += '/';
    }
    base += (channel == "latest") ? "latest" : "tag/nightly";
    return base;
}
