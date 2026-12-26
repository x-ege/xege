#include <graphics.h>

#include <chrono>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <thread>

int main(int argc, char** argv)
{
    const char* mode = argc == 1 ? "return" : argv[1];
    if (argc > 2 || (std::strcmp(mode, "return") != 0 && std::strcmp(mode, "closegraph") != 0)) {
        std::cerr << "expected return or closegraph mode\n";
        return 2;
    }

    // Bound initialization and static teardown without waiting for stream locks.
    std::thread([] {
        std::this_thread::sleep_for(std::chrono::seconds(8));
        std::_Exit(1);
    }).detach();

    std::cout << mode << ": initgraph begin" << std::endl;
    ege::initgraph(16, 16, ege::INIT_HIDE);
    if (ege::getwidth() != 16 || ege::getheight() != 16 || ege::getbuffer(ege::gettarget()) == nullptr) {
        std::cerr << mode << ": initgraph did not create a 16x16 drawing page\n";
        return 1;
    }
    std::cout << mode << ": initgraph complete" << std::endl;
    if (std::strcmp(mode, "closegraph") == 0) {
        std::cout << mode << ": closegraph begin" << std::endl;
        ege::closegraph();
        std::cout << mode << ": closegraph complete" << std::endl;
    }
    std::cout << mode << ": return 42" << std::endl;
    return 42;
}
