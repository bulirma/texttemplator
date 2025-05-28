#include <fstream>
#include <filesystem>
#include <ios>
#include <iostream>
#include <random>
#include <spdlog/spdlog.h>
#include <spdlog/sinks/stdout_sinks.h>
#include <sstream>
#include <string>

#include "texttemplator/TextTemplate.h"
#include "texttemplator/exception/Exception.h"


class RCG {
private:
    std::mt19937 m_gen;
    std::uniform_int_distribution<> m_channel_dist;

public:
    RCG(): m_gen() {
        std::random_device rd;
        m_gen.seed(rd());
        m_channel_dist = std::uniform_int_distribution<>(0, 255);
    }

    std::string next_color() {
        bool all_low = true;
        int channels[3];
        for (int i = 0; i < 3; ++i) {
            channels[i] = m_channel_dist(m_gen);
            if (channels[i] > 127) {
                all_low = false;
            }
        }
        if (all_low) {
            int c = m_channel_dist(m_gen) % 3;
            channels[c] = 255 - channels[c];
        }
        int color = 0;
        for (int i = 0; i < 3; ++i) {
            color *= 256;
            color += channels[i];
        }
        std::stringstream ss;
        ss << std::hex << color;
        return ss.str();
    }
};

int main(int argc, char** argv) {
    if (argc != 2) {
        std::cerr << "wrong number of arguments" << std::endl;
        return 1;
    }

    std::filesystem::path bin_path(argv[0]);
    
    std::ifstream file(std::string(bin_path.parent_path()) + "/shopping-list.html");
    if (!file) {
        std::cerr << "cannot open the file" << std::endl;
        return 1;
    }
    std::string content((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());
    file.close();

    std::shared_ptr<spdlog::logger> logger = spdlog::stdout_logger_st("logger");
    logger->set_level(spdlog::level::warn);

    TextTemplate list_template(logger);

    std::ifstream listfile(argv[1]);
    if (!file) {
        std::cerr << "cannot open the list file" << std::endl;
        return 1;
    }

    std::string line;
    std::string customer = "";
    std::string color = "";
    int items = 0;
    RCG rcg;
    while (std::getline(listfile, line)) {
        std::istringstream ss(line);
        std::string first; 
        ss >> first;
        if (first == "#") {
            ss >> customer;
            color = rcg.next_color();
            continue;
        }
        if (customer.empty()) {
            std::cerr << "customer has to have a name" << std::endl;
            return 1;
        }
        std::string item_prefix = "items." + std::to_string(items) + ".";
        std::string name_customer = item_prefix + "customer";
        std::string name_customer_color = item_prefix + "customer_color";
        std::string name_name = item_prefix + "name";
        list_template.set_str(name_customer, customer);
        list_template.set_str(name_customer_color, color);
        list_template.set_str(name_name, first);
        ++items;
    }
    listfile.close();
    list_template.set_int("items.count", items);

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
