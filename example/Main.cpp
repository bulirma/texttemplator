#include <iostream>
#include "spdlog/spdlog.h"
#include "texttemplator/TextTemplate.h"

int main(int argc, char** argv) {
    std::cout << "This program is gonna use standard library and my library." << std::endl;
    std::cout << "My library is gonna use only standard library." << std::endl;
    std::cout << "Therefore this program is gonna use only standard library." << std::endl;
    return 0;
}
