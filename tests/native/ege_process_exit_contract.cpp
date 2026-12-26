#include <graphics.h>

#include <cstring>
#include <iostream>

int main(int argc, char* argv[])
{
    const char* mode = argc == 1 ? "return" : argv[1];
    if (argc > 2 || (std::strcmp(mode, "return") != 0 && std::strcmp(mode, "closegraph") != 0)) {
        std::cerr << "usage: ege_process_exit_contract [return|closegraph]\n";
        return 1;
    }

    std::cerr << mode << ": initgraph" << std::endl;
    ege::initgraph(16, 16, ege::INIT_HIDE);
    if (ege::getwidth() != 16 || ege::getheight() != 16 || ege::getHWnd() != nullptr) {
        std::cerr << mode << ": expected a 16x16 headless canvas\n";
        return 1;
    }
    std::cerr << mode << ": initgraph completed" << std::endl;
    if (std::strcmp(mode, "closegraph") == 0) {
        ege::closegraph();
        std::cerr << mode << ": closegraph completed" << std::endl;
        std::cout << "closegraph" << std::endl;
    } else {
        std::cout << "return" << std::endl;
    }
    std::cerr << mode << ": returning 42" << std::endl;
    return 42;
}
