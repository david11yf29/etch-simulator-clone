#include "state_machine.h"

std::optional<State> nextState(State s, Event e) {
    if (e == Event::Fault) return State::Alarm;

    switch (s)
    {
        case State::Idle:
            if (e == Event::Start) return State::Pumping;
            break;

        case State::Pumping:
            if (e == Event::PressureReady) return State::Processing;
            break;

        case State::Processing:
            if (e == Event::ProcessDone) return State::Idle;
            break;

        case State::Alarm:
            if (e == Event::Reset) return State::Idle;
            break;
    }

    return std::nullopt;
}