#include "StationService.hpp"

#include "WeatherExceptions.hpp"

#include <utility>

StationService::StationService() : StationService(StationNetwork("stations")) {}

StationService::StationService(StationNetwork network)
    : network_(std::move(network)) {}

void StationService::register_station(const WeatherStation& station) {
    network_.add_station(station);
}

bool StationService::remove_station(const std::string& station_id) {
    return network_.remove_station(station_id);
}

bool StationService::add_sensor(const std::string& station_id,
                                const Sensor& sensor) {
    WeatherStation* station = network_.find(station_id);
    if (station == nullptr) {
        throw InvalidStationException("Станция не найдена: " + station_id);
    }
    return station->add_sensor(sensor);
}

SensorReading StationService::record(const std::string& station_id,
                                     const std::string& sensor_id,
                                     double raw_value, Timestamp taken_at) {
    WeatherStation* station = network_.find(station_id);
    if (station == nullptr) {
        throw InvalidStationException("Станция не найдена: " + station_id);
    }
    return station->record(sensor_id, raw_value, taken_at);
}

const WeatherStation* StationService::find(const std::string& station_id) const {
    return network_.find(station_id);
}

const WeatherStation* StationService::nearest(const Coordinates& point) const {
    return network_.nearest_station(point);
}

std::vector<const WeatherStation*> StationService::within(
    const Coordinates& point, double radius_km) const {
    return network_.stations_within(point, radius_km);
}

const SensorReading& StationService::latest_reading(
    const std::string& station_id, SensorType type) const {
    return require_station(station_id).latest_reading(type);
}

double StationService::average_reading(const std::string& station_id,
                                       SensorType type) const {
    return require_station(station_id).average_reading(type);
}

std::vector<SensorReading> StationService::latest_readings(
    SensorType type) const {
    std::vector<SensorReading> result;
    for (const auto& station : network_.stations()) {
        if (!station.is_operational()) {
            continue;
        }
        for (auto it = station.readings().rbegin();
             it != station.readings().rend(); ++it) {
            if (it->type() == type) {
                result.push_back(*it);
                break;
            }
        }
    }
    return result;
}

double StationService::network_average(SensorType type) const {
    const std::vector<SensorReading> readings = latest_readings(type);
    if (readings.empty()) {
        throw SensorUnavailableException(
            "Нет наблюдений типа " + to_string(type) + " в сети станций");
    }
    double sum = 0.0;
    for (const auto& reading : readings) {
        sum += reading.value();
    }
    return sum / static_cast<double>(readings.size());
}

std::size_t StationService::station_count() const {
    return network_.station_count();
}

std::size_t StationService::active_count() const {
    return network_.active_count();
}

std::string StationService::summary() const {
    return network_.summary();
}

const StationNetwork& StationService::network() const {
    return network_;
}

const WeatherStation& StationService::require_station(
    const std::string& station_id) const {
    const WeatherStation* station = network_.find(station_id);
    if (station == nullptr) {
        throw InvalidStationException("Станция не найдена: " + station_id);
    }
    return *station;
}
