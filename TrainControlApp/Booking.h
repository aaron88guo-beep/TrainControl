#pragma once
#include <string>

class Booking {
    int         m_id;
    int         m_passengerId;
    int         m_scheduleId;
    int         m_fromStationId;
    int         m_toStationId;
    std::string m_seat;
    bool        m_confirmed;

public:
    Booking(int id,
            int passengerId,
            int scheduleId,
            int fromStationId,
            int toStationId,
            const std::string& seat);

    int                getId()            const;
    int                getPassengerId()   const;
    int                getScheduleId()    const;
    int                getFromStationId() const;
    int                getToStationId()   const;
    const std::string& getSeat()          const;
    bool               isConfirmed()      const;

    void cancel();

    void display() const;
};
