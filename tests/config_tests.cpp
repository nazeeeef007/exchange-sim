#include "config/Config.hpp"

#include <cassert>
#include <cstdio>
#include <fstream>
#include <string>

int configTests() {
    const auto parsed = exchange::config::Config::parse(
        "# exchange config\n"
        "max_order_quantity = 100\n"
        "max_position= 250\n"
        "log_path = events.log\n"
    );

    assert(parsed);
    assert(parsed->has("max_order_quantity"));
    assert(parsed->getInt("max_order_quantity") == 100);
    assert(parsed->getInt("max_position") == 250);
    assert(parsed->getString("log_path") == "events.log");
    assert(parsed->getStringOr("missing_path", "fallback.log") == "fallback.log");
    assert(parsed->getIntOr("missing_limit", 42) == 42);

    const auto invalidLine = exchange::config::Config::parse("not valid\n");
    assert(!invalidLine);

    const auto invalidInt = exchange::config::Config::parse("limit=12abc\n");
    assert(invalidInt);
    assert(!invalidInt->getInt("limit"));

    const std::string path = "config_test.cfg";
    {
        std::ofstream output(path);
        output << "mode=paper\n";
    }

    const auto fromFile = exchange::config::Config::loadFromFile(path);
    assert(fromFile);
    assert(fromFile->getString("mode") == "paper");

    std::remove(path.c_str());
    assert(!exchange::config::Config::loadFromFile("missing_config.cfg"));

    return 0;
}

