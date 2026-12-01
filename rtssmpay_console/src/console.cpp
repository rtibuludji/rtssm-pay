
#include <format>

#include "linenoise.hpp"
#include "console.hpp"

namespace rtssmpay::console {

constexpr const char* FILE_HISTORY = ".rtssmpay_console_history";
constexpr const char* PROMPT_BASE  = "\x1b[1;32mpayssm";

void Run() {

    int exit = 0;

    linenoise::LoadHistory(FILE_HISTORY);

    std::string prompt;
    std::string line;

    while (!exit) {
        prompt = std::format("{} {} >>\x1b[0m ",PROMPT_BASE, "offline");
        exit = linenoise::Readline(prompt.c_str(), line);
        if (exit) {
            break;
        }
    }

    linenoise::SaveHistory(FILE_HISTORY);
}

}