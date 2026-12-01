
#include <format>
#include <iostream>
#include <string>

#include "version.hpp"
#include "console.hpp"


static void banner() {

    std::cout << std::format("      _                                      \n");
    std::cout << std::format("  _ _| |_ _______ __ ___ _ __  __ _ _  _   | VERSION: {}\n", RTSSMPAY_CONSOLE_VERSION);
    std::cout << std::format(" | '_|  _(_-<_-< '  \\___| '_ \\/ _` | || |  | {} \n", RTSSMPAY_CONSOLE_BUILD);
    std::cout << std::format(" |_|  \\__/__/__/_|_|_|  | .__/\\__,_|\\_, |  | \n");
    std::cout << std::format("                        |_|         |__/   | \n\n");
}

static void welcome()
{
    std::cout << std::endl;
    std::cout << "press Ctrl^C to exit\n";
}


int main() {
    banner();
    welcome();
    
    rtssmpay::console::Run();

    return 0;
}