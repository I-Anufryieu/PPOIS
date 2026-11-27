cmake_minimum_required(VERSION 3.16)
project(TheatreProject VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(INCLUDE_ROOT "${CMAKE_CURRENT_SOURCE_DIR}/include")
set(INCLUDE_DIRS
    "${INCLUDE_ROOT}"
    "${INCLUDE_ROOT}/Auditorium"
    "${INCLUDE_ROOT}/Ticketing"
    "${INCLUDE_ROOT}/Finance"
    "${INCLUDE_ROOT}/Subscriptions"
    "${INCLUDE_ROOT}/Repertoire"
    "${INCLUDE_ROOT}/Casting"
    "${INCLUDE_ROOT}/Schedule"
    "${INCLUDE_ROOT}/Employees"
    "${INCLUDE_ROOT}/Wardrobe"
    "${INCLUDE_ROOT}/Core"
    "${INCLUDE_ROOT}/exceptions"
)

set(CORE_SOURCES
    src/Employees/Person.cpp
    src/Employees/Employee.cpp
    src/Employees/Actor.cpp
    src/Employees/Director.cpp
    src/Employees/Scenographer.cpp
    src/Employees/SoundEngineer.cpp
    src/Employees/LightingEngineer.cpp
    src/Employees/MakeupArtist.cpp
    src/Employees/CostumeDesigner.cpp
    src/Employees/Administrator.cpp
    src/Employees/Usher.cpp
    src/Employees/Troupe.cpp
    src/Employees/Cashier.cpp
    src/Finance/Payment.cpp
    src/Finance/FinancialReport.cpp
    src/Subscriptions/SubscriptionPlan.cpp
    src/Subscriptions/Subscription.cpp
    src/Repertoire/Genre.cpp
    src/Repertoire/Scene.cpp
    src/Repertoire/Act.cpp
    src/Repertoire/Play.cpp
    src/Casting/Role.cpp
    src/Casting/Cast.cpp
    src/Casting/Performance.cpp
    src/Schedule/Rehearsal.cpp
    src/Schedule/Schedule.cpp
    src/Schedule/ShowSession.cpp
    src/Schedule/Poster.cpp
    src/Wardrobe/ClothingItem.cpp
    src/Wardrobe/Hanger.cpp
    src/Wardrobe/Token.cpp
    src/Wardrobe/WardrobeRecord.cpp
    src/Wardrobe/LostItemClaim.cpp
    src/Wardrobe/Wardrobe.cpp
    src/Core/Spectator.cpp
    src/Core/BoxOffice.cpp
    src/Core/Theatre.cpp
    src/Auditorium/Seat.cpp
    src/Auditorium/SeatRow.cpp
    src/Auditorium/AuditoriumZone.cpp
    src/Auditorium/Balcony.cpp
    src/Auditorium/DressCircle.cpp
    src/Auditorium/Stalls.cpp
    src/Auditorium/RearStalls.cpp
    src/Auditorium/ParterreBoxes.cpp
    src/Auditorium/Box.cpp
    src/Auditorium/SoundEquipment.cpp
    src/Auditorium/LightingEquipment.cpp
    src/Auditorium/Curtain.cpp
    src/Auditorium/Stage.cpp
    src/Auditorium/Auditorium.cpp
    src/Ticketing/PriceCategory.cpp
    src/Ticketing/Discount.cpp
    src/Ticketing/Ticket.cpp
    src/Ticketing/Reservation.cpp
    src/Ticketing/TicketOffice.cpp
    src/exceptions/TheatreException.cpp
    src/exceptions/ActorUnavailableException.cpp
    src/exceptions/InvalidDiscountException.cpp
    src/exceptions/InvalidTicketException.cpp
    src/exceptions/InvalidTokenStateException.cpp
    src/exceptions/NoAvailableTokensException.cpp
    src/exceptions/NotEnoughFundsException.cpp
    src/exceptions/PaymentDeclinedException.cpp
    src/exceptions/PerformanceNotFoundException.cpp
    src/exceptions/ScheduleConflictException.cpp
    src/exceptions/SeatAlreadySoldException.cpp
    src/exceptions/SeatNotFoundException.cpp
    src/exceptions/TicketOfficeClosedException.cpp
    src/exceptions/TokenAlreadyIssuedException.cpp
    src/exceptions/TokenAlreadyLostException.cpp
    src/exceptions/WardrobeAlreadyClosedException.cpp
)

add_executable(lab2_cli
    app/main.cpp
    ${CORE_SOURCES}
)
target_include_directories(lab2_cli PRIVATE ${INCLUDE_DIRS})

file(GLOB TEST_SOURCES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/tests/test_*.cpp")

add_executable(UnitTests
    ${TEST_SOURCES}
    ${CORE_SOURCES}
    tests/catch.hpp
)
target_include_directories(UnitTests PRIVATE
    ${INCLUDE_DIRS}
    "${CMAKE_CURRENT_SOURCE_DIR}/tests"
)
target_compile_options(UnitTests PRIVATE --coverage -O0 -g)
target_link_options(UnitTests PRIVATE --coverage)

enable_testing()
add_test(NAME lab2_tests COMMAND UnitTests)
