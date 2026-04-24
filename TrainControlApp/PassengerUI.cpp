#include "PassengerUI.h"
#include "Utils.h"
#include <iostream>
#include <iomanip>
#include <sstream>

PassengerUI::PassengerUI(TrainControlSystem& sys) : m_sys(sys) {}

// ---- Private helpers -------------------------------------------------------

void PassengerUI::displaySchedule(const Schedule& sch) const {
    Train* train = m_sys.findTrain(sch.getTrainId());
    std::cout << "  Schedule #" << sch.getId()
              << " | Train: "   << (train ? train->getName() : "Unknown")
              << " ["           << (train ? trainStatusToString(train->getStatus()) : "-") << "]"
              << " | Date: "    << sch.getDate() << "\n"
              << "  Stops:\n";
    for (const auto& stop : sch.getStops()) {
        std::cout << "    " << std::setw(6) << stop.time
                  << "  ->  " << m_sys.getStationName(stop.stationId) << "\n";
    }
    if (train && !train->getStatusNote().empty())
        std::cout << "  Note: " << train->getStatusNote() << "\n";
    printSeparator();
}

// ---- Menu actions ----------------------------------------------------------

void PassengerUI::viewAllSchedules() {
    printHeader("ALL TRAIN SCHEDULES");
    const auto& schedules = m_sys.getSchedules();
    if (schedules.empty()) {
        std::cout << "  No schedules available.\n";
    } else {
        for (const auto& sch : schedules)
            displaySchedule(sch);
    }
    pressEnterToContinue();
}

void PassengerUI::searchByStation() {
    printHeader("SEARCH SCHEDULES BY STATION");
    std::cout << "  Available stations:\n";
    for (const auto& st : m_sys.getStations())
        std::cout << "    [" << st.getId() << "] " << st.getName() << "\n";

    int stId = readInt("\n  Enter Station ID: ");
    Station* station = m_sys.findStation(stId);
    if (!station) {
        std::cout << "  Station not found.\n";
        pressEnterToContinue();
        return;
    }

    std::cout << "\n  Schedules stopping at " << station->getName() << ":\n";
    printSeparator();
    auto matches = m_sys.findSchedulesByStation(stId);
    if (matches.empty())
        std::cout << "  No schedules found for this station.\n";
    else
        for (const auto* sch : matches)
            displaySchedule(*sch);

    pressEnterToContinue();
}

void PassengerUI::checkTrainStatus() {
    printHeader("CHECK TRAIN STATUS");
    std::cout << "  Available trains:\n";
    for (const auto& t : m_sys.getTrains())
        std::cout << "    [" << t.getId() << "] " << t.getName() << "\n";

    int tId = readInt("\n  Enter Train ID: ");
    Train* train = m_sys.findTrain(tId);
    if (!train) {
        std::cout << "  Train not found.\n";
        pressEnterToContinue();
        return;
    }

    printSeparator();
    std::cout << "  Train:    " << train->getName()    << "\n"
              << "  Type:     " << train->getType()    << "\n"
              << "  Capacity: " << train->getCapacity() << " seats\n"
              << "  Status:   " << trainStatusToString(train->getStatus()) << "\n";
    if (!train->getStatusNote().empty())
        std::cout << "  Note:     " << train->getStatusNote() << "\n";
    printSeparator();
    pressEnterToContinue();
}

