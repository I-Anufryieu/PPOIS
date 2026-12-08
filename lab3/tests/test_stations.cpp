#include "catch.hpp"

#include "Coordinates.hpp"
#include "Enums.hpp"
#include "GeoLocation.hpp"
#include "Sensor.hpp"
#include "SensorReading.hpp"
#include "StationNetwork.hpp"
#include "WeatherExceptions.hpp"
#include "WeatherStation.hpp"
#include "test_factories.hpp"

#include <limits>

TEST_CASE("Sensor stores its configuration", "[stations]") {
    const Sensor sensor("temp-1", SensorType::Temperature, "C", -50.0, 60.0);

    REQUIRE(sensor.id() == "temp-1");
    REQUIRE(sensor.type() == SensorType::Temperature);
    REQUIRE(sensor.unit() == "C");
    REQUIRE(sensor.min_value() == Approx(-50.0));
    REQUIRE(sensor.max_value() == Approx(60.0));
    REQUIRE(sensor.calibration_offset() == Approx(0.0));
    REQUIRE(sensor.status() == SensorStatus::Active);
    REQUIRE(sensor.is_active());
    REQUIRE(sensor.describe() == "temp-1 (temperature, C)");
}

TEST_CASE("Sensor stores manufacturing details", "[stations]") {
    const Sensor sensor("temp-1", SensorType::Temperature, "C", -50.0, 60.0,
                        "Acme", at_minutes(10), at_minutes(20));

    REQUIRE(sensor.manufacturer() == "Acme");
    REQUIRE(sensor.installed_at() == at_minutes(10));
    REQUIRE(sensor.last_calibrated_at() == at_minutes(20));
    REQUIRE(sensor.describe() == "temp-1 (temperature, C) by Acme");
}

TEST_CASE("Sensor records the calibration time", "[stations]") {
    Sensor sensor = make_temperature_sensor();

    REQUIRE(sensor.last_calibrated_at() == Timestamp{});
    sensor.calibrate(0.5, at_minutes(15));
    REQUIRE(sensor.calibration_offset() == Approx(0.5));
    REQUIRE(sensor.last_calibrated_at() == at_minutes(15));
}

TEST_CASE("Sensor rejects an invalid configuration", "[stations]") {
    REQUIRE_THROWS_AS(Sensor("", SensorType::Temperature, "C", -50.0, 60.0),
                      InvalidStationException);
    REQUIRE_THROWS_AS(Sensor("temp-1", SensorType::Temperature, "", -50.0, 60.0),
                      InvalidStationException);
    REQUIRE_THROWS_AS(Sensor("temp-1", SensorType::Temperature, "C", 10.0, 10.0),
                      InvalidMeasurementException);
    REQUIRE_THROWS_AS(Sensor("temp-1", SensorType::Temperature, "C", 20.0, 10.0),
                      InvalidMeasurementException);

    const double nan = std::numeric_limits<double>::quiet_NaN();
    const double infinity = std::numeric_limits<double>::infinity();
    REQUIRE_THROWS_AS(Sensor("temp-1", SensorType::Temperature, "C", nan, 10.0),
                      InvalidMeasurementException);
    REQUIRE_THROWS_AS(Sensor("temp-1", SensorType::Temperature, "C", 0.0, infinity),
                      InvalidMeasurementException);
}

TEST_CASE("Sensor checks whether a value fits its range", "[stations]") {
    const Sensor sensor = make_temperature_sensor();

    REQUIRE(sensor.can_measure(-50.0));
    REQUIRE(sensor.can_measure(0.0));
    REQUIRE(sensor.can_measure(60.0));
    REQUIRE_FALSE(sensor.can_measure(-50.1));
    REQUIRE_FALSE(sensor.can_measure(60.1));
    REQUIRE_FALSE(sensor.can_measure(std::numeric_limits<double>::quiet_NaN()));
}

