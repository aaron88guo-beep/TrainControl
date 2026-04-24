#pragma once
#include <string>

class Passenger {
    int         m_id;
    std::string m_name;
    std::string m_email;
    std::string m_phone;

public:
    Passenger(int id,
              const std::string& name,
              const std::string& email,
              const std::string& phone);

    int                getId()    const;
    const std::string& getName()  const;
    const std::string& getEmail() const;
    const std::string& getPhone() const;

    void display() const;
};
