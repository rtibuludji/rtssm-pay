
#include "spdlog/spdlog.h"

#include "version.hpp"
#include "config.hpp"

int main() {

    rtssmpay::host::config::Host hostConfig = rtssmpay::host::config::LoadConfig({});

    spdlog::info("rtssmpay_host: version {}:{}", RTSSMPAY_HOST_VERSION, RTSSMPAY_HOST_BUILD);

    return 0;
}