TEST_CASE("Sensor applies calibration within limits", "[stations]") {
    Sensor sensor = make_temperature_sensor();

    sensor.calibrate(1.5);
    REQUIRE(sensor.calibration_offset() == Approx(1.5));
    REQUIRE(sensor.apply_calibration(10.0) == Approx(11.5));

    sensor.calibrate(-5.0);
    REQUIRE(sensor.calibration_offset() == Approx(-5.0));

    REQUIRE_THROWS_AS(sensor.calibrate(5.1), InvalidMeasurementException);
    REQUIRE_THROWS_AS(sensor.calibrate(-5.1), InvalidMeasurementException);
    REQUIRE_THROWS_AS(sensor.calibrate(std::numeric_limits<double>::quiet_NaN()),
                      InvalidMeasurementException);
}

TEST_CASE("Sensor produces calibrated readings", "[stations]") {
    Sensor sensor = make_temperature_sensor();
    sensor.calibrate(1.5);

    const SensorReading reading = sensor.measure(20.0, at_minutes(10));

    REQUIRE(reading.sensor_id() == "temp-1");
    REQUIRE(reading.type() == SensorType::Temperature);
    REQUIRE(reading.value() == Approx(21.5));
    REQUIRE(reading.unit() == "C");
    REQUIRE(reading.taken_at() == at_minutes(10));
    REQUIRE(reading.quality() == ReadingQuality::Good);
}

TEST_CASE("Sensor marks out-of-range calibrated values as suspect", "[stations]") {
    Sensor sensor = make_temperature_sensor();
    sensor.calibrate(5.0);

    const SensorReading reading = sensor.measure(59.0, at_minutes(0));

    REQUIRE(reading.value() == Approx(64.0));
    REQUIRE(reading.quality() == ReadingQuality::Suspect);
}

TEST_CASE("Sensor rejects unavailable and invalid measurements", "[stations]") {
    Sensor sensor = make_temperature_sensor();

    REQUIRE_THROWS_AS(sensor.measure(100.0, at_minutes(0)), InvalidMeasurementException);
    REQUIRE_THROWS_AS(sensor.measure(std::numeric_limits<double>::quiet_NaN(), at_minutes(0)),
                      InvalidMeasurementException);

    sensor.set_status(SensorStatus::Faulty);
    REQUIRE_FALSE(sensor.is_active());
    REQUIRE_THROWS_AS(sensor.measure(20.0, at_minutes(0)), SensorUnavailableException);
}

TEST_CASE("Sensor reading stores values and quality", "[stations]") {
    const SensorReading reading("temp-1", SensorType::Temperature, 20.0, "C",
                                at_minutes(5), ReadingQuality::Good);

    REQUIRE(reading.sensor_id() == "temp-1");
    REQUIRE(reading.type() == SensorType::Temperature);
    REQUIRE(reading.value() == Approx(20.0));
    REQUIRE(reading.unit() == "C");
    REQUIRE(reading.taken_at() == at_minutes(5));
    REQUIRE(reading.quality() == ReadingQuality::Good);
    REQUIRE(reading.is_usable());
    REQUIRE(reading.describe() == "temperature 20.0 C (good)");

    const SensorReading suspect("temp-1", SensorType::Temperature, 20.0, "C",
                                at_minutes(5), ReadingQuality::Suspect);
    const SensorReading bad("temp-1", SensorType::Temperature, 20.0, "C",
                            at_minutes(5), ReadingQuality::Bad);

    REQUIRE_FALSE(suspect.is_usable());
    REQUIRE_FALSE(bad.is_usable());
    REQUIRE(bad.describe() == "temperature 20.0 C (bad)");
}

TEST_CASE("Sensor reading rejects invalid data", "[stations]") {
    REQUIRE_THROWS_AS(SensorReading("", SensorType::Temperature, 20.0, "C", at_minutes(0)),
                      InvalidStationException);
    REQUIRE_THROWS_AS(SensorReading("temp-1", SensorType::Temperature, 20.0, "", at_minutes(0)),
                      InvalidMeasurementException);
    REQUIRE_THROWS_AS(SensorReading("temp-1", SensorType::Temperature,
                                    std::numeric_limits<double>::quiet_NaN(), "C",
                                    at_minutes(0)),
                      InvalidMeasurementException);
}

