#include "Passenger.h"
#include <iostream>
#include <iomanip>

Passenger::Passenger(int id, const std::string& name,
                     const std::string& email, const std::string& phone)
    : m_id(id), m_name(name), m_email(email), m_phone(phone) {}

int                Passenger::getId()    const { return m_id; }
const std::string& Passenger::getName()  const { return m_name; }
const std::string& Passenger::getEmail() const { return m_email; }
const std::string& Passenger::getPhone() const { return m_phone; }

void Passenger::display() const {
    std::cout << std::left
              << std::setw(5)  << m_id
              << std::setw(20) << m_name
              << std::setw(28) << m_email
              << m_phone << "\n";
}
