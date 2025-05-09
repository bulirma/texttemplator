#define CATCH_CONFIG_MAIN
#include "catch2/catch_test_macros.hpp"

#include "texttemplator/Alias.h"
#include "texttemplator/variable/AssocArrVariable.h"
#include "texttemplator/variable/StrVariable.h"
#include "texttemplator/variable/IntVariable.h"
#include "texttemplator/variable/Memory.h"
#include "texttemplator/variable/Variable.h"


TEST_CASE("Memory basic test") {
    Memory memory;
    memory.new_int_var("a", 32);
    memory.new_str_var("b", "cee");

    Variable* a_var = memory.get_var("a");

    REQUIRE(a_var->type() == VarType::INT);

    IntVariable* a = dynamic_cast<IntVariable*>(a_var);

    REQUIRE(a->value() == 32);

    std::string a_name = memory.get_var_name(a->id());

    REQUIRE(a_name == "a");

    Variable* b_var = memory.get_var("b");

    REQUIRE(b_var->type() == VarType::STRING);

    StrVariable* b = dynamic_cast<StrVariable*>(b_var);

    REQUIRE(b->value() == "cee");

    std::string b_name = memory.get_var_name(b->id());

    REQUIRE(b_name == "b");
}

TEST_CASE("Memory assoc test") {
    Memory memory;
    memory.new_int_var("a.b", 64);

    Variable* a_var = memory.get_var("a");

    REQUIRE(a_var->type() == VarType::ASSOC_ARR);

    AssocArrVariable* a_assoc = dynamic_cast<AssocArrVariable*>(a_var);
    ts_t ab_var_id = a_assoc->get_var_id("b");
    Variable* ab_var = memory.get_var(ab_var_id);

    REQUIRE(ab_var->type() == VarType::INT);

    IntVariable* ab = dynamic_cast<IntVariable*>(ab_var);

    REQUIRE(ab->value() == 64);

    std::string ab_name = memory.get_var_name(ab->id());

    REQUIRE(ab_name == "a.b");

    ts_t ac_var_id = a_assoc->get_var_id("c");
    Variable* ac_var = memory.get_var(ac_var_id);

    REQUIRE(ac_var->type() == VarType::NIL);
}
