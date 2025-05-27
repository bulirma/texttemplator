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
        "container([1:1]" + nl +
        "    text([1:1]" + nl +
        "        'numbers from 1 to 10:\\n'" + nl +
        "    )," + nl +
        "    for([2:4] (assign([2:11]: var([2:9]|I| `i`) = int([2:13]: 1)), leq([2:18]: var([2:16]|I| `i`) <= int([2:21]: 10)), assign([2:27]: var([2:25]|I| `i`) = sum([2:31]: var([2:29]|I| `i`) + int([2:33]: 1))))" + nl +
        "        text([2:38]" + nl +
        "            '\\n- '" + nl +
        "        )," + nl +
        "        var([3:6]|I| `i`)," + nl +
        "        text([3:10]" + nl +
        "            ': ('" + nl +
        "        )," + nl +
        "        index([3:28] | var([3:16]|A| `number_names`)[var([3:29]|I| `i`)])," + nl +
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

    std::unique_ptr<ContainerNode> root;
    try {
        root = parser.parse();
    } catch (const Exception& e) {
        logger->error(e.what());
    }
    
    std::stringstream ss;
    root->print_tree(ss);
    REQUIRE(ss.str() == structure);
}

TEST_CASE("Parser: if block") {
    TemplateDirectives default_directives;
    std::shared_ptr<spdlog::logger> logger = spdlog::stdout_logger_st("Test logger");
    logger->set_level(spdlog::level::trace);

    std::string nl(NEWLINE);
    std::string template_text = 
/*1*/   "{[" + nl +
/*2*/   "    sum = 0" + nl +
/*3*/   "    if (limit > 0)" + nl +
/*4*/   "-]}" + nl +
/*5*/   "{[" + nl +
/*6*/   "    sum = 0" + nl +
/*7*/   "    for (i = 0, i < limit, i = i + 1) {" + nl +
/*8*/   "        multiples_of_ten[i] = i * 10" + nl +
/*9*/   "        sum = sum + i" + nl +
/*10*/  "    }" + nl +
/*11*/  "]}" + nl +
/*12*/  "{[- else if (to_print) -]}" + nl +
/*13*/  "sum: {{ sum }}" + nl +
/*14*/  "{[ if (print_limit > 0) -]}" + nl +
/*15*/  "multiples of ten:" + nl +
/*16*/  "    {[ for (i = 0, i < print_limit, i = i + 1) ]}" + nl +
/*17*/  "    {{ multiples_of_ten[i] }}" + nl +
/*18*/  "    {[- end -]}" + nl +
/*19*/  "{[- end -]}" + nl +
/*20*/  "{[ else -]}" + nl +
/*21*/  "nothing to compute, nothing to print" + nl +
/*22*/  "{[- end ]}" + nl +
/*23*/  "{#- clear #}(end of template here - this message is not mandatory)";

    std::string structure =
        "container([1:1]" + nl +
        "    assign([2:9]: var([2:5]|I| `sum`) = int([2:11]: 0))," + nl +
        "    if([3:5] (gt([3:15]: var([3:9]|I| `limit`) > int([3:17]: 0)))" + nl +
        "        text([4:4]" + nl +
        "            ''" + nl +
        "        )," + nl +
        "        assign([6:9]: var([6:5]|I| `sum`) = int([6:11]: 0))," + nl +
        "        for([7:5] (assign([7:12]: var([7:10]|I| `i`) = int([7:14]: 0)), lt([7:19]: var([7:17]|I| `i`) < var([7:21]|I| `limit`)), assign([7:30]: var([7:28]|I| `i`) = sum([7:34]: var([7:32]|I| `i`) + int([7:36]: 1))))" + nl +
        "            assign([8:29]: index([8:25] | var([8:9]|A| `multiples_of_ten`)[var([8:26]|I| `i`)]) = mult([8:33]: var([8:31]|I| `i`) * int([8:35]: 10)))," + nl +
        "            assign([9:13]: var([9:9]|I| `sum`) = sum([9:19]: var([9:15]|I| `sum`) + var([9:21]|I| `i`)))," + nl +
        "        )," + nl +
        "        text([11:3]" + nl +
        "            ''" + nl +
        "        )," + nl +
        "    else" + nl +
        "        if([12:10] (var([12:14]|B| `to_print`))" + nl +
        "            text([12:27]" + nl +
        "                'sum: '" + nl +
        "            )," + nl +
        "            var([13:9]|I| `sum`)," + nl +
        "            text([13:15]" + nl +
        "                '\\n'" + nl +
        "            )," + nl +
        "            if([14:4] (gt([14:20]: var([14:8]|I| `print_limit`) > int([14:22]: 0)))" + nl +
        "                text([14:28]" + nl +
        "                    'multiples of ten:\\n    '" + nl +
        "                )," + nl +
        "                for([16:8] (assign([16:15]: var([16:13]|I| `i`) = int([16:17]: 0)), lt([16:22]: var([16:20]|I| `i`) < var([16:24]|I| `print_limit`)), assign([16:39]: var([16:37]|I| `i`) = sum([16:43]: var([16:41]|I| `i`) + int([16:45]: 1))))" + nl +
        "                    text([16:50]" + nl +
        "                        '\\n    '" + nl +
        "                    )," + nl +
        "                    index([17:24] | var([17:8]|A| `multiples_of_ten`)[var([17:25]|I| `i`)])," + nl +
        "                    text([17:30]" + nl +
        "                        ''" + nl +
        "                    )," + nl +
        "                )," + nl +
        "                text([18:16]" + nl +
        "                    ''" + nl +
        "                )," + nl +
        "            )," + nl +
        "            text([19:12]" + nl +
        "                ''" + nl +
        "            )," + nl +
        "        else" + nl +
        "            container([20:4]" + nl +
        "                text([20:12]" + nl +
        "                    'nothing to compute, nothing to print'" + nl +
        "                )," + nl +
        "            )" + nl +
        "        )" + nl +
        "    )," + nl +
        "    text([22:11]" + nl +
        "        ''" + nl +
        "    )," + nl +
        "    text([23:13]" + nl +
        "        '(end of template here - this message is not mandatory)'" + nl +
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
    memory->new_int_var("limit", 0);
    memory->new_int_var("print_limit", 8);
    memory->new_bool_var("to_print", true);
    memory->new_int_var("multiples_of_ten.0", 0);
    memory->new_int_var("multiples_of_ten.1", 10);
    memory->new_int_var("multiples_of_ten.2", 20);
    memory->new_int_var("multiples_of_ten.3", 30);
    memory->new_int_var("multiples_of_ten.4", 40);
    memory->new_int_var("multiples_of_ten.5", 50);
    memory->new_int_var("multiples_of_ten.6", 60);
    memory->new_int_var("multiples_of_ten.7", 70);

    //logger->set_level(spdlog::level::trace);
    Parser parser(*tokens, memory, logger);


    std::unique_ptr<ContainerNode> root;
    try {
        root = parser.parse();
    } catch (const Exception& e) {
        logger->error(e.what());
    }

    std::stringstream ss;
    root->print_tree(ss);
    REQUIRE(ss.str() == structure);
}
