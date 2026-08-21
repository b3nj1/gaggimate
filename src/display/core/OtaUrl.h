#pragma once
#ifndef OTA_URL_H
#define OTA_URL_H

#include <string>

// Builds the GitHub releases URL used for OTA update checks: `customUrl` if
// non-empty, else `defaultUrl`, with a trailing slash and the "latest" or
// "tag/nightly" channel path appended. Pure string logic, factored out of
// WebUIPlugin so it's host-testable (see test/test_ota_url).
std::string buildOtaReleaseUrl(const std::string &customUrl, const std::string &defaultUrl, const std::string &channel);

#endif // OTA_URL_H
