#pragma once
#include <string>

struct Stop {
    int         stationId;
    std::string time;   // "HH:MM"

    Stop(int stationId, const std::string& time)
        : stationId(stationId), time(time) {}
};
