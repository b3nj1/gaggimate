// Unit tests: OTA release-URL builder (buildOtaReleaseUrl).
// Host-side, no ESP32/Arduino runtime — pio test -e native_ota_url.

#include <unity.h>

#include "OtaUrl.cpp"

void setUp() {}
void tearDown() {}

static const std::string kDefaultUrl = "https://github.com/jniebuhr/gaggimate/releases/";

void test_default_url_latest_channel() {
    TEST_ASSERT_EQUAL_STRING("https://github.com/jniebuhr/gaggimate/releases/latest",
                              buildOtaReleaseUrl("", kDefaultUrl, "latest").c_str());
}

void test_default_url_nightly_channel() {
    TEST_ASSERT_EQUAL_STRING("https://github.com/jniebuhr/gaggimate/releases/tag/nightly",
                              buildOtaReleaseUrl("", kDefaultUrl, "nightly").c_str());
}

void test_custom_url_used_when_set() {
    TEST_ASSERT_EQUAL_STRING(
        "https://github.com/b3nj1/gaggimate/releases/latest",
        buildOtaReleaseUrl("https://github.com/b3nj1/gaggimate/releases/", kDefaultUrl, "latest").c_str());
}

void test_custom_url_missing_trailing_slash_gets_one() {
    TEST_ASSERT_EQUAL_STRING(
        "https://github.com/b3nj1/gaggimate/releases/latest",
        buildOtaReleaseUrl("https://github.com/b3nj1/gaggimate/releases", kDefaultUrl, "latest").c_str());
}

void test_unknown_channel_falls_back_to_nightly() {
    TEST_ASSERT_EQUAL_STRING("https://github.com/jniebuhr/gaggimate/releases/tag/nightly",
                              buildOtaReleaseUrl("", kDefaultUrl, "bogus").c_str());
}

int main(int argc, char **argv) {
    UNITY_BEGIN();
    RUN_TEST(test_default_url_latest_channel);
    RUN_TEST(test_default_url_nightly_channel);
    RUN_TEST(test_custom_url_used_when_set);
    RUN_TEST(test_custom_url_missing_trailing_slash_gets_one);
    RUN_TEST(test_unknown_channel_falls_back_to_nightly);
    UNITY_END();
    return 0;
}
