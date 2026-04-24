#include "pch.h"
#include "CppUnitTest.h"

#include "../TrainControlApp/Station.h"
#include "../TrainControlApp/Train.h"
#include "../TrainControlApp/Schedule.h"
#include "../TrainControlApp/Track.h"
#include "../TrainControlApp/Passenger.h"
#include "../TrainControlApp/Booking.h"
#include "../TrainControlApp/TrainControlSystem.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace TrainControlTest
{
    // ========================================================================
    // Station
    // ========================================================================
    TEST_CLASS(StationTests)
    {
    public:
        TEST_METHOD(Constructor_SetsAllFields)
        {
            Station s(1, "London Euston", "London");
            Assert::AreEqual(1,                       s.getId());
            Assert::AreEqual(std::string("London Euston"), s.getName());
            Assert::AreEqual(std::string("London"),   s.getLocation());
        }

        TEST_METHOD(GetId_ReturnsCorrectId)
        {
            Station s(42, "Test", "Loc");
            Assert::AreEqual(42, s.getId());
        }

        TEST_METHOD(GetName_ReturnsCorrectName)
        {
            Station s(1, "Birmingham New Street", "Birmingham");
            Assert::AreEqual(std::string("Birmingham New Street"), s.getName());
        }

        TEST_METHOD(GetLocation_ReturnsCorrectLocation)
        {
            Station s(1, "Name", "Manchester");
            Assert::AreEqual(std::string("Manchester"), s.getLocation());
        }

        TEST_METHOD(Constructor_AllowsEmptyStrings)
        {
            Station s(0, "", "");
            Assert::AreEqual(std::string(""), s.getName());
            Assert::AreEqual(std::string(""), s.getLocation());
        }
    };

    // ========================================================================
    // Train
    // ========================================================================
    TEST_CLASS(TrainTests)
    {
    public:
        TEST_METHOD(Constructor_SetsAllFields)
        {
            Train t(1, "Avanti 101", "Express", 300);
            Assert::AreEqual(1,                        t.getId());
            Assert::AreEqual(std::string("Avanti 101"), t.getName());
            Assert::AreEqual(std::string("Express"),   t.getType());
            Assert::AreEqual(300,                      t.getCapacity());
            Assert::IsTrue(TrainStatus::OnTime ==      t.getStatus());
            Assert::AreEqual(std::string(""),          t.getStatusNote());
        }

        TEST_METHOD(Constructor_WithExplicitStatus)
        {
            Train t(2, "Local 301", "Local", 150, TrainStatus::Delayed, "Signal fault");
            Assert::IsTrue(TrainStatus::Delayed == t.getStatus());
            Assert::AreEqual(std::string("Signal fault"), t.getStatusNote());
        }

        TEST_METHOD(SetStatus_UpdatesStatusAndNote)
        {
            Train t(1, "T", "Express", 200);
            t.setStatus(TrainStatus::Delayed, "Engineering works");
            Assert::IsTrue(TrainStatus::Delayed == t.getStatus());
            Assert::AreEqual(std::string("Engineering works"), t.getStatusNote());
        }

        TEST_METHOD(SetStatus_ClearsNoteWhenOmitted)
        {
            Train t(1, "T", "Express", 200, TrainStatus::Delayed, "Old note");
            t.setStatus(TrainStatus::OnTime);
            Assert::IsTrue(TrainStatus::OnTime == t.getStatus());
            Assert::AreEqual(std::string(""), t.getStatusNote());
        }

        TEST_METHOD(SetStatus_ToMaintenance)
        {
            Train t(1, "T", "Freight", 0);
            t.setStatus(TrainStatus::Maintenance, "Engine service");
            Assert::IsTrue(TrainStatus::Maintenance == t.getStatus());
        }

        TEST_METHOD(SetStatus_ToCancelled)
        {
            Train t(1, "T", "Express", 200);
            t.setStatus(TrainStatus::Cancelled, "Strike action");
            Assert::IsTrue(TrainStatus::Cancelled == t.getStatus());
        }

        TEST_METHOD(TrainStatusToString_OnTime)
        {
            Assert::AreEqual(std::string("On Time"), trainStatusToString(TrainStatus::OnTime));
        }

        TEST_METHOD(TrainStatusToString_Delayed)
        {
            Assert::AreEqual(std::string("Delayed"), trainStatusToString(TrainStatus::Delayed));
        }

        TEST_METHOD(TrainStatusToString_Cancelled)
        {
            Assert::AreEqual(std::string("Cancelled"), trainStatusToString(TrainStatus::Cancelled));
        }

        TEST_METHOD(TrainStatusToString_Maintenance)
        {
            Assert::AreEqual(std::string("Maintenance"), trainStatusToString(TrainStatus::Maintenance));
        }
    };

    // ========================================================================
    // Schedule
    // ========================================================================
    TEST_CLASS(ScheduleTests)
    {
    public:
        TEST_METHOD(Constructor_SetsFields)
        {
            Schedule s(1, 2, "2026-04-24");
            Assert::AreEqual(1,                          s.getId());
            Assert::AreEqual(2,                          s.getTrainId());
            Assert::AreEqual(std::string("2026-04-24"), s.getDate());
            Assert::IsTrue(s.getStops().empty());
        }

        TEST_METHOD(AddStop_IncreasesStopCount)
        {
            Schedule s(1, 1, "2026-04-24");
            s.addStop(1, "08:00");
            s.addStop(2, "08:35");
            Assert::AreEqual((size_t)2, s.getStops().size());
        }

        TEST_METHOD(AddStop_StoresCorrectData)
        {
            Schedule s(1, 1, "2026-04-24");
            s.addStop(5, "14:30");
            const auto& stops = s.getStops();
            Assert::AreEqual(5,                       stops[0].stationId);
            Assert::AreEqual(std::string("14:30"),   stops[0].time);
        }

        TEST_METHOD(AddStop_PreservesOrder)
        {
            Schedule s(1, 1, "2026-04-24");
            s.addStop(1, "08:00");
            s.addStop(3, "09:10");
            s.addStop(5, "11:00");
            const auto& stops = s.getStops();
            Assert::AreEqual(1, stops[0].stationId);
            Assert::AreEqual(3, stops[1].stationId);
            Assert::AreEqual(5, stops[2].stationId);
        }

        TEST_METHOD(HasStation_ReturnsTrueForPresentStation)
        {
            Schedule s(1, 1, "2026-04-24");
            s.addStop(1, "08:00");
            s.addStop(3, "09:10");
            Assert::IsTrue(s.hasStation(3));
        }

        TEST_METHOD(HasStation_ReturnsFalseForAbsentStation)
        {
            Schedule s(1, 1, "2026-04-24");
            s.addStop(1, "08:00");
            Assert::IsFalse(s.hasStation(99));
        }

        TEST_METHOD(HasStation_ReturnsFalseForEmptySchedule)
        {
            Schedule s(1, 1, "2026-04-24");
            Assert::IsFalse(s.hasStation(1));
        }

        TEST_METHOD(GetStopIndex_ReturnsCorrectIndex)
        {
            Schedule s(1, 1, "2026-04-24");
            s.addStop(10, "08:00");
            s.addStop(20, "08:30");
            s.addStop(30, "09:00");
            Assert::AreEqual(0, s.getStopIndex(10));
            Assert::AreEqual(1, s.getStopIndex(20));
            Assert::AreEqual(2, s.getStopIndex(30));
        }

        TEST_METHOD(GetStopIndex_ReturnsMinusOneForAbsentStation)
        {
            Schedule s(1, 1, "2026-04-24");
            s.addStop(1, "08:00");
            Assert::AreEqual(-1, s.getStopIndex(99));
        }
    };

    // ========================================================================
    // Track
    // ========================================================================
    TEST_CLASS(TrackTests)
    {
    public:
        TEST_METHOD(Constructor_SetsAllFieldsWithDefaults)
        {
            Track t(1, "London - Birmingham", 1, 3);
            Assert::AreEqual(1,                                  t.getId());
            Assert::AreEqual(std::string("London - Birmingham"), t.getName());
            Assert::AreEqual(1,                                  t.getFromStationId());
            Assert::AreEqual(3,                                  t.getToStationId());
            Assert::IsTrue(TrackStatus::Operational ==           t.getStatus());
            Assert::AreEqual(std::string(""),                    t.getMaintenanceNote());
            Assert::AreEqual(std::string(""),                    t.getMaintenanceDate());
        }

        TEST_METHOD(Constructor_WithExplicitStatus)
        {
            Track t(2, "Bham - Manchester", 3, 4,
                    TrackStatus::UnderMaintenance, "Resurfacing", "2026-04-24");
            Assert::IsTrue(TrackStatus::UnderMaintenance == t.getStatus());
            Assert::AreEqual(std::string("Resurfacing"),  t.getMaintenanceNote());
            Assert::AreEqual(std::string("2026-04-24"),   t.getMaintenanceDate());
        }

        TEST_METHOD(SetStatus_ToUnderMaintenance)
        {
            Track t(1, "Track A", 1, 2);
            t.setStatus(TrackStatus::UnderMaintenance, "Bridge repair", "2026-05-01");
            Assert::IsTrue(TrackStatus::UnderMaintenance == t.getStatus());
            Assert::AreEqual(std::string("Bridge repair"), t.getMaintenanceNote());
            Assert::AreEqual(std::string("2026-05-01"),    t.getMaintenanceDate());
        }

        TEST_METHOD(SetStatus_ToClosed)
        {
            Track t(1, "Track A", 1, 2);
            t.setStatus(TrackStatus::Closed, "Flood damage");
            Assert::IsTrue(TrackStatus::Closed == t.getStatus());
            Assert::AreEqual(std::string("Flood damage"), t.getMaintenanceNote());
        }

        TEST_METHOD(SetStatus_BackToOperational_ClearsFields)
        {
            Track t(1, "Track A", 1, 2,
                    TrackStatus::UnderMaintenance, "Old note", "2026-01-01");
            t.setStatus(TrackStatus::Operational);
            Assert::IsTrue(TrackStatus::Operational == t.getStatus());
            Assert::AreEqual(std::string(""), t.getMaintenanceNote());
            Assert::AreEqual(std::string(""), t.getMaintenanceDate());
        }

        TEST_METHOD(TrackStatusToString_Operational)
        {
            Assert::AreEqual(std::string("Operational"),
                             trackStatusToString(TrackStatus::Operational));
        }

        TEST_METHOD(TrackStatusToString_UnderMaintenance)
        {
            Assert::AreEqual(std::string("Under Maintenance"),
                             trackStatusToString(TrackStatus::UnderMaintenance));
        }

        TEST_METHOD(TrackStatusToString_Closed)
        {
            Assert::AreEqual(std::string("Closed"),
                             trackStatusToString(TrackStatus::Closed));
        }

        TEST_METHOD(GetFromAndToStationIds)
        {
            Track t(1, "T", 7, 9);
            Assert::AreEqual(7, t.getFromStationId());
            Assert::AreEqual(9, t.getToStationId());
        }
    };

    // ========================================================================
    // Passenger
    // ========================================================================
    TEST_CLASS(PassengerTests)
    {
    public:
        TEST_METHOD(Constructor_SetsAllFields)
        {
            Passenger p(1, "Alice Johnson", "alice@email.com", "07700 900001");
            Assert::AreEqual(1,                               p.getId());
            Assert::AreEqual(std::string("Alice Johnson"),   p.getName());
            Assert::AreEqual(std::string("alice@email.com"), p.getEmail());
            Assert::AreEqual(std::string("07700 900001"),    p.getPhone());
        }

        TEST_METHOD(GetId_ReturnsCorrectId)
        {
            Passenger p(99, "Name", "e@e.com", "000");
            Assert::AreEqual(99, p.getId());
        }

        TEST_METHOD(GetName_ReturnsCorrectName)
        {
            Passenger p(1, "Bob Smith", "b@b.com", "111");
            Assert::AreEqual(std::string("Bob Smith"), p.getName());
        }

        TEST_METHOD(GetEmail_ReturnsCorrectEmail)
        {
            Passenger p(1, "Name", "test@domain.org", "000");
            Assert::AreEqual(std::string("test@domain.org"), p.getEmail());
        }

        TEST_METHOD(GetPhone_ReturnsCorrectPhone)
        {
            Passenger p(1, "Name", "e@e.com", "07700 123456");
            Assert::AreEqual(std::string("07700 123456"), p.getPhone());
        }
    };

    // ========================================================================
    // Booking
    // ========================================================================
    TEST_CLASS(BookingTests)
    {
    public:
        TEST_METHOD(Constructor_SetsAllFieldsAndConfirmedIsTrue)
        {
            Booking b(1, 2, 3, 10, 30, "1A");
            Assert::AreEqual(1,                   b.getId());
            Assert::AreEqual(2,                   b.getPassengerId());
            Assert::AreEqual(3,                   b.getScheduleId());
            Assert::AreEqual(10,                  b.getFromStationId());
            Assert::AreEqual(30,                  b.getToStationId());
            Assert::AreEqual(std::string("1A"),   b.getSeat());
            Assert::IsTrue(b.isConfirmed());
        }

        TEST_METHOD(IsConfirmed_TrueByDefault)
        {
            Booking b(1, 1, 1, 1, 2, "2B");
            Assert::IsTrue(b.isConfirmed());
        }

        TEST_METHOD(Cancel_SetsConfirmedToFalse)
        {
            Booking b(1, 1, 1, 1, 2, "3C");
            b.cancel();
            Assert::IsFalse(b.isConfirmed());
        }

        TEST_METHOD(Cancel_IdempotentWhenCalledTwice)
        {
            Booking b(1, 1, 1, 1, 2, "4D");
            b.cancel();
            b.cancel();
            Assert::IsFalse(b.isConfirmed());
        }

        TEST_METHOD(GetFromStationId_ReturnsCorrectValue)
        {
            Booking b(1, 1, 1, 5, 10, "1A");
            Assert::AreEqual(5, b.getFromStationId());
        }

        TEST_METHOD(GetToStationId_ReturnsCorrectValue)
        {
            Booking b(1, 1, 1, 5, 10, "1A");
            Assert::AreEqual(10, b.getToStationId());
        }

        TEST_METHOD(GetSeat_ReturnsCorrectSeat)
        {
            Booking b(1, 1, 1, 1, 2, "12F");
            Assert::AreEqual(std::string("12F"), b.getSeat());
        }

        TEST_METHOD(GetScheduleId_ReturnsCorrectValue)
        {
            Booking b(1, 1, 7, 1, 2, "1A");
            Assert::AreEqual(7, b.getScheduleId());
        }
    };

    // ========================================================================
    // TrainControlSystem
    // ========================================================================
    TEST_CLASS(TrainControlSystemTests)
    {
    public:

        // ---- Station operations --------------------------------------------

        TEST_METHOD(AddStation_IncreasesCount)
        {
            TrainControlSystem sys;
            sys.addStation("London", "London");
            sys.addStation("Birmingham", "Birmingham");
            Assert::AreEqual((size_t)2, sys.getStations().size());
        }

        TEST_METHOD(AddStation_AssignsSequentialIds)
        {
            TrainControlSystem sys;
            int id1 = sys.addStation("A", "X").getId();  // copy ID before next emplace_back
            int id2 = sys.addStation("B", "Y").getId();
            Assert::AreEqual(1, id1);
            Assert::AreEqual(2, id2);
        }

        TEST_METHOD(FindStation_ReturnsCorrectStation)
        {
            TrainControlSystem sys;
            sys.addStation("London", "London");
            sys.addStation("Manchester", "Manchester");
            Station* s = sys.findStation(2);
            Assert::IsNotNull(s);
            Assert::AreEqual(std::string("Manchester"), s->getName());
        }

        TEST_METHOD(FindStation_ReturnsNullForMissingId)
        {
            TrainControlSystem sys;
            sys.addStation("London", "London");
            Assert::IsNull(sys.findStation(99));
        }

        TEST_METHOD(GetStationName_ReturnsName)
        {
            TrainControlSystem sys;
            sys.addStation("Leeds", "Leeds");
            Assert::AreEqual(std::string("Leeds"), sys.getStationName(1));
        }

        TEST_METHOD(GetStationName_ReturnsUnknownForMissingId)
        {
            TrainControlSystem sys;
            Assert::AreEqual(std::string("Unknown"), sys.getStationName(99));
        }

        // ---- Train operations ----------------------------------------------

        TEST_METHOD(AddTrain_IncreasesCount)
        {
            TrainControlSystem sys;
            sys.addTrain("T1", "Express", 300);
            sys.addTrain("T2", "Local",   150);
            Assert::AreEqual((size_t)2, sys.getTrains().size());
        }

        TEST_METHOD(AddTrain_AssignsSequentialIds)
        {
            TrainControlSystem sys;
            int id1 = sys.addTrain("T1", "Express", 300).getId();
            int id2 = sys.addTrain("T2", "Local",   150).getId();
            Assert::AreEqual(1, id1);
            Assert::AreEqual(2, id2);
        }

        TEST_METHOD(AddTrain_DefaultStatusIsOnTime)
        {
            TrainControlSystem sys;
            auto& t = sys.addTrain("T1", "Express", 300);
            Assert::IsTrue(TrainStatus::OnTime == t.getStatus());
        }

        TEST_METHOD(AddTrain_WithExplicitStatus)
        {
            TrainControlSystem sys;
            auto& t = sys.addTrain("T1", "Freight", 0,
                                   TrainStatus::Maintenance, "Overhaul");
            Assert::IsTrue(TrainStatus::Maintenance == t.getStatus());
            Assert::AreEqual(std::string("Overhaul"), t.getStatusNote());
        }

        TEST_METHOD(FindTrain_ReturnsCorrectTrain)
        {
            TrainControlSystem sys;
            sys.addTrain("T1", "Express", 300);
            sys.addTrain("T2", "Local",   150);
            Train* t = sys.findTrain(2);
            Assert::IsNotNull(t);
            Assert::AreEqual(std::string("T2"), t->getName());
        }

        TEST_METHOD(FindTrain_ReturnsNullForMissingId)
        {
            TrainControlSystem sys;
            sys.addTrain("T1", "Express", 300);
            Assert::IsNull(sys.findTrain(99));
        }

        // ---- Schedule operations -------------------------------------------

        TEST_METHOD(AddSchedule_IncreasesCount)
        {
            TrainControlSystem sys;
            sys.addSchedule(1, "2026-04-24");
            sys.addSchedule(1, "2026-04-25");
            Assert::AreEqual((size_t)2, sys.getSchedules().size());
        }

        TEST_METHOD(AddSchedule_AssignsSequentialIds)
        {
            TrainControlSystem sys;
            int id1 = sys.addSchedule(1, "2026-04-24").getId();
            int id2 = sys.addSchedule(1, "2026-04-25").getId();
            Assert::AreEqual(1, id1);
            Assert::AreEqual(2, id2);
        }

        TEST_METHOD(AddSchedule_ReturnsReferenceForAddingStops)
        {
            TrainControlSystem sys;
            auto& sch = sys.addSchedule(1, "2026-04-24");
            sch.addStop(1, "08:00");
            sch.addStop(2, "09:00");
            Assert::AreEqual((size_t)2, sys.findSchedule(1)->getStops().size());
        }

        TEST_METHOD(FindSchedule_ReturnsCorrectSchedule)
        {
            TrainControlSystem sys;
            sys.addSchedule(1, "2026-04-24");
            sys.addSchedule(2, "2026-04-25");
            Schedule* s = sys.findSchedule(2);
            Assert::IsNotNull(s);
            Assert::AreEqual(std::string("2026-04-25"), s->getDate());
        }

        TEST_METHOD(FindSchedule_ReturnsNullForMissingId)
        {
            TrainControlSystem sys;
            Assert::IsNull(sys.findSchedule(99));
        }

        TEST_METHOD(RemoveSchedule_DecreasesCount)
        {
            TrainControlSystem sys;
            sys.addSchedule(1, "2026-04-24");
            sys.addSchedule(1, "2026-04-25");
            sys.removeSchedule(1);
            Assert::AreEqual((size_t)1, sys.getSchedules().size());
        }

        TEST_METHOD(RemoveSchedule_MakesScheduleUnfindable)
        {
            TrainControlSystem sys;
            sys.addSchedule(1, "2026-04-24");
            sys.removeSchedule(1);
            Assert::IsNull(sys.findSchedule(1));
        }

        TEST_METHOD(RemoveSchedule_CancelsAssociatedBookings)
        {
            TrainControlSystem sys;
            sys.addSchedule(1, "2026-04-24");
            sys.addPassenger("Alice", "a@a.com", "000");
            sys.addBooking(1, 1, 1, 2, "1A");
            sys.removeSchedule(1);
            Assert::IsFalse(sys.findBooking(1)->isConfirmed());
        }

        TEST_METHOD(FindSchedulesByStation_ReturnsMatchingSchedules)
        {
            TrainControlSystem sys;
            auto& s1 = sys.addSchedule(1, "2026-04-24");
            s1.addStop(1, "08:00"); s1.addStop(2, "09:00");
            auto& s2 = sys.addSchedule(1, "2026-04-24");
            s2.addStop(3, "10:00"); s2.addStop(4, "11:00");

            auto results = sys.findSchedulesByStation(1);
            Assert::AreEqual((size_t)1, results.size());
            Assert::AreEqual(1, results[0]->getId());
        }

        TEST_METHOD(FindSchedulesByStation_ReturnsEmptyWhenNoneMatch)
        {
            TrainControlSystem sys;
            auto& s = sys.addSchedule(1, "2026-04-24");
            s.addStop(1, "08:00");
            Assert::IsTrue(sys.findSchedulesByStation(99).empty());
        }

        // ---- Track operations ----------------------------------------------

        TEST_METHOD(AddTrack_IncreasesCount)
        {
            TrainControlSystem sys;
            sys.addTrack("London - Birmingham", 1, 3);
            sys.addTrack("Birmingham - Manchester", 3, 4);
            Assert::AreEqual((size_t)2, sys.getTracks().size());
        }

        TEST_METHOD(AddTrack_AssignsSequentialIds)
        {
            TrainControlSystem sys;
            int id1 = sys.addTrack("Track A", 1, 2).getId();
            int id2 = sys.addTrack("Track B", 2, 3).getId();
            Assert::AreEqual(1, id1);
            Assert::AreEqual(2, id2);
        }

        TEST_METHOD(AddTrack_DefaultStatusIsOperational)
        {
            TrainControlSystem sys;
            auto& t = sys.addTrack("Track A", 1, 2);
            Assert::IsTrue(TrackStatus::Operational == t.getStatus());
        }

        TEST_METHOD(FindTrack_ReturnsCorrectTrack)
        {
            TrainControlSystem sys;
            sys.addTrack("Track A", 1, 2);
            sys.addTrack("Track B", 2, 3);
            Track* t = sys.findTrack(2);
            Assert::IsNotNull(t);
            Assert::AreEqual(std::string("Track B"), t->getName());
        }

        TEST_METHOD(FindTrack_ReturnsNullForMissingId)
        {
            TrainControlSystem sys;
            Assert::IsNull(sys.findTrack(99));
        }

        // ---- Passenger operations ------------------------------------------

        TEST_METHOD(AddPassenger_IncreasesCount)
        {
            TrainControlSystem sys;
            sys.addPassenger("Alice", "alice@email.com", "000");
            sys.addPassenger("Bob",   "bob@email.com",   "111");
            Assert::AreEqual((size_t)2, sys.getPassengers().size());
        }

        TEST_METHOD(AddPassenger_AssignsSequentialIds)
        {
            TrainControlSystem sys;
            int id1 = sys.addPassenger("Alice", "a@a.com", "000").getId();
            int id2 = sys.addPassenger("Bob",   "b@b.com", "111").getId();
            Assert::AreEqual(1, id1);
            Assert::AreEqual(2, id2);
        }

        TEST_METHOD(FindPassenger_ReturnsCorrectPassenger)
        {
            TrainControlSystem sys;
            sys.addPassenger("Alice", "alice@email.com", "000");
            sys.addPassenger("Bob",   "bob@email.com",   "111");
            Passenger* p = sys.findPassenger(2);
            Assert::IsNotNull(p);
            Assert::AreEqual(std::string("Bob"), p->getName());
        }

        TEST_METHOD(FindPassenger_ReturnsNullForMissingId)
        {
            TrainControlSystem sys;
            Assert::IsNull(sys.findPassenger(99));
        }

        // ---- Booking operations --------------------------------------------

        TEST_METHOD(AddBooking_IncreasesCount)
        {
            TrainControlSystem sys;
            sys.addBooking(1, 1, 1, 2, "1A");
            sys.addBooking(2, 1, 1, 2, "2B");
            Assert::AreEqual((size_t)2, sys.getBookings().size());
        }

        TEST_METHOD(AddBooking_AssignsSequentialIds)
        {
            TrainControlSystem sys;
            int id1 = sys.addBooking(1, 1, 1, 2, "1A").getId();
            int id2 = sys.addBooking(2, 1, 1, 2, "2B").getId();
            Assert::AreEqual(1, id1);
            Assert::AreEqual(2, id2);
        }

        TEST_METHOD(AddBooking_IsConfirmedByDefault)
        {
            TrainControlSystem sys;
            auto& b = sys.addBooking(1, 1, 1, 2, "1A");
            Assert::IsTrue(b.isConfirmed());
        }

        TEST_METHOD(FindBooking_ReturnsCorrectBooking)
        {
            TrainControlSystem sys;
            sys.addBooking(1, 1, 1, 2, "1A");
            sys.addBooking(2, 1, 1, 2, "2B");
            Booking* b = sys.findBooking(2);
            Assert::IsNotNull(b);
            Assert::AreEqual(std::string("2B"), b->getSeat());
        }

        TEST_METHOD(FindBooking_ReturnsNullForMissingId)
        {
            TrainControlSystem sys;
            Assert::IsNull(sys.findBooking(99));
        }

        TEST_METHOD(FindBookingsByPassenger_ReturnsOnlyThatPassengersBookings)
        {
            TrainControlSystem sys;
            sys.addBooking(1, 1, 1, 2, "1A");
            sys.addBooking(1, 1, 1, 2, "2B");
            sys.addBooking(2, 1, 1, 2, "3C");

            auto results = sys.findBookingsByPassenger(1);
            Assert::AreEqual((size_t)2, results.size());
            for (const auto* b : results)
                Assert::AreEqual(1, b->getPassengerId());
        }

        TEST_METHOD(FindBookingsByPassenger_ReturnsEmptyForUnknownPassenger)
        {
            TrainControlSystem sys;
            sys.addBooking(1, 1, 1, 2, "1A");
            Assert::IsTrue(sys.findBookingsByPassenger(99).empty());
        }

        TEST_METHOD(CountConfirmedBookings_CountsOnlyConfirmed)
        {
            TrainControlSystem sys;
            sys.addBooking(1, 1, 1, 2, "1A");
            sys.addBooking(2, 1, 1, 2, "2B");
            sys.addBooking(3, 1, 1, 2, "3C");
            sys.findBooking(2)->cancel();

            Assert::AreEqual(2, sys.countConfirmedBookings(1));
        }

        TEST_METHOD(CountConfirmedBookings_ReturnsZeroForEmptySchedule)
        {
            TrainControlSystem sys;
            Assert::AreEqual(0, sys.countConfirmedBookings(99));
        }

        TEST_METHOD(CancelBookingsForSchedule_CancelsAllMatchingBookings)
        {
            TrainControlSystem sys;
            sys.addBooking(1, 1, 1, 2, "1A");
            sys.addBooking(2, 1, 1, 2, "2B");
            sys.addBooking(1, 2, 1, 2, "3C"); // different schedule

            sys.cancelBookingsForSchedule(1);

            Assert::IsFalse(sys.findBooking(1)->isConfirmed());
            Assert::IsFalse(sys.findBooking(2)->isConfirmed());
            Assert::IsTrue (sys.findBooking(3)->isConfirmed()); // other schedule untouched
        }

        // ---- SeedData ------------------------------------------------------

        TEST_METHOD(SeedData_PopulatesAllCollections)
        {
            TrainControlSystem sys;
            sys.seedData();
            Assert::IsFalse(sys.getStations().empty());
            Assert::IsFalse(sys.getTrains().empty());
            Assert::IsFalse(sys.getSchedules().empty());
            Assert::IsFalse(sys.getTracks().empty());
            Assert::IsFalse(sys.getPassengers().empty());
            Assert::IsFalse(sys.getBookings().empty());
        }

        TEST_METHOD(SeedData_LoadsExpectedNumberOfStations)
        {
            TrainControlSystem sys;
            sys.seedData();
            Assert::AreEqual((size_t)6, sys.getStations().size());
        }

        TEST_METHOD(SeedData_LoadsExpectedNumberOfTrains)
        {
            TrainControlSystem sys;
            sys.seedData();
            Assert::AreEqual((size_t)5, sys.getTrains().size());
        }

        TEST_METHOD(SeedData_LoadsExpectedNumberOfSchedules)
        {
            TrainControlSystem sys;
            sys.seedData();
            Assert::AreEqual((size_t)4, sys.getSchedules().size());
        }

        TEST_METHOD(SeedData_LoadsExpectedNumberOfTracks)
        {
            TrainControlSystem sys;
            sys.seedData();
            Assert::AreEqual((size_t)5, sys.getTracks().size());
        }

        TEST_METHOD(SeedData_HasDelayedTrainWithNote)
        {
            TrainControlSystem sys;
            sys.seedData();
            Train* t = sys.findTrain(2);
            Assert::IsNotNull(t);
            Assert::IsTrue(TrainStatus::Delayed == t->getStatus());
            Assert::IsFalse(t->getStatusNote().empty());
        }

        TEST_METHOD(SeedData_HasTrackUnderMaintenance)
        {
            TrainControlSystem sys;
            sys.seedData();
            Track* t = sys.findTrack(3);
            Assert::IsNotNull(t);
            Assert::IsTrue(TrackStatus::UnderMaintenance == t->getStatus());
        }
    };
}
