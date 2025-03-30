#include <cstddef>
#include <iostream>
#include <memory>
#include <string>
#include <vector>

#include "texttemplator/lexer/Common.h"
#include "texttemplator/lexer/TextReader.h"

int main(int argc, char** argv) {
    std::string cmn = "{%";
    std::string ctl = "{[";
    std::string exp = "{{";
    std::string text = "this is some text % with }} special symbols - !~ 3.4{{";
    std::vector<std::unique_ptr<Token>> generated_token_list;
    Position position;
    TextReader reader(position, &generated_token_list, text, cmn, ctl, exp);
    reader.read();
    std::cout << position.m_index << " " << position.m_line << " " << position.m_column << std::endl;
    return 0;
}
