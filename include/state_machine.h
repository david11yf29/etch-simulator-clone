#pragma once
#include <string>
#include <optional>

enum class State { Idle, Pumping, Processing, Alarm };

enum class Event { Start, PressureReady, ProcessDone, Fault, Reset };

std::optional<State> nextState(State s, Event e);

std::string toString(State s);