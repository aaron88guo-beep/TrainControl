#include "TrainControlSystem.h"
#include <iostream>
#include <algorithm>

TrainControlSystem::TrainControlSystem() {}

// ============================================================================
// SEED DATA
// ============================================================================

void TrainControlSystem::seedData() {
    addStation("London Euston",       "London");
    addStation("Milton Keynes",        "Milton Keynes");
    addStation("Birmingham New Street","Birmingham");
    addStation("Manchester Piccadilly","Manchester");
    addStation("Liverpool Lime Street","Liverpool");
    addStation("Leeds",               "Leeds");

    addTrain("Avanti Express 101", "Express", 300, TrainStatus::OnTime,      "");
    addTrain("Avanti Express 202", "Express", 300, TrainStatus::Delayed,     "Signal fault at Milton Keynes");
    addTrain("Northern Local 301", "Local",   150, TrainStatus::OnTime,      "");
    addTrain("TransPennine 401",   "Express", 250, TrainStatus::OnTime,      "");
    addTrain("Freight Hauler 501", "Freight",   0, TrainStatus::Maintenance, "Scheduled engine service");

    auto& s1 = addSchedule(1, "2026-04-24");
    s1.addStop(1, "08:00"); s1.addStop(2, "08:35"); s1.addStop(3, "09:10");

    auto& s2 = addSchedule(2, "2026-04-24");
    s2.addStop(1, "09:00"); s2.addStop(2, "09:45"); s2.addStop(3, "10:30"); s2.addStop(4, "11:45");

    auto& s3 = addSchedule(3, "2026-04-24");
    s3.addStop(4, "10:00"); s3.addStop(5, "10:45");

    auto& s4 = addSchedule(4, "2026-04-24");
    s4.addStop(3, "12:00"); s4.addStop(6, "13:15");

    addTrack("London - Milton Keynes",     1, 2, TrackStatus::Operational,      "", "");
    addTrack("Milton Keynes - Birmingham", 2, 3, TrackStatus::Operational,      "", "");
    addTrack("Birmingham - Manchester",    3, 4, TrackStatus::UnderMaintenance, "Track resurfacing works", "2026-04-24");
    addTrack("Manchester - Liverpool",     4, 5, TrackStatus::Operational,      "", "");
    addTrack("Birmingham - Leeds",         3, 6, TrackStatus::Operational,      "", "");

    addPassenger("Alice Johnson", "alice@email.com", "07700 900001");
    addPassenger("Bob Smith",     "bob@email.com",   "07700 900002");
    addPassenger("Carol White",   "carol@email.com", "07700 900003");

    addBooking(1, 1, 1, 3, "1A");
    addBooking(2, 2, 1, 4, "5B");
    addBooking(3, 3, 4, 5, "2C");
}

// ============================================================================
// STATIONS
// ============================================================================

Station& TrainControlSystem::addStation(const std::string& name, const std::string& location) {
    m_stations.emplace_back(m_nextStationId++, name, location);
    return m_stations.back();
}

Station* TrainControlSystem::findStation(int id) {
    for (auto& s : m_stations)
        if (s.getId() == id) return &s;
    return nullptr;
}

std::vector<Station>& TrainControlSystem::getStations() { return m_stations; }

std::string TrainControlSystem::getStationName(int id) const {
    for (const auto& s : m_stations)
        if (s.getId() == id) return s.getName();
    return "Unknown";
}

// ============================================================================
// TRAINS
// ============================================================================

Train& TrainControlSystem::addTrain(const std::string& name, const std::string& type,
                                    int capacity, TrainStatus status, const std::string& note) {
    m_trains.emplace_back(m_nextTrainId++, name, type, capacity, status, note);
    return m_trains.back();
}

Train* TrainControlSystem::findTrain(int id) {
    for (auto& t : m_trains)
        if (t.getId() == id) return &t;
    return nullptr;
}

std::vector<Train>& TrainControlSystem::getTrains() { return m_trains; }

// ============================================================================
// SCHEDULES
// ============================================================================

Schedule& TrainControlSystem::addSchedule(int trainId, const std::string& date) {
    m_schedules.emplace_back(m_nextScheduleId++, trainId, date);
    return m_schedules.back();
}

Schedule* TrainControlSystem::findSchedule(int id) {
    for (auto& s : m_schedules)
        if (s.getId() == id) return &s;
    return nullptr;
}

std::vector<Schedule>& TrainControlSystem::getSchedules() { return m_schedules; }

void TrainControlSystem::removeSchedule(int id) {
    m_schedules.erase(
        std::remove_if(m_schedules.begin(), m_schedules.end(),
            [id](const Schedule& s) { return s.getId() == id; }),
        m_schedules.end());
    cancelBookingsForSchedule(id);
}

