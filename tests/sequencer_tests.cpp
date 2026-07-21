#include "sequencer/MarketDataSequencer.hpp"

#include <cassert>

int sequencerTests() {
    exchange::sequencer::MarketDataSequencer sequencer;

    const auto first = sequencer.apply(1);
    assert(first.status == exchange::sequencer::SequenceStatus::Applied);
    assert(first.expectedSequence == 2);
    assert(first.receivedSequence == 1);
    assert(sequencer.expected() == 2);

    const auto duplicate = sequencer.apply(1);
    assert(duplicate.status == exchange::sequencer::SequenceStatus::Duplicate);
    assert(duplicate.expectedSequence == 2);
    assert(duplicate.receivedSequence == 1);
    assert(sequencer.expected() == 2);

    const auto gap = sequencer.apply(4);
    assert(gap.status == exchange::sequencer::SequenceStatus::GapDetected);
    assert(gap.expectedSequence == 2);
    assert(gap.receivedSequence == 4);
    assert(sequencer.expected() == 2);

    const auto second = sequencer.apply(2);
    assert(second.status == exchange::sequencer::SequenceStatus::Applied);
    assert(sequencer.expected() == 3);

    const auto reset = sequencer.reset(10);
    assert(reset.status == exchange::sequencer::SequenceStatus::Reset);
    assert(reset.expectedSequence == 10);
    assert(sequencer.expected() == 10);

    const auto afterReset = sequencer.apply(10);
    assert(afterReset.status == exchange::sequencer::SequenceStatus::Applied);
    assert(sequencer.expected() == 11);

    return 0;
}

