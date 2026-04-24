#include "StaffUI.h"
#include "Utils.h"
#include <iostream>
#include <iomanip>

StaffUI::StaffUI(TrainControlSystem& sys) : m_sys(sys) {}

// ---- Private helpers -------------------------------------------------------

void StaffUI::displaySchedule(const Schedule& sch) const {
    Train* train = m_sys.findTrain(sch.getTrainId());
    std::cout << "  Schedule #" << sch.getId()
              << " | Train: "   << (train ? train->getName() : "Unknown")
              << " ["           << (train ? trainStatusToString(train->getStatus()) : "-") << "]"
              << " | Date: "    << sch.getDate() << "\n"
              << "  Stops:\n";
    for (const auto& stop : sch.getStops())
        std::cout << "    " << std::setw(6) << stop.time
                  << "  ->  " << m_sys.getStationName(stop.stationId) << "\n";
    printSeparator();
}

// ---- Train management ------------------------------------------------------

void StaffUI::viewTrains() {
    printHeader("ALL TRAINS");
    std::cout << std::left
              << std::setw(5)  << "ID"
              << std::setw(25) << "Name"
              << std::setw(10) << "Type"
              << std::setw(10) << "Capacity"
              << "Status\n";
    printSeparator();
    for (const auto& t : m_sys.getTrains())
        t.display();
    pressEnterToContinue();
}

void StaffUI::addTrain() {
    printHeader("ADD TRAIN");
    std::string name     = readString("  Train name: ");
    std::string type     = readString("  Type (Express/Local/Freight): ");
    int         capacity = readInt   ("  Capacity (seats): ");
    Train& t = m_sys.addTrain(name, type, capacity);
    std::cout << "  Train '" << t.getName() << "' added with ID " << t.getId() << ".\n";
    pressEnterToContinue();
}

void StaffUI::updateTrainStatus() {
    printHeader("UPDATE TRAIN STATUS");
    viewTrains();
    int tId = readInt("  Enter Train ID: ");
    Train* train = m_sys.findTrain(tId);
    if (!train) {
        std::cout << "  Train not found.\n";
        pressEnterToContinue();
        return;
    }
    std::cout << "  1. On Time\n  2. Delayed\n  3. Cancelled\n  4. Maintenance\n";
    int s = readInt("  Select status: ");
    TrainStatus newStatus;
    switch (s) {
        case 1: newStatus = TrainStatus::OnTime;      break;
        case 2: newStatus = TrainStatus::Delayed;     break;
        case 3: newStatus = TrainStatus::Cancelled;   break;
        case 4: newStatus = TrainStatus::Maintenance; break;
        default: std::cout << "  Invalid.\n"; pressEnterToContinue(); return;
    }
    std::string note = (s != 1) ? readString("  Note (reason/details): ") : "";
    train->setStatus(newStatus, note);
    std::cout << "  Train status updated.\n";
    pressEnterToContinue();
}

void StaffUI::manageTrains() {
    while (true) {
        std::cout << "\n";
        printHeader("MANAGE TRAINS");
        std::cout << "  1. View All Trains\n  2. Add Train\n  3. Update Train Status\n  0. Back\n";
        printSeparator();
        switch (readInt("  Select: ")) {
            case 1: viewTrains();        break;
            case 2: addTrain();          break;
            case 3: updateTrainStatus(); break;
            case 0: return;
            default: std::cout << "  Invalid option.\n"; pressEnterToContinue(); break;
        }
    }
}

// ---- Schedule management ---------------------------------------------------

void StaffUI::viewSchedules() {
    printHeader("ALL SCHEDULES");
    const auto& schedules = m_sys.getSchedules();
    if (schedules.empty())
        std::cout << "  No schedules.\n";
    for (const auto& sch : schedules)
        displaySchedule(sch);
    pressEnterToContinue();
}

void StaffUI::addSchedule() {
    printHeader("ADD SCHEDULE");
    std::cout << "  Trains:\n";
    for (const auto& t : m_sys.getTrains())
        std::cout << "    [" << t.getId() << "] " << t.getName() << "\n";
    int trainId = readInt("  Train ID: ");
    if (!m_sys.findTrain(trainId)) {
        std::cout << "  Train not found.\n";
        pressEnterToContinue();
        return;
    }
    std::string date = readString("  Date (YYYY-MM-DD): ");

    std::cout << "  Stations:\n";
    for (const auto& st : m_sys.getStations())
        std::cout << "    [" << st.getId() << "] " << st.getName() << "\n";

    int numStops = readInt("  Number of stops: ");
    Schedule& sch = m_sys.addSchedule(trainId, date);
    for (int i = 0; i < numStops; ++i) {
        int         stId = readInt  ("    Stop " + std::to_string(i + 1) + " Station ID: ");
        std::string time = readString("    Stop " + std::to_string(i + 1) + " Time (HH:MM): ");
        sch.addStop(stId, time);
    }
    std::cout << "  Schedule #" << sch.getId() << " created.\n";
    pressEnterToContinue();
}

void StaffUI::cancelSchedule() {
    printHeader("CANCEL SCHEDULE");
    viewSchedules();
    int schId = readInt("  Enter Schedule ID to cancel: ");
    if (!m_sys.findSchedule(schId)) {
        std::cout << "  Schedule not found.\n";
    } else {
        m_sys.removeSchedule(schId);
        std::cout << "  Schedule #" << schId << " cancelled. Associated bookings also cancelled.\n";
    }
    pressEnterToContinue();
}

