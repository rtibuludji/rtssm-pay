
#include <new>
#include <string>
#include <typeinfo>
#include <utility>

#if defined(RTSSMPAY_USE_QUILL_MODULE)
import quill;
#define QUILL_USE_MODULE
#else
#include "quill/Backend.h"
#include "quill/Frontend.h"
#include "quill/Logger.h"
#include "quill/sinks/ConsoleSink.h"
#endif

#include "quill/bundled/fmt/format.h"
#include "quill/LogMacros.h"

int main() {
    quill::BackendOptions backend_options;
    quill::Backend::start(backend_options);

    auto console_sink = quill::Frontend::create_or_get_sink<quill::ConsoleSink>("sink_id_1");
    auto* logger = quill::Frontend::create_or_get_logger("root", std::move(console_sink));

    logger->set_log_level(quill::LogLevel::TraceL3);

    fmtquill::print(stderr, "An internal warning message occurred!\n");

    int a = 123;
    std::string l = "log";
    LOG_INFO(logger, "A {} message with number {}", l, a);

    return 0;
}