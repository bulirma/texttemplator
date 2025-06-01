#include <memory>
#include <vector>
#define CATCH_CONFIG_MAIN
#include "catch2/catch_test_macros.hpp"

#include <spdlog/spdlog.h>
#include <spdlog/sinks/stdout_sinks.h>

#include "texttemplator/exception/Exception.h"
#include "texttemplator/TextTemplate.h"

TEST_CASE("Text template: default range") {
    std::shared_ptr<spdlog::logger> logger = spdlog::stdout_logger_st("Test default range logger");
    logger->set_level(spdlog::level::warn);

    std::string template_text = "{{ a['b']['b'][:] }}";
    TextTemplate text_template(logger);
    text_template.set_str("a.b.b", "cd");

    std::string output;
    try {
        text_template.parse(template_text);
        output = text_template.eval();
    } catch (const Exception& e) {
        logger->error(e.what());
    }

    REQUIRE(output == "cd");
}

TEST_CASE("Text template: break, continue, match") {
    std::shared_ptr<spdlog::logger> logger = spdlog::stdout_logger_st("Test for block logger");
    logger->set_level(spdlog::level::warn);

    std::string template_text = std::string("\n") + 
        "{[- for (i = 0, i < #sequence, i = i + 1) -]}\n" +
        "{[ if (sequence[i: i + 3] ~ '^[A-Z]+$') { continue } -]}\n" +
        "{[ if (sequence[i] == 'A') { break } -]}\n" + 
        "{{ sequence[i] }}\n" + 
        "{[- end ]}";

    std::vector<std::string> inputs_outputs {
        "abcde", "abcde",
        "aABCc", "aBCc",
        "aABcd", "a"
    };

    TextTemplate text_template(logger);

    try {
        text_template.set_str("sequence", "init");
        text_template.parse(template_text, "\n");
        for (std::size_t i = 0; i < inputs_outputs.size(); i += 2) {
            text_template.set_str("sequence", inputs_outputs[i]);
            std::string output = text_template.eval();
            REQUIRE(output == inputs_outputs[i + 1]);
        }
    } catch (const Exception& e) {
        logger->error(e.what());
    }
}
