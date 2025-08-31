#include <filesystem>
#include <fstream>
#include <spdlog/spdlog.h>
#include <spdlog/sinks/stdout_sinks.h>

#include "texttemplator/TextTemplate.h"
#include "texttemplator/exception/Exception.h"


int main(int argc, char** argv) {

    std::filesystem::path bin_path(argv[0]);
    
    std::ifstream file(bin_path.parent_path().string() + "/presentation.handlebars");
    if (!file) {
        std::cerr << "cannot open the file" << std::endl;
        return 1;
    }
    std::string content((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());
    file.close();

    std::shared_ptr<spdlog::logger> logger = spdlog::stdout_logger_st("logger");
    logger->set_level(spdlog::level::warn);

    TextTemplate list_template(logger);


    try {
        list_template.parse(content);
        std::string output = list_template.eval();

        std::cout << output;
    } catch (const Exception& e) {
        std::cerr << e.what() << std::endl;
        return 1;
    }

    return 0;
}
