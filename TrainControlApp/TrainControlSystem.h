#pragma once
#include "Station.h"
#include "Train.h"
#include "Schedule.h"
#include "Track.h"
#include "Passenger.h"
#include "Booking.h"
#include <vector>
#include <string>

class TrainControlSystem {
    std::vector<Station>   m_stations;
    std::vector<Train>     m_trains;
    std::vector<Schedule>  m_schedules;
    std::vector<Track>     m_tracks;
    std::vector<Passenger> m_passengers;
    std::vector<Booking>   m_bookings;

    int m_nextStationId   = 1;
    int m_nextTrainId     = 1;
    int m_nextScheduleId  = 1;
    int m_nextTrackId     = 1;
    int m_nextPassengerId = 1;
    int m_nextBookingId   = 1;

public:
    TrainControlSystem();

    void seedData();

    // ---- Stations ----
    Station&                addStation(const std::string& name, const std::string& location);
    Station*                findStation(int id);
    std::vector<Station>&   getStations();
    std::string             getStationName(int id) const;

    // ---- Trains ----
    Train&                  addTrain(const std::string& name, const std::string& type, int capacity,
                                     TrainStatus status = TrainStatus::OnTime,
                                     const std::string& note = "");
    Train*                  findTrain(int id);
    std::vector<Train>&     getTrains();

    // ---- Schedules ----
    Schedule&               addSchedule(int trainId, const std::string& date);
    Schedule*               findSchedule(int id);
    std::vector<Schedule>&  getSchedules();
    void                    removeSchedule(int id);
    std::vector<Schedule*>  findSchedulesByStation(int stationId);

    // ---- Tracks ----
    Track&                  addTrack(const std::string& name, int fromStationId, int toStationId,
                                     TrackStatus status = TrackStatus::Operational,
                                     const std::string& note = "",
                                     const std::string& date = "");
    Track*                  findTrack(int id);
    std::vector<Track>&     getTracks();

    // ---- Passengers ----
    Passenger&              addPassenger(const std::string& name, const std::string& email,
                                         const std::string& phone);
    Passenger*              findPassenger(int id);
    std::vector<Passenger>& getPassengers();

    // ---- Bookings ----
    Booking&                addBooking(int passengerId, int scheduleId,
                                       int fromStationId, int toStationId,
                                       const std::string& seat);
    Booking*                findBooking(int id);
    std::vector<Booking>&   getBookings();
    std::vector<Booking*>   findBookingsByPassenger(int passengerId);
    int                     countConfirmedBookings(int scheduleId) const;
    void                    cancelBookingsForSchedule(int scheduleId);

    // ---- Overview ----
    void displayOverview() const;
};
