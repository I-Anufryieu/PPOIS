#include "catch.hpp"

#include "Employee.hpp"
#include "Person.hpp"
#include "TheatreException.hpp"

namespace {

Person make_valid_person() {
    return Person("Ivan Petrov", 1990, "+375291112233", "ivan@example.com");
}

Employee make_valid_employee() {
    return Employee(1, "Ivan Petrov", 1990, "+375291112233", "ivan@example.com",
                    "actor", 1000.0, 2010);
}

}

TEST_CASE("Person stores personal data", "[people]") {
    Person person = make_valid_person();
    REQUIRE(person.get_full_name() == "Ivan Petrov");
    REQUIRE(person.get_birth_year() == 1990);
    REQUIRE(person.get_phone() == "+375291112233");
    REQUIRE(person.get_email() == "ivan@example.com");
}

TEST_CASE("Person calculates age", "[people]") {
    Person person = make_valid_person();
    REQUIRE(person.calculate_age(2026) == 36);
}

TEST_CASE("Person rejects current year before birth year", "[people]") {
    Person person = make_valid_person();
    REQUIRE_THROWS_AS(person.calculate_age(1989), TheatreException);
}

TEST_CASE("Person reports adulthood", "[people]") {
    Person adult("Adult Person", 1990, "+375291112233", "adult@example.com");
    Person child("Child Person", 2015, "+375291112233", "child@example.com");
    REQUIRE(adult.is_adult(2026));
    REQUIRE_FALSE(child.is_adult(2026));
}

TEST_CASE("Person changes phone", "[people]") {
    Person person = make_valid_person();
    person.change_phone("+375331112233");
    REQUIRE(person.get_phone() == "+375331112233");
}

TEST_CASE("Person rejects empty phone", "[people]") {
    Person person = make_valid_person();
    REQUIRE_THROWS_AS(person.change_phone(""), TheatreException);
}

TEST_CASE("Person changes email", "[people]") {
    Person person = make_valid_person();
    person.change_email("new@example.com");
    REQUIRE(person.get_email() == "new@example.com");
}

TEST_CASE("Person rejects invalid email", "[people]") {
    Person person = make_valid_person();
    REQUIRE_THROWS_AS(person.change_email("invalid-email"), TheatreException);
}

TEST_CASE("Person rejects empty name", "[people]") {
    REQUIRE_THROWS_AS(Person("", 1990, "+375291112233", "ivan@example.com"), TheatreException);
}

TEST_CASE("Person rejects early birth year", "[people]") {
    REQUIRE_THROWS_AS(Person("Ivan Petrov", 1899, "+375291112233", "ivan@example.com"),
                      TheatreException);
}

TEST_CASE("Person rejects empty phone at construction", "[people]") {
    REQUIRE_THROWS_AS(Person("Ivan Petrov", 1990, "", "ivan@example.com"), TheatreException);
}

TEST_CASE("Person rejects invalid email at construction", "[people]") {
    REQUIRE_THROWS_AS(Person("Ivan Petrov", 1990, "+375291112233", "invalid"), TheatreException);
}

TEST_CASE("Employee stores employment data", "[people]") {
    Employee employee = make_valid_employee();
    REQUIRE(employee.get_employee_id() == 1);
    REQUIRE(employee.get_position() == "actor");
    REQUIRE(employee.get_salary() == 1000.0);
    REQUIRE(employee.get_hire_year() == 2010);
    REQUIRE_FALSE(employee.is_on_shift());
}

TEST_CASE("Employee rejects non-positive id", "[people]") {
    REQUIRE_THROWS_AS(Employee(0, "Ivan Petrov", 1990, "+375291112233", "ivan@example.com",
                               "actor", 1000.0, 2010),
                      TheatreException);
}

TEST_CASE("Employee rejects empty position", "[people]") {
    REQUIRE_THROWS_AS(Employee(1, "Ivan Petrov", 1990, "+375291112233", "ivan@example.com",
                               "", 1000.0, 2010),
                      TheatreException);
}

TEST_CASE("Employee rejects negative salary", "[people]") {
    REQUIRE_THROWS_AS(Employee(1, "Ivan Petrov", 1990, "+375291112233", "ivan@example.com",
                               "actor", -1.0, 2010),
                      TheatreException);
}

TEST_CASE("Employee rejects early hire year", "[people]") {
    REQUIRE_THROWS_AS(Employee(1, "Ivan Petrov", 1990, "+375291112233", "ivan@example.com",
                               "actor", 1000.0, 1899),
                      TheatreException);
}

TEST_CASE("Employee shift lifecycle", "[people]") {
    Employee employee = make_valid_employee();
    employee.start_shift();
    REQUIRE(employee.is_on_shift());
    employee.end_shift();
    REQUIRE_FALSE(employee.is_on_shift());
}

TEST_CASE("Employee cannot start shift twice", "[people]") {
    Employee employee = make_valid_employee();
    employee.start_shift();
    REQUIRE_THROWS_AS(employee.start_shift(), TheatreException);
}

TEST_CASE("Employee cannot end shift when not started", "[people]") {
    Employee employee = make_valid_employee();
    REQUIRE_THROWS_AS(employee.end_shift(), TheatreException);
}

TEST_CASE("Employee calculates annual salary", "[people]") {
    Employee employee = make_valid_employee();
    REQUIRE(employee.calculate_annual_salary() == 12000.0);
}

TEST_CASE("Employee raises salary", "[people]") {
    Employee employee = make_valid_employee();
    employee.raise_salary(10.0);
    REQUIRE(employee.get_salary() == 1100.0);
}

TEST_CASE("Employee rejects invalid raise percent", "[people]") {
    Employee employee = make_valid_employee();
    REQUIRE_THROWS_AS(employee.raise_salary(0.0), TheatreException);
    REQUIRE_THROWS_AS(employee.raise_salary(-5.0), TheatreException);
    REQUIRE_THROWS_AS(employee.raise_salary(101.0), TheatreException);
}

TEST_CASE("Employee calculates years of service", "[people]") {
    Employee employee = make_valid_employee();
    REQUIRE(employee.calculate_years_of_service(2026) == 16);
}

TEST_CASE("Employee rejects current year before hire year", "[people]") {
    Employee employee = make_valid_employee();
    REQUIRE_THROWS_AS(employee.calculate_years_of_service(2009), TheatreException);
}
