#define CATCH_CONFIG_MAIN
#include "catch2/catch_test_macros.hpp"

#include <spdlog/spdlog.h>
#include <spdlog/sinks/stdout_sinks.h>

#include "texttemplator/variable/AssocArrVariable.h"

TEST_CASE("Associative array variable") {
    AssocArrVariable memory("memory");
    Variable* a = memory.get_var("a");

    REQUIRE(memory.name() == "memory");
    REQUIRE(a->name() == "a");
}
