#pragma once
/**
 * @file MarketDataSequencer.hpp
 *
 * Sequence-number validator for deterministic market/order event processing.
 *
 * Many trading feeds include monotonically increasing sequence numbers. The
 * engine must detect missing messages before applying later updates, otherwise
 * the local book can silently diverge from the exchange.
 */
#include <cstdint>

namespace exchange::sequencer {

enum class SequenceStatus {
    Applied,
    Duplicate,
    GapDetected,
    Reset
};

struct SequenceResult {
    SequenceStatus status = SequenceStatus::Applied;
    std::uint64_t expectedSequence = 0;
    std::uint64_t receivedSequence = 0;
};

class MarketDataSequencer {
public:
    explicit MarketDataSequencer(std::uint64_t firstExpectedSequence = 1);

    SequenceResult apply(std::uint64_t sequence);
    SequenceResult reset(std::uint64_t nextExpectedSequence);
    std::uint64_t expected() const;

private:
    std::uint64_t nextExpectedSequence = 1;
};

} // namespace exchange::sequencer

