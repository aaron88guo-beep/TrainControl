#include "Track.h"
#include <iostream>
#include <iomanip>

std::string trackStatusToString(TrackStatus s) {
    switch (s) {
        case TrackStatus::Operational:      return "Operational";
        case TrackStatus::UnderMaintenance: return "Under Maintenance";
        case TrackStatus::Closed:           return "Closed";
    }
    return "Unknown";
}

Track::Track(int id, const std::string& name,
             int fromStationId, int toStationId,
             TrackStatus status, const std::string& note, const std::string& maintenanceDate)
    : m_id(id), m_name(name),
      m_fromStationId(fromStationId), m_toStationId(toStationId),
      m_status(status), m_maintenanceNote(note), m_maintenanceDate(maintenanceDate) {}

int                Track::getId()              const { return m_id; }
const std::string& Track::getName()            const { return m_name; }
int                Track::getFromStationId()   const { return m_fromStationId; }
int                Track::getToStationId()     const { return m_toStationId; }
TrackStatus        Track::getStatus()          const { return m_status; }
const std::string& Track::getMaintenanceNote() const { return m_maintenanceNote; }
const std::string& Track::getMaintenanceDate() const { return m_maintenanceDate; }

void Track::setStatus(TrackStatus status, const std::string& note, const std::string& date) {
    m_status          = status;
    m_maintenanceNote = note;
    m_maintenanceDate = date;
}

void Track::display() const {
    std::cout << std::left
              << std::setw(5)  << m_id
              << std::setw(30) << m_name
              << std::setw(22) << trackStatusToString(m_status);
    if (!m_maintenanceNote.empty())
        std::cout << m_maintenanceNote;
    if (!m_maintenanceDate.empty())
        std::cout << " (" << m_maintenanceDate << ")";
    std::cout << "\n";
}