TEST_CASE("Sensor reading computes age in minutes", "[stations]") {
    const SensorReading reading("temp-1", SensorType::Temperature, 20.0, "C",
                                at_minutes(0));

    REQUIRE(reading.age_minutes(at_minutes(30)) == Approx(30.0));
    REQUIRE(reading.age_minutes(Timestamp{} + std::chrono::seconds(90)) == Approx(1.5));
    REQUIRE_THROWS_AS(reading.age_minutes(at_minutes(-1)), InvalidMeasurementException);
}

TEST_CASE("Sensor reading checks freshness", "[stations]") {
    const SensorReading reading("temp-1", SensorType::Temperature, 20.0, "C",
                                at_minutes(0));

    REQUIRE(reading.is_fresh(at_minutes(60)));
    REQUIRE_FALSE(reading.is_fresh(at_minutes(61)));
    REQUIRE_FALSE(reading.is_fresh(at_minutes(-1)));
    REQUIRE(reading.is_fresh(at_minutes(120), 120));
    REQUIRE_THROWS_AS(reading.is_fresh(at_minutes(10), -1), InvalidMeasurementException);
}

TEST_CASE("Station enums have readable names", "[stations]") {
    REQUIRE(to_string(StationStatus::Active) == "active");
    REQUIRE(to_string(StationStatus::Maintenance) == "maintenance");
    REQUIRE(to_string(StationStatus::Offline) == "offline");
    REQUIRE(to_string(StationStatus::Decommissioned) == "decommissioned");

    REQUIRE(to_string(SensorType::Temperature) == "temperature");
    REQUIRE(to_string(SensorType::Wind) == "wind");
    REQUIRE(to_string(SensorType::Humidity) == "humidity");
    REQUIRE(to_string(SensorType::Pressure) == "pressure");
    REQUIRE(to_string(SensorType::Precipitation) == "precipitation");
    REQUIRE(to_string(SensorType::CloudCover) == "cloud cover");
    REQUIRE(to_string(SensorType::Visibility) == "visibility");
    REQUIRE(to_string(SensorType::UvIndex) == "uv index");
    REQUIRE(to_string(SensorType::AirQuality) == "air quality");

    REQUIRE(to_string(SensorStatus::Active) == "active");
    REQUIRE(to_string(SensorStatus::Calibrating) == "calibrating");
    REQUIRE(to_string(SensorStatus::Faulty) == "faulty");
    REQUIRE(to_string(SensorStatus::Retired) == "retired");

    REQUIRE(to_string(ReadingQuality::Good) == "good");
    REQUIRE(to_string(ReadingQuality::Suspect) == "suspect");
    REQUIRE(to_string(ReadingQuality::Bad) == "bad");
}

TEST_CASE("Weather station stores identity and location", "[stations]") {
    const WeatherStation station = make_station("msk", "Minsk", 53.9, 27.5667);

    REQUIRE(station.id() == "msk");
    REQUIRE(station.name() == "Minsk");
    REQUIRE(station.location().name() == "Minsk");
    REQUIRE(station.status() == StationStatus::Active);
    REQUIRE(station.is_operational());
    REQUIRE(station.sensor_count() == 0);
    REQUIRE(station.reading_count() == 0);
    REQUIRE(station.describe() == "Minsk [msk], Minsk, active");
}

TEST_CASE("Weather station stores installation details", "[stations]") {
    const GeoLocation location = make_location("Minsk", 53.9, 27.5667);
    const WeatherStation station("msk", "Minsk", location, at_minutes(5),
                                 "Rooftop");

    REQUIRE(station.installed_at() == at_minutes(5));
    REQUIRE(station.description() == "Rooftop");
    REQUIRE(station.describe() == "Minsk [msk], Minsk, active (Rooftop)");
}

TEST_CASE("Weather station rejects an empty identity", "[stations]") {
    const GeoLocation location = make_location("Minsk", 53.9, 27.5667);

    REQUIRE_THROWS_AS(WeatherStation("", "Minsk", location), InvalidStationException);
    REQUIRE_THROWS_AS(WeatherStation("msk", "", location), InvalidStationException);
}

