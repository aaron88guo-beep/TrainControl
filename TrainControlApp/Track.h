#pragma once
#include <string>

enum class TrackStatus { Operational, UnderMaintenance, Closed };

std::string trackStatusToString(TrackStatus s);

class Track {
    int         m_id;
    std::string m_name;
    int         m_fromStationId;
    int         m_toStationId;
    TrackStatus m_status;
    std::string m_maintenanceNote;
    std::string m_maintenanceDate;

public:
    Track(int id,
          const std::string& name,
          int fromStationId,
          int toStationId,
          TrackStatus status               = TrackStatus::Operational,
          const std::string& note          = "",
          const std::string& maintenanceDate = "");

    int                getId()              const;
    const std::string& getName()            const;
    int                getFromStationId()   const;
    int                getToStationId()     const;
    TrackStatus        getStatus()          const;
    const std::string& getMaintenanceNote() const;
    const std::string& getMaintenanceDate() const;

    void setStatus(TrackStatus status,
                   const std::string& note = "",
                   const std::string& date = "");

    void display() const;
};
