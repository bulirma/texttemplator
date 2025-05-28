#include <fstream>
#include <filesystem>
#include <iostream>
#include <spdlog/spdlog.h>
#include <spdlog/sinks/stdout_sinks.h>
#include <string>

#include "texttemplator/TextTemplate.h"
#include "texttemplator/exception/Exception.h"


int main(int argc, char** argv) {
    if (argc != 5) {
        std::cerr << "wrong number of arguments" << std::endl;
        return 1;
    }

    int nums[4];
    for (int i = 0; i < 4; ++i) {
        std::size_t j;
        nums[i] = std::stoi(argv[1 + i], &j);
        if (argv[1 + i][j] != '\0') {
            std::cerr << "arguments must be numbers" << std::endl;
            return 1;
        }
        if (nums[i] < 1) {
            std::cerr << "numbers must be positive" << std::endl;
            return 1;
        }
    }

    std::filesystem::path bin_path(argv[0]);
    
    std::ifstream file(std::string(bin_path.parent_path()) + "/tree.handlebars");
    if (!file) {
        std::cerr << "cannot open the file" << std::endl;
        return 1;
    }
    std::string content((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());
    file.close();

    std::shared_ptr<spdlog::logger> logger = spdlog::stdout_logger_st("logger");
    logger->set_level(spdlog::level::warn);

    TextTemplate tree_template(logger);
    tree_template.set_int("l", nums[0]);
    tree_template.set_int("s", nums[1]);
    tree_template.set_int("w", nums[2]);
    tree_template.set_int("t", nums[3]);

    try {
        tree_template.parse(content);
        std::string output = tree_template.eval();

        std::cout << output;
    } catch (const Exception& e) {
        std::cerr << e.what() << std::endl;
        return 1;
    }

    return 0;
}
