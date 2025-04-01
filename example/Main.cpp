#include <cstddef>
#include <iostream>
#include <memory>
#include <string>
#include <vector>

#include "texttemplator/Alias.h"
#include "texttemplator/Context.h"
#include "texttemplator/lexer/Common.h"
#include "texttemplator/lexer/TextReader.h"

int main() {
    //std::string cmn = "{%";
    //std::string ctl = "{[";
    //std::string exp = "{{";
    //std::string text = "this is some text % with }} special symbols - !~ 3.4{{";
    //std::vector<std::unique_ptr<Token>> generated_token_list;
    //Position position;
    //TextReader reader(position, &generated_token_list, text, cmn, ctl, exp);
    //reader.read();
    //std::cout << position.m_index << " " << position.m_line << " " << position.m_column << std::endl;
    

    //Context ctx;
    //ctx.set_var<i64_t>("a", 7);
    
    std::string s = "s";
    std::string t = "s";
    s.append(t);

    return 0;
}