TEST_CASE("Weather station manages sensors", "[stations]") {
    WeatherStation station = make_station("msk", "Minsk", 53.9, 27.5667);
    const Sensor temperature = make_temperature_sensor();
    const Sensor wind("wind-1", SensorType::Wind, "m/s", 0.0, 120.0);

    REQUIRE(station.add_sensor(temperature));
    REQUIRE(station.add_sensor(wind));
    REQUIRE_FALSE(station.add_sensor(temperature));
    REQUIRE(station.sensor_count() == 2);
    REQUIRE(station.sensors().size() == 2);
    REQUIRE(station.has_sensor(SensorType::Temperature));
    REQUIRE(station.has_sensor(SensorType::Wind));
    REQUIRE_FALSE(station.has_sensor(SensorType::Pressure));
    REQUIRE(station.sensor("temp-1").unit() == "C");
    REQUIRE_THROWS_AS(station.sensor("missing"), SensorUnavailableException);
}

TEST_CASE("Weather station status controls recording", "[stations]") {
    WeatherStation station = make_station("msk", "Minsk", 53.9, 27.5667);
    station.add_sensor(make_temperature_sensor());

    station.set_status(StationStatus::Maintenance);
    REQUIRE_FALSE(station.is_operational());
    REQUIRE_THROWS_AS(station.record("temp-1", 20.0, at_minutes(0)),
                      SensorUnavailableException);
}

TEST_CASE("Weather station records and retrieves readings", "[stations]") {
    WeatherStation station = make_station("msk", "Minsk", 53.9, 27.5667);
    station.add_sensor(make_temperature_sensor());
    station.add_sensor(Sensor("wind-1", SensorType::Wind, "m/s", 0.0, 120.0));

    const SensorReading first = station.record("temp-1", 20.0, at_minutes(0));
    const SensorReading wind = station.record("wind-1", 5.0, at_minutes(5));
    const SensorReading second = station.record("temp-1", 22.0, at_minutes(10));

    REQUIRE(first.value() == Approx(20.0));
    REQUIRE(wind.type() == SensorType::Wind);
    REQUIRE(second.taken_at() == at_minutes(10));
    REQUIRE(station.reading_count() == 3);
    REQUIRE(station.readings().size() == 3);
    REQUIRE(station.latest_reading(SensorType::Temperature).value() == Approx(22.0));
    REQUIRE(station.latest_reading(SensorType::Wind).value() == Approx(5.0));
    REQUIRE_THROWS_AS(station.latest_reading(SensorType::Pressure),
                      SensorUnavailableException);
}

TEST_CASE("Weather station averages only usable readings", "[stations]") {
    Sensor sensor = make_temperature_sensor();
    sensor.calibrate(5.0);

    WeatherStation station = make_station("msk", "Minsk", 53.9, 27.5667);
    station.add_sensor(sensor);

    station.record("temp-1", 20.0, at_minutes(0));
    station.record("temp-1", 59.0, at_minutes(10));

    REQUIRE(station.average_reading(SensorType::Temperature) == Approx(25.0));
}

TEST_CASE("Weather station rejects averaging without readings", "[stations]") {
    WeatherStation station = make_station("msk", "Minsk", 53.9, 27.5667);
    station.add_sensor(make_temperature_sensor());

    REQUIRE_THROWS_AS(station.average_reading(SensorType::Temperature),
                      SensorUnavailableException);
}

TEST_CASE("Station network registers stations", "[stations]") {
    StationNetwork network("Minsk region");
    network.add_station(make_station("msk", "Minsk", 53.9, 27.5667));
    network.add_station(make_station("bor", "Borisov", 54.23, 28.5));

    REQUIRE(network.name() == "Minsk region");
    REQUIRE(network.station_count() == 2);
    REQUIRE(network.active_count() == 2);
    REQUIRE(network.contains("msk"));
    REQUIRE_FALSE(network.contains("missing"));
    REQUIRE(network.stations().size() == 2);
    REQUIRE(network.summary() == "Minsk region: 2 stations, 2 active");
}

TEST_CASE("Station network rejects duplicate stations", "[stations]") {
    StationNetwork network("Minsk region");
    const WeatherStation station = make_station("msk", "Minsk", 53.9, 27.5667);
    network.add_station(station);

    REQUIRE_THROWS_AS(network.add_station(station), DuplicateStationException);
}

