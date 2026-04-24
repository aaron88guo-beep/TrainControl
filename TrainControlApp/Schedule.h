#pragma once
#include "Stop.h"
#include <string>
#include <vector>

class Schedule {
    int              m_id;
    int              m_trainId;
    std::string      m_date;    // "YYYY-MM-DD"
    std::vector<Stop> m_stops;  // ordered stops

public:
    Schedule(int id, int trainId, const std::string& date);

    void addStop(int stationId, const std::string& time);

    int                       getId()      const;
    int                       getTrainId() const;
    const std::string&        getDate()    const;
    const std::vector<Stop>&  getStops()   const;

    bool hasStation(int stationId)   const;
    int  getStopIndex(int stationId) const; // -1 if not found
};
