#include "Schedule.h"

Schedule::Schedule(int id, int trainId, const std::string& date)
    : m_id(id), m_trainId(trainId), m_date(date) {}

void Schedule::addStop(int stationId, const std::string& time) {
    m_stops.emplace_back(stationId, time);
}

int                       Schedule::getId()      const { return m_id; }
int                       Schedule::getTrainId() const { return m_trainId; }
const std::string&        Schedule::getDate()    const { return m_date; }
const std::vector<Stop>&  Schedule::getStops()   const { return m_stops; }

bool Schedule::hasStation(int stationId) const {
    for (const auto& stop : m_stops)
        if (stop.stationId == stationId) return true;
    return false;
}

int Schedule::getStopIndex(int stationId) const {
    for (int i = 0; i < (int)m_stops.size(); ++i)
        if (m_stops[i].stationId == stationId) return i;
    return -1;
}
