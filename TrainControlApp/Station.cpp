#include "Station.h"
#include <iostream>
#include <iomanip>

Station::Station(int id, const std::string& name, const std::string& location)
    : m_id(id), m_name(name), m_location(location) {}

int                Station::getId()       const { return m_id; }
const std::string& Station::getName()     const { return m_name; }
const std::string& Station::getLocation() const { return m_location; }

void Station::display() const {
    std::cout << std::left
              << std::setw(5)  << m_id
              << std::setw(28) << m_name
              << m_location << "\n";
}
