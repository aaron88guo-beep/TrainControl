#pragma once
#include "TrainControlSystem.h"

class StaffUI {
    TrainControlSystem& m_sys;

    void displaySchedule(const Schedule& sch) const;

    // Train management
    void manageTrains();
    void viewTrains();
    void addTrain();
    void updateTrainStatus();

    // Schedule management
    void manageSchedules();
    void viewSchedules();
    void addSchedule();
    void cancelSchedule();

    // Track management
    void manageTracks();
    void viewTracks();
    void addTrack();
    void updateTrackStatus();

    // Passenger management
    void managePassengers();
    void viewPassengers();
    void viewAllBookings();

    void systemOverview();

public:
    explicit StaffUI(TrainControlSystem& sys);
    void show();
};
