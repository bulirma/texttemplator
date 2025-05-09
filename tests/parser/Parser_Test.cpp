#include <memory>
#define CATCH_CONFIG_MAIN
#include "catch2/catch_test_macros.hpp"

#include <spdlog/spdlog.h>
#include <spdlog/sinks/stdout_sinks.h>

#include "texttemplator/ast/parser/Parser.h"
#include "texttemplator/exception/Exception.h"
#include "texttemplator/lexer/Lexer.h"
#include "texttemplator/lexer/TokenTextRepr.h"
#include "texttemplator/variable/Memory.h"

TEST_CASE("Parser: for block") {
    TemplateDirectives default_directives;
    std::shared_ptr<spdlog::logger> logger = spdlog::stdout_logger_st("Test for block logger");
    logger->set_level(spdlog::level::info);

    std::string nl(NEWLINE);
    std::string template_text = 
        "numbers from 1 to 10:" + nl +
        "{[ for (i = 1, i <= 10, i = i + 1) ]}" + nl +
        "- {{ i }}: ({{ number_names[i] }})" + nl +
        "{[ end ]}" + nl +
        "(end of template here - this message is not mandatory)";

    std::string structure = 
        "containter([1:1]" + nl +
        "    text([1:1]" + nl +
        "        'numbers from 1 to 10:\\n'" + nl +
        "    )," + nl +
        "    for([2:4] (assign([2:11]: var([2:9]|I| `i`) = int([2:13]: 1)), leq([2:18]: var([2:16]|I| `i`) <= int([2:21]: 10)), assign([2:27]: var([2:25]|I| `i`) = sum([2:31]: var([2:29]|I| `i`) + int([2:33]: 1))))" + nl +
        "        text([2:38]" + nl +
        "            '\\n- '" + nl +
        "        )," + nl +
        "var([3:6]|I| `i`)," + nl +
        "        text([3:10]" + nl +
        "            ': ('" + nl +
        "        )," + nl +
        "index([3:28] | var([3:16]|A| `number_names`)[var([3:29]|I| `i`)])," + nl +
        "        text([3:34]" + nl +
        "            ')\\n'" + nl +
        "        )," + nl +
        "    )," + nl +
        "    text([4:10]" + nl +
        "        '\\n(end of template here - this message is not mandatory)'" + nl +
        "    )," + nl +
        ")";
    
    Lexer lexer(default_directives, logger);
    std::unique_ptr<token_list_t> tokens;
    try {
        tokens = lexer.tokenize(template_text);
    } catch (const Exception& e) {
        logger->error(e.what());
    }

    
    std::shared_ptr<Memory> memory = std::make_shared<Memory>();
    memory->new_str_var("number_names.1", "one");
    memory->new_str_var("number_names.2", "two");
    memory->new_str_var("number_names.3", "three");
    memory->new_str_var("number_names.4", "for");
    memory->new_str_var("number_names.5", "five");
    memory->new_str_var("number_names.6", "six");
    memory->new_str_var("number_names.7", "seven");
    memory->new_str_var("number_names.8", "eight");
    memory->new_str_var("number_names.9", "nine");
    memory->new_str_var("number_names.10", "ten");

    logger->set_level(spdlog::level::trace);
    Parser parser(*tokens, memory, logger);

    ContainerNode root(logger, Position());
    try {
        root = parser.parse();
    } catch (const Exception& e) {
        logger->error(e.what());
    }
    
    std::stringstream ss;
    root.print_tree(ss);
    REQUIRE(ss.str() == structure);
}

TEST_CASE("Parser: if block") {
    TemplateDirectives default_directives;
    std::shared_ptr<spdlog::logger> logger = spdlog::stdout_logger_st("Test if block logger");
    logger->set_level(spdlog::level::info);

    std::string nl(NEWLINE);
    std::string template_text = 
        "numbers from 1 to 10:" + nl +
        "{[ for (i = 1, i <= 10, i = i + 1) ]}" + nl +
        "- {{ i }}: ({{ number_names[i] }})" + nl +
        "{[ end ]}" + nl +
        "(end of template here - this message is not mandatory)";

    std::string structure = 
        "containter([1:1]" + nl +
        "    text([1:1]" + nl +
        "        'numbers from 1 to 10:\\n'" + nl +
        "    )," + nl +
        "    for([2:4] (assign([2:11]: var([2:9]|I| `i`) = int([2:13]: 1)), leq([2:18]: var([2:16]|I| `i`) <= int([2:21]: 10)), assign([2:27]: var([2:25]|I| `i`) = sum([2:31]: var([2:29]|I| `i`) + int([2:33]: 1))))" + nl +
        "        text([2:38]" + nl +
        "            '\\n- '" + nl +
        "        )," + nl +
        "var([3:6]|I| `i`)," + nl +
        "        text([3:10]" + nl +
        "            ': ('" + nl +
        "        )," + nl +
        "index([3:28] | var([3:16]|A| `number_names`)[var([3:29]|I| `i`)])," + nl +
        "        text([3:34]" + nl +
        "            ')\\n'" + nl +
        "        )," + nl +
        "    )," + nl +
        "    text([4:10]" + nl +
        "        '\\n(end of template here - this message is not mandatory)'" + nl +
        "    )," + nl +
        ")";
    
    Lexer lexer(default_directives, logger);
    std::unique_ptr<token_list_t> tokens;
    try {
        tokens = lexer.tokenize(template_text);
    } catch (const Exception& e) {
        logger->error(e.what());
    }

    
    std::shared_ptr<Memory> memory = std::make_shared<Memory>();
    memory->new_str_var("number_names.1", "one");
    memory->new_str_var("number_names.2", "two");
    memory->new_str_var("number_names.3", "three");
    memory->new_str_var("number_names.4", "four");
    memory->new_str_var("number_names.5", "five");
    memory->new_str_var("number_names.6", "six");
    memory->new_str_var("number_names.7", "seven");
    memory->new_str_var("number_names.8", "eight");
    memory->new_str_var("number_names.9", "nine");
    memory->new_str_var("number_names.10", "ten");

    logger->set_level(spdlog::level::trace);
    Parser parser(*tokens, memory, logger);

    ContainerNode root(logger, Position());
    try {
        root = parser.parse();
    } catch (const Exception& e) {
        logger->error(e.what());
    }
    
    std::stringstream ss;
    root.print_tree(ss);
    REQUIRE(ss.str() == structure);
}
