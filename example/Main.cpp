#include <iostream>
#include <iterator>
#include <memory>
#include <spdlog/spdlog.h>
#include <spdlog/sinks/stdout_sinks.h>
#include <string>

#include "texttemplator/Alias.h"
#include "texttemplator/ast/node/BoolNode.h"
#include "texttemplator/ast/node/ContainerNode.h"
#include "texttemplator/ast/parser/ControlDirectiveParser.h"
#include "texttemplator/ast/parser/ExpressionParser.h"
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

    // dummy condition node
    //std::unique_ptr<BoolNode> condition = BoolNode(logger, Position position, bool value)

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


    ContainerNode root(logger, Position());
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

    std::string output;
    root.eval(output);

    std::cout << output;

    return 0;
}
