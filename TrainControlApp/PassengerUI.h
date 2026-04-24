#pragma once
#include "TrainControlSystem.h"

class PassengerUI {
    TrainControlSystem& m_sys;

    void displaySchedule(const Schedule& sch) const;

    void viewAllSchedules();
    void searchByStation();
    void checkTrainStatus();
    void bookTicket();
    void viewMyBookings();
    void cancelBooking();

public:
    explicit PassengerUI(TrainControlSystem& sys);
    void show();
};