TEST_CASE("Station network finds and removes stations", "[stations]") {
    StationNetwork network("Minsk region");
    network.add_station(make_station("msk", "Minsk", 53.9, 27.5667));

    const WeatherStation* found = network.find("msk");
    REQUIRE(found != nullptr);
    REQUIRE(found->name() == "Minsk");
    REQUIRE(network.find("missing") == nullptr);

    REQUIRE(network.remove_station("msk"));
    REQUIRE_FALSE(network.remove_station("msk"));
    REQUIRE(network.station_count() == 0);
}

TEST_CASE("Station network counts operational stations", "[stations]") {
    StationNetwork network("Minsk region");
    WeatherStation offline = make_station("off", "Offline", 54.0, 28.0);
    offline.set_status(StationStatus::Offline);

    network.add_station(make_station("msk", "Minsk", 53.9, 27.5667));
    network.add_station(offline);

    REQUIRE(network.active_count() == 1);
    REQUIRE(network.summary() == "Minsk region: 2 stations, 1 active");
}

TEST_CASE("Station network finds the nearest operational station", "[stations]") {
    StationNetwork network("Minsk region");
    WeatherStation offline = make_station("off", "Offline", 0.0, 0.0);
    offline.set_status(StationStatus::Offline);

    network.add_station(make_station("close", "Close", 0.1, 0.0));
    network.add_station(make_station("far", "Far", 5.0, 0.0));
    network.add_station(offline);

    const WeatherStation* nearest = network.nearest_station(Coordinates(0.0, 0.0));
    REQUIRE(nearest != nullptr);
    REQUIRE(nearest->id() == "close");
}

TEST_CASE("Station network returns no station when none is available", "[stations]") {
    StationNetwork empty("Empty");
    REQUIRE(empty.nearest_station(Coordinates(0.0, 0.0)) == nullptr);

    WeatherStation offline = make_station("off", "Offline", 0.0, 0.0);
    offline.set_status(StationStatus::Offline);
    StationNetwork network("Minsk region");
    network.add_station(offline);

    REQUIRE(network.nearest_station(Coordinates(0.0, 0.0)) == nullptr);
}

TEST_CASE("Station network lists stations within a radius", "[stations]") {
    StationNetwork network("Minsk region");
    network.add_station(make_station("a", "A", 0.1, 0.0));
    network.add_station(make_station("b", "B", 1.0, 0.0));

    WeatherStation offline = make_station("off", "Offline", 0.0, 0.05);
    offline.set_status(StationStatus::Offline);
    network.add_station(offline);

    const auto nearby = network.stations_within(Coordinates(0.0, 0.0), 50.0);
    REQUIRE(nearby.size() == 1);
    REQUIRE(nearby.front()->id() == "a");

    const auto wide = network.stations_within(Coordinates(0.0, 0.0), 200.0);
    REQUIRE(wide.size() == 2);
    REQUIRE(wide.front()->id() == "a");
    REQUIRE(wide.back()->id() == "b");

    REQUIRE_THROWS_AS(network.stations_within(Coordinates(0.0, 0.0), 0.0),
                      InvalidMeasurementException);
    REQUIRE_THROWS_AS(
        network.stations_within(Coordinates(0.0, 0.0),
                                std::numeric_limits<double>::quiet_NaN()),
        InvalidMeasurementException);
}

TEST_CASE("Station network requires a name", "[stations]") {
    REQUIRE_THROWS_AS(StationNetwork(""), InvalidStationException);
}

TEST_CASE("Station exceptions derive from WeatherException", "[stations]") {
    REQUIRE_THROWS_AS(Sensor("", SensorType::Temperature, "C", 0.0, 1.0),
                      WeatherException);
    REQUIRE_THROWS_AS(StationNetwork(""), WeatherException);

    StationNetwork network("Minsk region");
    const WeatherStation station = make_station("msk", "Minsk", 53.9, 27.5667);
    network.add_station(station);
    REQUIRE_THROWS_AS(network.add_station(station), WeatherException);
    REQUIRE_THROWS_AS(station.sensor("missing"), WeatherException);
}