void PassengerUI::bookTicket() {
    printHeader("BOOK A TICKET");

    int pId = readInt("  Enter your Passenger ID (0 to register): ");
    Passenger* passenger = nullptr;

    if (pId == 0) {
        std::string name  = readString("  Full name: ");
        std::string email = readString("  Email: ");
        std::string phone = readString("  Phone: ");
        passenger = &m_sys.addPassenger(name, email, phone);
        std::cout << "  Registered! Your Passenger ID is " << passenger->getId() << "\n";
    } else {
        passenger = m_sys.findPassenger(pId);
        if (!passenger) {
            std::cout << "  Passenger not found.\n";
            pressEnterToContinue();
            return;
        }
        std::cout << "  Welcome back, " << passenger->getName() << "!\n";
    }

    std::cout << "\n  Available schedules:\n";
    printSeparator();
    for (const auto& sch : m_sys.getSchedules())
        displaySchedule(sch);

    int schId = readInt("  Enter Schedule ID: ");
    Schedule* schedule = m_sys.findSchedule(schId);
    if (!schedule) {
        std::cout << "  Schedule not found.\n";
        pressEnterToContinue();
        return;
    }

    Train* train = m_sys.findTrain(schedule->getTrainId());
    if (train && train->getStatus() == TrainStatus::Cancelled) {
        std::cout << "  Sorry, this service is cancelled.\n";
        pressEnterToContinue();
        return;
    }

    std::cout << "\n  Stops on this schedule:\n";
    for (const auto& stop : schedule->getStops())
        std::cout << "    [" << stop.stationId << "] "
                  << stop.time << "  " << m_sys.getStationName(stop.stationId) << "\n";

    int fromId = readInt("  Board at Station ID: ");
    int toId   = readInt("  Alight at Station ID: ");

    int fromIdx = schedule->getStopIndex(fromId);
    int toIdx   = schedule->getStopIndex(toId);
    if (fromIdx < 0 || toIdx < 0 || fromIdx >= toIdx) {
        std::cout << "  Invalid station selection.\n";
        pressEnterToContinue();
        return;
    }

    if (train) {
        int taken = m_sys.countConfirmedBookings(schId);
        if (taken >= train->getCapacity()) {
            std::cout << "  Sorry, this service is fully booked.\n";
            pressEnterToContinue();
            return;
        }
    }

    std::ostringstream seat;
    seat << (m_sys.countConfirmedBookings(schId) + 1) << "A";

    Booking& booking = m_sys.addBooking(passenger->getId(), schId, fromId, toId, seat.str());

    printSeparator();
    std::cout << "  Booking Confirmed!\n"
              << "  Booking ID:  " << booking.getId() << "\n"
              << "  Passenger:   " << passenger->getName() << "\n"
              << "  Train:       " << (train ? train->getName() : "?") << "\n"
              << "  Date:        " << schedule->getDate() << "\n"
              << "  From:        " << m_sys.getStationName(fromId) << "\n"
              << "  To:          " << m_sys.getStationName(toId)   << "\n"
              << "  Seat:        " << booking.getSeat() << "\n";
    printSeparator();
    pressEnterToContinue();
}

void PassengerUI::viewMyBookings() {
    printHeader("VIEW MY BOOKINGS");
    int pId = readInt("  Enter your Passenger ID: ");
    Passenger* passenger = m_sys.findPassenger(pId);
    if (!passenger) {
        std::cout << "  Passenger not found.\n";
        pressEnterToContinue();
        return;
    }

    std::cout << "  Bookings for " << passenger->getName() << ":\n";
    printSeparator();

    auto bookings = m_sys.findBookingsByPassenger(pId);
    if (bookings.empty()) {
        std::cout << "  No bookings found.\n";
    } else {
        for (const auto* b : bookings) {
            Schedule* sch = m_sys.findSchedule(b->getScheduleId());
            Train*    tr  = sch ? m_sys.findTrain(sch->getTrainId()) : nullptr;
            std::cout << "  Booking #" << b->getId()
                      << " | " << (b->isConfirmed() ? "Confirmed" : "Cancelled") << "\n";
            if (sch) std::cout << "  Date:  " << sch->getDate() << "\n";
            if (tr)  std::cout << "  Train: " << tr->getName() << "\n";
            std::cout << "  From:  " << m_sys.getStationName(b->getFromStationId())
                      << "  ->  "
                      << "To: " << m_sys.getStationName(b->getToStationId()) << "\n"
                      << "  Seat:  " << b->getSeat() << "\n";
            printSeparator();
        }
    }
    pressEnterToContinue();
}

void PassengerUI::cancelBooking() {
    printHeader("CANCEL BOOKING");
    int bId = readInt("  Enter Booking ID to cancel: ");
    Booking* booking = m_sys.findBooking(bId);
    if (!booking) {
        std::cout << "  Booking not found.\n";
    } else if (!booking->isConfirmed()) {
        std::cout << "  Booking is already cancelled.\n";
    } else {
        booking->cancel();
        std::cout << "  Booking #" << bId << " has been cancelled.\n";
    }
    pressEnterToContinue();
}

// ---- Public entry point ----------------------------------------------------

void PassengerUI::show() {
    while (true) {
        std::cout << "\n";
        printHeader("PASSENGER INTERFACE");
        std::cout << "  1. View All Train Schedules\n"
                  << "  2. Search Schedules by Station\n"
                  << "  3. Check Train Status\n"
                  << "  4. Book a Ticket\n"
                  << "  5. View My Bookings\n"
                  << "  6. Cancel a Booking\n"
                  << "  0. Back to Main Menu\n";
        printSeparator();

        switch (readInt("  Select: ")) {
            case 1: viewAllSchedules(); break;
            case 2: searchByStation();  break;
            case 3: checkTrainStatus(); break;
            case 4: bookTicket();       break;
            case 5: viewMyBookings();   break;
            case 6: cancelBooking();    break;
            case 0: return;
            default: std::cout << "  Invalid option.\n"; pressEnterToContinue(); break;
        }
    }
}
