#include <iostream>
#include <memory>
#include <spdlog/spdlog.h>
#include <spdlog/sinks/stdout_sinks.h>

#include "texttemplator/Alias.h"
#include "texttemplator/ast/node/ContainerNode.h"
#include "texttemplator/ast/parser/Parser.h"
#include "texttemplator/exception/Exception.h"
#include "texttemplator/lexer/Lexer.h"
#include "texttemplator/variable/Memory.h"



int main() {
    TemplateDirectives default_directives;
    std::shared_ptr<spdlog::logger> logger = spdlog::stdout_logger_st("Test logger");
    logger->set_level(spdlog::level::trace);

    std::string nl(NEWLINE);
    std::string template_text = 
        "{[" + nl +
        "    sum = 0" + nl +
        "    if (limit > 0)" + nl +
        "-]}" + nl +
        "{[" + nl +
        "    sum = 0" + nl +
        "    for (i = 0, i < limit, i = i + 1) {" + nl +
        "        multiples_of_ten[i] = i * 10" + nl +
        "        sum = sum + i" + nl +
        "    }" + nl +
        "]}" + nl +
        "{[- else if (to_print) -]}" + nl +
        "sum: {{ sum }}" + nl +
        "{[ if (limit > 0) -]}" + nl +
        "multiples of ten:" + nl +
        "    {[ for (i = 0, i < limit, i = i + 1) ]}" + nl +
        "    {{ multiples_of_ten[i] }}" + nl +
        "    {[- end -]}" + nl +
        "{[- end -]}" + nl +
        "{[ else -]}" + nl +
        "nothing to compute, nothing to print" + nl +
        "{[- end ]}" + nl +
        "{#- clear #}(end of template here - this message is not mandatory)";

    Lexer lexer(default_directives, logger);
    std::unique_ptr<token_list_t> tokens;
    try {
        tokens = lexer.tokenize(template_text);
    } catch (const Exception& e) {
        logger->error(e.what());
    }
    
    std::shared_ptr<Memory> memory = std::make_shared<Memory>();
    memory->new_int_var("limit", 0);
    memory->new_bool_var("to_print", true);

    //logger->set_level(spdlog::level::trace);
    Parser parser(*tokens, memory, logger);


    ContainerNode root(logger, Position());
    //root = parser.parse();
    try {
        root = parser.parse();
    } catch (const Exception& e) {
        logger->error(e.what());
    }

    try {
        root.print_tree(std::cout);
    } catch (const Exception& e) {
        logger->error(e.what());
    }
    std::cout << std::endl;

    return 0;
}
