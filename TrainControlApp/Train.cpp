#include "Train.h"
#include <iostream>
#include <iomanip>

std::string trainStatusToString(TrainStatus s) {
    switch (s) {
        case TrainStatus::OnTime:      return "On Time";
        case TrainStatus::Delayed:     return "Delayed";
        case TrainStatus::Cancelled:   return "Cancelled";
        case TrainStatus::Maintenance: return "Maintenance";
    }
    return "Unknown";
}

Train::Train(int id, const std::string& name, const std::string& type,
             int capacity, TrainStatus status, const std::string& statusNote)
    : m_id(id), m_name(name), m_type(type),
      m_capacity(capacity), m_status(status), m_statusNote(statusNote) {}

int                Train::getId()         const { return m_id; }
const std::string& Train::getName()       const { return m_name; }
const std::string& Train::getType()       const { return m_type; }
int                Train::getCapacity()   const { return m_capacity; }
TrainStatus        Train::getStatus()     const { return m_status; }
const std::string& Train::getStatusNote() const { return m_statusNote; }

void Train::setStatus(TrainStatus status, const std::string& note) {
    m_status     = status;
    m_statusNote = note;
}

void Train::display() const {
    std::cout << std::left
              << std::setw(5)  << m_id
              << std::setw(25) << m_name
              << std::setw(10) << m_type
              << std::setw(10) << m_capacity
              << trainStatusToString(m_status);
    if (!m_statusNote.empty())
        std::cout << " (" << m_statusNote << ")";
    std::cout << "\n";
}
