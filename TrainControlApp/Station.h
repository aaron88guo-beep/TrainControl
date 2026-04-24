#pragma once
#include <string>

class Station {
    int         m_id;
    std::string m_name;
    std::string m_location;

public:
    Station(int id, const std::string& name, const std::string& location);

    int                getId()       const;
    const std::string& getName()     const;
    const std::string& getLocation() const;

    void display() const;
};