std::vector<Schedule*> TrainControlSystem::findSchedulesByStation(int stationId) {
    std::vector<Schedule*> result;
    for (auto& s : m_schedules)
        if (s.hasStation(stationId)) result.push_back(&s);
    return result;
}

// ============================================================================
// TRACKS
// ============================================================================

Track& TrainControlSystem::addTrack(const std::string& name,
                                    int fromStationId, int toStationId,
                                    TrackStatus status, const std::string& note,
                                    const std::string& date) {
    m_tracks.emplace_back(m_nextTrackId++, name, fromStationId, toStationId, status, note, date);
    return m_tracks.back();
}

Track* TrainControlSystem::findTrack(int id) {
    for (auto& t : m_tracks)
        if (t.getId() == id) return &t;
    return nullptr;
}

std::vector<Track>& TrainControlSystem::getTracks() { return m_tracks; }

// ============================================================================
// PASSENGERS
// ============================================================================

Passenger& TrainControlSystem::addPassenger(const std::string& name,
                                            const std::string& email,
                                            const std::string& phone) {
    m_passengers.emplace_back(m_nextPassengerId++, name, email, phone);
    return m_passengers.back();
}

Passenger* TrainControlSystem::findPassenger(int id) {
    for (auto& p : m_passengers)
        if (p.getId() == id) return &p;
    return nullptr;
}

std::vector<Passenger>& TrainControlSystem::getPassengers() { return m_passengers; }

// ============================================================================
// BOOKINGS
// ============================================================================

Booking& TrainControlSystem::addBooking(int passengerId, int scheduleId,
                                        int fromStationId, int toStationId,
                                        const std::string& seat) {
    m_bookings.emplace_back(m_nextBookingId++, passengerId, scheduleId,
                            fromStationId, toStationId, seat);
    return m_bookings.back();
}

Booking* TrainControlSystem::findBooking(int id) {
    for (auto& b : m_bookings)
        if (b.getId() == id) return &b;
    return nullptr;
}

std::vector<Booking>& TrainControlSystem::getBookings() { return m_bookings; }

std::vector<Booking*> TrainControlSystem::findBookingsByPassenger(int passengerId) {
    std::vector<Booking*> result;
    for (auto& b : m_bookings)
        if (b.getPassengerId() == passengerId) result.push_back(&b);
    return result;
}

int TrainControlSystem::countConfirmedBookings(int scheduleId) const {
    int count = 0;
    for (const auto& b : m_bookings)
        if (b.getScheduleId() == scheduleId && b.isConfirmed()) ++count;
    return count;
}

void TrainControlSystem::cancelBookingsForSchedule(int scheduleId) {
    for (auto& b : m_bookings)
        if (b.getScheduleId() == scheduleId) b.cancel();
}

// ============================================================================
// OVERVIEW
// ============================================================================

void TrainControlSystem::displayOverview() const {
    int onTime = 0, delayed = 0, cancelled = 0, maintenance = 0;
    for (const auto& t : m_trains) {
        switch (t.getStatus()) {
            case TrainStatus::OnTime:      ++onTime;      break;
            case TrainStatus::Delayed:     ++delayed;     break;
            case TrainStatus::Cancelled:   ++cancelled;   break;
            case TrainStatus::Maintenance: ++maintenance; break;
        }
    }

    int opTracks = 0, maintTracks = 0, closedTracks = 0;
    for (const auto& t : m_tracks) {
        switch (t.getStatus()) {
            case TrackStatus::Operational:      ++opTracks;     break;
            case TrackStatus::UnderMaintenance: ++maintTracks;  break;
            case TrackStatus::Closed:           ++closedTracks; break;
        }
    }

    int confirmedBookings = 0;
    for (const auto& b : m_bookings)
        if (b.isConfirmed()) ++confirmedBookings;

    std::cout << "  TRAINS (" << m_trains.size() << " total)\n"
              << "    On Time:     " << onTime      << "\n"
              << "    Delayed:     " << delayed     << "\n"
              << "    Cancelled:   " << cancelled   << "\n"
              << "    Maintenance: " << maintenance << "\n\n"
              << "  TRACKS (" << m_tracks.size() << " total)\n"
              << "    Operational:       " << opTracks     << "\n"
              << "    Under Maintenance: " << maintTracks  << "\n"
              << "    Closed:            " << closedTracks << "\n\n"
              << "  SCHEDULES:  " << m_schedules.size()  << "\n"
              << "  PASSENGERS: " << m_passengers.size() << "\n"
              << "  BOOKINGS:   " << m_bookings.size()
              << " total, " << confirmedBookings << " confirmed\n";
}
