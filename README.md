# Mini Trading Exchange Simulator

A multi-module C++17 learning project for trading-firm-style systems work.

The simulator reads order commands, parses them, checks risk, matches orders in
price-time priority order, emits trades, updates positions/PnL, and can replay
command logs deterministically.

## Build

On this machine, use the MinGW CMake generator:

```powershell
cmake -S exchange-sim -B exchange-sim\build-mingw -G "MinGW Makefiles"
cmake --build exchange-sim\build-mingw
```

Run tests:

```powershell
ctest --test-dir exchange-sim\build-mingw --output-on-failure
```

## Run

Replay the sample command file:

```powershell
.\exchange-sim\build-mingw\exchange_sim.exe --replay exchange-sim\data\sample_replay.txt --config exchange-sim\data\sample.cfg --log exchange-sim\data\events.log
```

Expected shape:

```text
replay lines=6 applied=5 rejected=0 trades=1
```

Run the benchmark:

```powershell
.\exchange-sim\build-mingw\exchange_sim_bench.exe
```

## Text Protocol

```text
ADD <id> <BUY|SELL> <symbol> <price> <quantity>
CANCEL <id>
MODIFY <id> <newQuantity>
```

Example:

```text
ADD 1 BUY AAPL 100 50
ADD 2 SELL AAPL 101 40
ADD 3 SELL AAPL 100 20
CANCEL 1
MODIFY 2 10
```

## Config

Simple `key=value` format:

```text
max_order_quantity=100
max_position=1000
max_notional=1000000
log_path=events.log
```

Blank lines and lines starting with `#` are ignored.

## Modules

- `domain`: shared `Order`, `Trade`, and `Side` types.
- `protocol`: text and binary parsers that produce typed commands.
- `book`: single-symbol price-time-priority order book.
- `engine`: multi-symbol matching engine.
- `risk`: pre-trade max quantity, position, and notional checks.
- `positions`: net position, average price, and realized PnL tracking.
- `gateway`: orchestration layer for risk, matching, positions, and logging.
- `replay`: deterministic replay from command files.
- `logging`: append-only command/trade/reject event logging.
- `sequencer`: sequence-number validation.
- `queues`: bounded blocking queue for threaded handoff.
- `bench`: parser plus gateway throughput benchmark.
- `tests`: assert-based module tests.

## Learning Path

Good next improvements:

1. Integrate `MarketDataSequencer` into replay/gateway input.
2. Add a threaded mode using `BlockingQueue`.
3. Split tests into separate CTest executables.
4. Add latency percentiles to the benchmark.
5. Add binary replay files.
6. Add final book/position summary output from the CLI.

