#pragma once
#include <string>

enum class TrainStatus { OnTime, Delayed, Cancelled, Maintenance };

std::string trainStatusToString(TrainStatus s);

class Train {
    int         m_id;
    std::string m_name;
    std::string m_type;       // Express / Local / Freight
    int         m_capacity;
    TrainStatus m_status;
    std::string m_statusNote;

public:
    Train(int id,
          const std::string& name,
          const std::string& type,
          int capacity,
          TrainStatus status     = TrainStatus::OnTime,
          const std::string& statusNote = "");

    int                getId()         const;
    const std::string& getName()       const;
    const std::string& getType()       const;
    int                getCapacity()   const;
    TrainStatus        getStatus()     const;
    const std::string& getStatusNote() const;

    void setStatus(TrainStatus status, const std::string& note = "");

    void display() const;
};
