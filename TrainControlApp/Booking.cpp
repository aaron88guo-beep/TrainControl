#include "Booking.h"
#include <iostream>
#include <iomanip>

Booking::Booking(int id, int passengerId, int scheduleId,
                 int fromStationId, int toStationId, const std::string& seat)
    : m_id(id), m_passengerId(passengerId), m_scheduleId(scheduleId),
      m_fromStationId(fromStationId), m_toStationId(toStationId),
      m_seat(seat), m_confirmed(true) {}

int                Booking::getId()            const { return m_id; }
int                Booking::getPassengerId()   const { return m_passengerId; }
int                Booking::getScheduleId()    const { return m_scheduleId; }
int                Booking::getFromStationId() const { return m_fromStationId; }
int                Booking::getToStationId()   const { return m_toStationId; }
const std::string& Booking::getSeat()          const { return m_seat; }
bool               Booking::isConfirmed()      const { return m_confirmed; }

void Booking::cancel() {
    m_confirmed = false;
}

void Booking::display() const {
    std::cout << std::left
              << std::setw(8)  << m_id
              << std::setw(8)  << m_passengerId
              << std::setw(10) << m_scheduleId
              << std::setw(6)  << m_seat
              << (m_confirmed ? "Confirmed" : "Cancelled") << "\n";
}
