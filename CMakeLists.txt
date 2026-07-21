cmake_minimum_required(VERSION 3.16)

project(
    exchange_sim
    VERSION 0.1.0
    DESCRIPTION "Mini trading exchange simulator"
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(exchange_sim_lib
    src/book/OrderBook.cpp
    src/config/Config.cpp
    src/domain.cpp
    src/engine/MatchingEngine.cpp
    src/gateway/OrderGateway.cpp
    src/logging/EventLogger.cpp
    src/positions/PositionTracker.cpp
    src/protocol/BinaryParser.cpp
    src/protocol/TextParser.cpp
    src/replay/ReplayRunner.cpp
    src/risk/RiskManager.cpp
    src/sequencer/MarketDataSequencer.cpp
)

target_include_directories(exchange_sim_lib
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_compile_options(exchange_sim_lib
    PRIVATE
        $<$<CXX_COMPILER_ID:MSVC>:/W4>
        $<$<NOT:$<CXX_COMPILER_ID:MSVC>>:-Wall -Wextra -pedantic>
)

add_executable(exchange_sim
    src/main.cpp
)

target_link_libraries(exchange_sim
    PRIVATE
        exchange_sim_lib
)

add_executable(exchange_sim_tests
    tests/blocking_queue_tests.cpp
    tests/config_tests.cpp
    tests/domain_tests.cpp
    tests/event_logger_tests.cpp
    tests/matching_engine_tests.cpp
    tests/order_gateway_tests.cpp
    tests/order_book_tests.cpp
    tests/position_tracker_tests.cpp
    tests/protocol_text_parser_tests.cpp
    tests/replay_runner_tests.cpp
    tests/risk_manager_tests.cpp
    tests/sequencer_tests.cpp
)

target_link_libraries(exchange_sim_tests
    PRIVATE
        exchange_sim_lib
)

add_executable(exchange_sim_bench
    bench/throughput_bench.cpp
)

target_link_libraries(exchange_sim_bench
    PRIVATE
        exchange_sim_lib
)

enable_testing()

add_test(
    NAME exchange_sim_tests
    COMMAND exchange_sim_tests
)
