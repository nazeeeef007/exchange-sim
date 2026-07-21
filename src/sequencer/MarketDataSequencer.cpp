#include "sequencer/MarketDataSequencer.hpp"

namespace exchange::sequencer {

MarketDataSequencer::MarketDataSequencer(std::uint64_t firstExpectedSequence)
    : nextExpectedSequence(firstExpectedSequence) {
}

SequenceResult MarketDataSequencer::apply(std::uint64_t sequence) {
    if (sequence < nextExpectedSequence) {
        return SequenceResult{
            SequenceStatus::Duplicate,
            nextExpectedSequence,
            sequence
        };
    }

    if (sequence > nextExpectedSequence) {
        return SequenceResult{
            SequenceStatus::GapDetected,
            nextExpectedSequence,
            sequence
        };
    }

    ++nextExpectedSequence;
    return SequenceResult{
        SequenceStatus::Applied,
        nextExpectedSequence,
        sequence
    };
}

SequenceResult MarketDataSequencer::reset(std::uint64_t nextSequence) {
    nextExpectedSequence = nextSequence;
    return SequenceResult{
        SequenceStatus::Reset,
        nextExpectedSequence,
        nextSequence
    };
}

std::uint64_t MarketDataSequencer::expected() const {
    return nextExpectedSequence;
}

} // namespace exchange::sequencer