void StaffUI::manageSchedules() {
    while (true) {
        std::cout << "\n";
        printHeader("MANAGE SCHEDULES");
        std::cout << "  1. View All Schedules\n  2. Add Schedule\n  3. Cancel Schedule\n  0. Back\n";
        printSeparator();
        switch (readInt("  Select: ")) {
            case 1: viewSchedules();  break;
            case 2: addSchedule();   break;
            case 3: cancelSchedule(); break;
            case 0: return;
            default: std::cout << "  Invalid option.\n"; pressEnterToContinue(); break;
        }
    }
}

// ---- Track management ------------------------------------------------------

void StaffUI::viewTracks() {
    printHeader("TRACK STATUS");
    std::cout << std::left
              << std::setw(5)  << "ID"
              << std::setw(30) << "Track"
              << std::setw(22) << "Status"
              << "Notes\n";
    printSeparator();
    for (const auto& t : m_sys.getTracks())
        t.display();
    pressEnterToContinue();
}

void StaffUI::addTrack() {
    printHeader("ADD TRACK");
    std::string name = readString("  Track name (e.g. London - Birmingham): ");
    std::cout << "  Stations:\n";
    for (const auto& st : m_sys.getStations())
        std::cout << "    [" << st.getId() << "] " << st.getName() << "\n";
    int fromId = readInt("  From Station ID: ");
    int toId   = readInt("  To Station ID: ");
    Track& t = m_sys.addTrack(name, fromId, toId);
    std::cout << "  Track '" << t.getName() << "' added with ID " << t.getId() << ".\n";
    pressEnterToContinue();
}

void StaffUI::updateTrackStatus() {
    printHeader("UPDATE TRACK STATUS");
    viewTracks();
    int tId = readInt("  Enter Track ID: ");
    Track* track = m_sys.findTrack(tId);
    if (!track) {
        std::cout << "  Track not found.\n";
        pressEnterToContinue();
        return;
    }
    std::cout << "  1. Operational\n  2. Under Maintenance\n  3. Closed\n";
    int s = readInt("  Select status: ");
    switch (s) {
        case 1:
            track->setStatus(TrackStatus::Operational);
            break;
        case 2:
            track->setStatus(TrackStatus::UnderMaintenance,
                             readString("  Maintenance note: "),
                             readString("  Expected completion date (YYYY-MM-DD): "));
            break;
        case 3:
            track->setStatus(TrackStatus::Closed,
                             readString("  Closure reason: "));
            break;
        default:
            std::cout << "  Invalid.\n";
            pressEnterToContinue();
            return;
    }
    std::cout << "  Track status updated.\n";
    pressEnterToContinue();
}

void StaffUI::manageTracks() {
    while (true) {
        std::cout << "\n";
        printHeader("TRACK MAINTENANCE");
        std::cout << "  1. View All Tracks\n  2. Add Track\n  3. Update Track Status\n  0. Back\n";
        printSeparator();
        switch (readInt("  Select: ")) {
            case 1: viewTracks();        break;
            case 2: addTrack();          break;
            case 3: updateTrackStatus(); break;
            case 0: return;
            default: std::cout << "  Invalid option.\n"; pressEnterToContinue(); break;
        }
    }
}

// ---- Passenger management --------------------------------------------------

void StaffUI::viewPassengers() {
    printHeader("PASSENGER REGISTER");
    std::cout << std::left
              << std::setw(5)  << "ID"
              << std::setw(20) << "Name"
              << std::setw(28) << "Email"
              << "Phone\n";
    printSeparator();
    for (const auto& p : m_sys.getPassengers())
        p.display();
    pressEnterToContinue();
}

void StaffUI::viewAllBookings() {
    printHeader("ALL BOOKINGS");
    std::cout << std::left
              << std::setw(8)  << "Booking"
              << std::setw(8)  << "Pax ID"
              << std::setw(8)  << "Sched"
              << std::setw(6)  << "Seat"
              << "Status\n";
    printSeparator();
    for (const auto& b : m_sys.getBookings())
        b.display();
    pressEnterToContinue();
}

void StaffUI::managePassengers() {
    while (true) {
        std::cout << "\n";
        printHeader("PASSENGER INFORMATION");
        std::cout << "  1. View All Passengers\n  2. View All Bookings\n  0. Back\n";
        printSeparator();
        switch (readInt("  Select: ")) {
            case 1: viewPassengers();  break;
            case 2: viewAllBookings(); break;
            case 0: return;
            default: std::cout << "  Invalid option.\n"; pressEnterToContinue(); break;
        }
    }
}

// ---- System overview -------------------------------------------------------

void StaffUI::systemOverview() {
    printHeader("SYSTEM OVERVIEW");
    m_sys.displayOverview();
    pressEnterToContinue();
}

// ---- Public entry point ----------------------------------------------------

void StaffUI::show() {
    std::string pin = readString("  Enter staff PIN: ");
    if (pin != "1234") {
        std::cout << "  Access denied.\n";
        pressEnterToContinue();
        return;
    }

    while (true) {
        std::cout << "\n";
        printHeader("STAFF INTERFACE");
        std::cout << "  1. Manage Trains\n"
                  << "  2. Manage Schedules\n"
                  << "  3. Track Maintenance\n"
                  << "  4. Passenger Information\n"
                  << "  5. System Overview\n"
                  << "  0. Back to Main Menu\n";
        printSeparator();

        switch (readInt("  Select: ")) {
            case 1: manageTrains();     break;
            case 2: manageSchedules();  break;
            case 3: manageTracks();     break;
            case 4: managePassengers(); break;
            case 5: systemOverview();   break;
            case 0: return;
            default: std::cout << "  Invalid option.\n"; pressEnterToContinue(); break;
        }
    }
}
