#include "Alert.hpp"
#include "AlertChannel.hpp"
#include "AlertLevel.hpp"
#include "AlertRule.hpp"
#include "Constants.hpp"
#include "Coordinates.hpp"
#include "DateRange.hpp"
#include "Enums.hpp"
#include "Forecast.hpp"
#include "ForecastDay.hpp"
#include "GeoLocation.hpp"
#include "Sensor.hpp"
#include "SensorReading.hpp"
#include "Subscriber.hpp"
#include "TimeZone.hpp"
#include "User.hpp"
#include "WeatherExceptions.hpp"
#include "WeatherFacade.hpp"
#include "WeatherStation.hpp"

#include <chrono>
#include <cstddef>
#include <ctime>
#include <exception>
#include <iomanip>
#include <iostream>
#include <optional>
#include <sstream>
#include <string>
#include <vector>

namespace {

constexpr int MENU_EXIT = 0;
constexpr int MENU_FORECAST = 1;
constexpr int MENU_REPORTS = 2;
constexpr int MENU_STATIONS = 3;
constexpr int MENU_ALERTS = 4;
constexpr int MENU_NOTIFICATIONS = 5;
constexpr int MENU_SETTINGS = 6;

constexpr double HEAT_THRESHOLD_C = 30.0;
constexpr double MIN_INPUT_VALUE = -1000000.0;
constexpr double MAX_INPUT_VALUE = 1000000.0;

struct CityPreset {
    const char* name;
    const char* country;
    const char* region;
    double latitude;
    double longitude;
};

constexpr CityPreset CITIES[] = {
    {"Минск", "Беларусь", "Минск", 53.9, 27.5667},
    {"Брест", "Беларусь", "Брест", 52.0976, 23.7341},
    {"Гомель", "Беларусь", "Гомель", 52.4345, 30.9754},
    {"Москва", "Россия", "Москва", 55.7558, 37.6173},
    {"Санкт-Петербург", "Россия", "Санкт-Петербург", 59.9343, 30.3351},
};

constexpr int CITY_COUNT = static_cast<int>(sizeof(CITIES) / sizeof(CITIES[0]));

GeoLocation location_from(const CityPreset& city) {
    return GeoLocation(city.name, Coordinates(city.latitude, city.longitude, 0.0),
                       TimeZone("МСК", 180), city.country, city.region);
}

struct AppState {
    WeatherFacade facade;
    GeoLocation location = location_from(CITIES[0]);
};

Timestamp now() { 
    return std::chrono::system_clock::now();
}

Timestamp add_days(Timestamp moment, int days) {
    return moment + std::chrono::hours(HOURS_PER_DAY * days);
}

std::string trim(const std::string& text) {
    const std::size_t first = text.find_first_not_of(" \t\r\n");
    if (first == std::string::npos) return "";
    const std::size_t last = text.find_last_not_of(" \t\r\n");
    return text.substr(first, last - first + 1);
}

std::optional<std::string> read_line(const std::string& prompt) {
    std::cout << prompt;
    std::string line;
    if (!std::getline(std::cin, line)) return std::nullopt;
    return line;
}

std::optional<std::string> read_text(const std::string& prompt) {
    while (auto line = read_line(prompt)) {
        if (auto value = trim(*line); !value.empty()) return value;
        std::cout << "Строка не может быть пустой.\n";
    }
    return std::nullopt;
}

template <typename T>
std::optional<T> read_number(const std::string& prompt, T minimum, T maximum) {
    while (true) {
        const auto line = read_line(prompt);
        if (!line) return std::nullopt;
        std::istringstream stream(trim(*line));
        T value{};
        if (stream >> value && stream.eof() && value >= minimum && value <= maximum) return value;
        std::cout << "Введите число от " << minimum << " до " << maximum << ".\n";
    }
}

std::string format_time(Timestamp moment, const TimeZone& zone) {
    const std::time_t seconds = std::chrono::system_clock::to_time_t(zone.local_time(moment));
    std::tm parts{};
    gmtime_r(&seconds, &parts);
    std::ostringstream stream;
    stream << std::put_time(&parts, "%Y-%m-%d %H:%M");
    return stream.str();
}

SensorType sensor_type_from_choice(int choice) {
    switch (choice) {
        case 1: return SensorType::Temperature;
        case 2: return SensorType::Wind;
        case 3: return SensorType::Humidity;
        case 4: return SensorType::Pressure;
        case 5: return SensorType::Precipitation;
        case 6: return SensorType::CloudCover;
        case 7: return SensorType::Visibility;
        case 8: return SensorType::UvIndex;
        default: return SensorType::AirQuality;
    }
}

const char* unit_for(SensorType type) {
    switch (type) {
        case SensorType::Temperature: return "°C";
        case SensorType::Wind: return "m/s";
        case SensorType::Humidity: return "%";
        case SensorType::Pressure: return "hPa";
        case SensorType::Precipitation: return "mm";
        case SensorType::CloudCover: return "%";
        case SensorType::Visibility: return "m";
        case SensorType::UvIndex: return "индекс";
        case SensorType::AirQuality: return "ИКВ";
    }
    return "unit";
}

std::string sensor_type_name(SensorType type) {
    switch (type) {
        case SensorType::Temperature: return "температура";
        case SensorType::Wind: return "ветер";
        case SensorType::Humidity: return "влажность";
        case SensorType::Pressure: return "давление";
        case SensorType::Precipitation: return "осадки";
        case SensorType::CloudCover: return "облачность";
        case SensorType::Visibility: return "видимость";
        case SensorType::UvIndex: return "ультрафиолетовый индекс";
        case SensorType::AirQuality: return "качество воздуха";
    }
    return "неизвестно";
}

std::string severity_name(AlertSeverity severity) {
    switch (severity) {
        case AlertSeverity::Info: return "информация";
        case AlertSeverity::Advisory: return "рекомендация";
        case AlertSeverity::Watch: return "наблюдение";
        case AlertSeverity::Warning: return "предупреждение";
        case AlertSeverity::Emergency: return "чрезвычайная";
    }
    return "неизвестно";
}

std::string channel_name(ChannelType type) {
    switch (type) {
        case ChannelType::Email: return "эл. почта";
        case ChannelType::Sms: return "СМС";
        case ChannelType::Push: return "мобильное уведомление";
        case ChannelType::Webhook: return "вебхук";
    }
    return "неизвестно";
}

std::string station_status_name(StationStatus status) {
    switch (status) {
        case StationStatus::Active: return "активна";
        case StationStatus::Maintenance: return "обслуживание";
        case StationStatus::Offline: return "не в сети";
        case StationStatus::Decommissioned: return "выведена";
    }
    return "неизвестно";
}

std::string reading_quality_name(ReadingQuality quality) {
    switch (quality) {
        case ReadingQuality::Good: return "хорошее";
        case ReadingQuality::Suspect: return "сомнительное";
        case ReadingQuality::Bad: return "плохое";
    }
    return "неизвестно";
}

std::string notification_status_name(NotificationStatus status) {
    switch (status) {
        case NotificationStatus::Pending: return "ожидает";
        case NotificationStatus::Delivered: return "доставлено";
        case NotificationStatus::Failed: return "ошибка";
    }
    return "неизвестно";
}

ComparisonOperator comparison_from_choice(int choice) {
    switch (choice) {
        case 1: return ComparisonOperator::GreaterThan;
        case 2: return ComparisonOperator::GreaterOrEqual;
        case 3: return ComparisonOperator::LessThan;
        case 4: return ComparisonOperator::LessOrEqual;
        default: return ComparisonOperator::Equal;
    }
}

std::string comparison_name(ComparisonOperator comparison) {
    switch (comparison) {
        case ComparisonOperator::GreaterThan: return "больше";
        case ComparisonOperator::GreaterOrEqual: return "больше или равно";
        case ComparisonOperator::LessThan: return "меньше";
        case ComparisonOperator::LessOrEqual: return "меньше или равно";
        case ComparisonOperator::Equal: return "равно";
    }
    return "неизвестно";
}

AlertSeverity severity_from_choice(int choice) {
    switch (choice) {
        case 1: return AlertSeverity::Info;
        case 2: return AlertSeverity::Advisory;
        case 3: return AlertSeverity::Watch;
        case 4: return AlertSeverity::Warning;
        default: return AlertSeverity::Emergency;
    }
}

ChannelType channel_from_choice(int choice) {
    switch (choice) {
        case 1: return ChannelType::Email;
        case 2: return ChannelType::Sms;
        case 3: return ChannelType::Push;
        default: return ChannelType::Webhook;
    }
}

bool choose_sensor_type(std::optional<SensorType>& selected) {
    selected.reset();
    while (true) {
        std::cout << "Тип датчика:\n  1. температура\n  2. ветер\n  3. влажность\n"
                  << "  4. давление\n  5. осадки\n  6. другие\n  0. назад\n";
        const auto choice = read_number("Тип: ", 0, 6);
        if (!choice) return false;
        if (*choice == 0) return true;
        if (*choice <= 5) { selected = sensor_type_from_choice(*choice); return true; }
        std::cout << "  1. облачность\n  2. видимость\n  3. ультрафиолетовый индекс\n";
        std::cout << "  4. качество воздуха\n  0. назад\n";
        const auto extra = read_number("Тип: ", 0, 4);
        if (!extra) return false;
        if (*extra == 0) continue;
        selected = sensor_type_from_choice(5 + *extra);
        return true;
    }
}

void print_comparisons() {
    std::cout << "  1. больше\n  2. больше или равно\n  3. меньше\n  4. меньше или равно\n  5. равно\n";
}

void print_severities() {
    std::cout << "  1. информация\n  2. рекомендация\n  3. наблюдение\n  4. предупреждение\n  5. чрезвычайная\n";
}

void print_channels() {
    std::cout << "  1. эл. почта\n  2. СМС\n  3. мобильное уведомление\n  4. вебхук\n";
}

void seed_demo(AppState& state) {
    WeatherStation station("1", "Центральная", state.location);
    station.add_sensor(Sensor("1", SensorType::Temperature, "°C", -50.0, 60.0));
    state.facade.stations().register_station(station);

    state.facade.alerts().add_rule(AlertRule(
        "1", "Высокая температура", AlertLevel(AlertSeverity::Warning, "Предупреждение"),
        SensorType::Temperature, ComparisonOperator::GreaterThan, HEAT_THRESHOLD_C,
        state.location.region()));

    Subscriber subscriber(User("1", "Тестовый пользователь", "demo@example.com"),
                          state.location.region(),
                          AlertLevel(AlertSeverity::Advisory, "Рекомендация"));
    subscriber.add_channel(AlertChannel(ChannelType::Email, "demo@example.com"));
    state.facade.subscriptions().add_subscriber(subscriber);
}

void print_alert(const AppState& state, const Alert& alert) {
    const std::string scope = alert.region().empty() ? "все регионы" : alert.region();
    std::cout << "  " << severity_name(alert.level().severity()) << " [" << scope << "] "
              << alert.title();
    for (const auto& rule : state.facade.alerts().engine().rules()) {
        if (rule.id() != alert.source_rule_id()) continue;
        std::cout << ": " << sensor_type_name(rule.metric()) << " "
                  << comparison_name(rule.comparison()) << " " << std::fixed
                  << std::setprecision(1) << rule.threshold();
        break;
    }
    std::cout << "\n";
}

void publish_alerts(AppState& state, const std::vector<Alert>& alerts, Timestamp moment) {
    if (alerts.empty()) { std::cout << "Тревог не возникло.\n"; return; }
    for (const auto& alert : alerts) print_alert(state, alert);
    const std::size_t sent = state.facade.subscriptions().broadcast(alerts, moment);
    std::cout << "Отправлено уведомлений: " << sent << "\n";
}

void print_alert_list(const AppState& state, const std::vector<const Alert*>& alerts) {
    if (alerts.empty()) { std::cout << "Тревог нет.\n"; return; }
    for (const Alert* alert : alerts) print_alert(state, *alert);
}

void print_notifications(const AppState& state) {
    const auto& sent = state.facade.subscriptions().notifications().sent();
    if (sent.empty()) { std::cout << "Уведомлений пока нет.\n"; return; }
    for (const auto& notification : sent) {
        std::cout << "  " << channel_name(notification.channel().type()) << ", получатель "
                  << notification.recipient().name() << ": " << notification.alert().title()
                  << " (" << notification_status_name(notification.status()) << ")\n";
    }
}

void print_stations(const AppState& state) {
    std::cout << "Станций: " << state.facade.stations().station_count() << ", активных: "
              << state.facade.stations().active_count() << "\n";
    for (const auto& station : state.facade.stations().network().stations()) {
        std::cout << "  " << station.name() << " [" << station.id() << "], "
                  << station.location().name() << ", " << station_status_name(station.status())
                  << ", датчиков: " << station.sensor_count()
                  << ", наблюдений: " << station.reading_count() << "\n";
    }
}

bool choose_city(const CityPreset*& selected) {
    selected = nullptr;
    std::cout << "Город:\n";
    for (int i = 0; i < CITY_COUNT; ++i) {
        std::cout << "  " << i + 1 << ". " << CITIES[i].name << "\n";
    }
    std::cout << "  0. назад\n";
    const auto choice = read_number("Город: ", 0, CITY_COUNT);
    if (!choice) return false;
    if (*choice == 0) return true;
    selected = &CITIES[*choice - 1];
    return true;
}

bool add_station_action(AppState& state) {
    const auto id = read_text("ID станции: ");
    if (!id) return false;
    const auto name = read_text("Название станции: ");
    if (!name) return false;
    const CityPreset* city = nullptr;
    if (!choose_city(city)) return false;
    if (city == nullptr) return true;
    state.facade.stations().register_station(
        WeatherStation(*id, *name, location_from(*city)));
    std::cout << "Станция добавлена.\n";
    return true;
}

bool remove_station_action(AppState& state) {
    const auto id = read_text("ID станции: ");
    if (!id) return false;
    if (state.facade.stations().remove_station(*id)) std::cout << "Станция удалена.\n";
    else std::cout << "Станция не найдена.\n";
    return true;
}

bool add_sensor_action(AppState& state) {
    const auto station_id = read_text("ID станции: ");
    if (!station_id) return false;
    const auto sensor_id = read_text("ID датчика: ");
    if (!sensor_id) return false;
    std::optional<SensorType> type;
    if (!choose_sensor_type(type)) return false;
    if (!type) return true;
    const auto unit = read_text("Единица измерения: ");
    if (!unit) return false;
    const auto minimum = read_number("Минимум: ", MIN_INPUT_VALUE, MAX_INPUT_VALUE);
    if (!minimum) return false;
    const auto maximum = read_number("Максимум: ", MIN_INPUT_VALUE, MAX_INPUT_VALUE);
    if (!maximum) return false;
    if (*minimum >= *maximum) { std::cout << "Минимум должен быть меньше максимума.\n"; return true; }
    const bool added = state.facade.stations().add_sensor(
        *station_id, Sensor(*sensor_id, *type, *unit, *minimum, *maximum));
    std::cout << (added ? "Датчик добавлен.\n" : "Датчик с таким ID уже есть.\n");
    return true;
}

bool record_reading_action(AppState& state) {
    const auto station_id = read_text("ID станции: ");
    if (!station_id) return false;
    const auto sensor_id = read_text("ID датчика: ");
    if (!sensor_id) return false;
    const auto value = read_number("Значение: ", MIN_INPUT_VALUE, MAX_INPUT_VALUE);
    if (!value) return false;
    const Timestamp moment = now();
    const SensorReading reading =
        state.facade.stations().record(*station_id, *sensor_id, *value, moment);
    std::cout << "Записано: " << sensor_type_name(reading.type()) << " " << std::fixed
              << std::setprecision(1) << reading.value() << " " << reading.unit() << " ("
              << reading_quality_name(reading.quality()) << ")\n";
    const WeatherStation* station = state.facade.stations().find(*station_id);
    const std::string region =
        station != nullptr ? station->location().region() : state.location.region();
    publish_alerts(state, state.facade.evaluate(reading, region, moment), moment);
    return true;
}

bool nearest_station_action(const AppState& state) {
    const auto latitude = read_number("Широта: ", MIN_LATITUDE, MAX_LATITUDE);
    if (!latitude) return false;
    const auto longitude = read_number("Долгота: ", MIN_LONGITUDE, MAX_LONGITUDE);
    if (!longitude) return false;
    const Coordinates point(*latitude, *longitude, 0.0);
    const WeatherStation* nearest = state.facade.stations().nearest(point);
    if (nearest == nullptr) { std::cout << "Активных станций нет.\n"; return true; }
    std::cout << "Ближайшая: " << nearest->name() << " [" << nearest->id() << "], "
              << station_status_name(nearest->status()) << ", " << std::fixed
              << std::setprecision(1) << nearest->location().coordinates().distance_to(point)
              << " км\n";
    return true;
}

bool print_station_readings(const AppState& state) {
    const auto station_id = read_text("ID станции: ");
    if (!station_id) return false;
    const WeatherStation* station = state.facade.stations().find(*station_id);
    if (station == nullptr) { std::cout << "Станция не найдена.\n"; return true; }
    if (station->readings().empty()) { std::cout << "Наблюдений нет.\n"; return true; }
    for (const auto& reading : station->readings()) {
        std::cout << "  " << format_time(reading.taken_at(), state.location.time_zone())
                  << ", " << sensor_type_name(reading.type()) << " " << std::fixed
                  << std::setprecision(1) << reading.value() << " " << reading.unit() << " ("
                  << reading_quality_name(reading.quality()) << ")\n";
    }
    return true;
}

bool add_rule_action(AppState& state) {
    const auto id = read_text("ID правила: ");
    if (!id) return false;
    const auto name = read_text("Название: ");
    if (!name) return false;
    std::optional<SensorType> metric;
    if (!choose_sensor_type(metric)) return false;
    if (!metric) return true;
    print_comparisons();
    const auto comparison = read_number("Сравнение: ", 1, 5);
    if (!comparison) return false;
    const auto threshold = read_number("Порог: ", MIN_INPUT_VALUE, MAX_INPUT_VALUE);
    if (!threshold) return false;
    print_severities();
    const auto severity = read_number("Уровень: ", 1, 5);
    if (!severity) return false;
    const auto region = read_line("Регион (Enter: все): ");
    if (!region) return false;
    const AlertSeverity level = severity_from_choice(*severity);
    const bool added = state.facade.alerts().add_rule(AlertRule(
        *id, *name, AlertLevel(level, severity_name(level)), *metric,
        comparison_from_choice(*comparison), *threshold, trim(*region)));
    std::cout << (added ? "Правило добавлено.\n" : "Правило с таким ID уже есть.\n");
    return true;
}

bool remove_rule_action(AppState& state) {
    const auto id = read_text("ID правила: ");
    if (!id) return false;
    if (state.facade.alerts().remove_rule(*id)) std::cout << "Правило удалено.\n"; else std::cout << "Правило не найдено.\n";
    return true;
}

bool evaluate_manual_action(AppState& state) {
    std::optional<SensorType> metric;
    if (!choose_sensor_type(metric)) return false;
    if (!metric) return true;
    const auto value = read_number("Значение: ", MIN_INPUT_VALUE, MAX_INPUT_VALUE);
    if (!value) return false;
    const auto region_line = read_line("Регион (Enter: текущий): ");
    if (!region_line) return false;
    const std::string region =
        trim(*region_line).empty() ? state.location.region() : trim(*region_line);
    const SensorType type = *metric;
    const Timestamp moment = now();
    const SensorReading reading("manual", type, *value, unit_for(type), moment);
    publish_alerts(state, state.facade.evaluate(reading, region, moment), moment);
    return true;
}

bool add_subscriber_action(AppState& state) {
    const auto id = read_text("ID пользователя: ");
    if (!id) return false;
    const auto name = read_text("Имя: ");
    if (!name) return false;
    const auto email = read_text("Эл. почта: ");
    if (!email) return false;
    const auto region_line = read_line("Регион (Enter: все): ");
    if (!region_line) return false;
    print_severities();
    const auto severity = read_number("Минимальный уровень: ", 1, 5);
    if (!severity) return false;
    print_channels();
    const auto channel = read_number("Канал: ", 1, 4);
    if (!channel) return false;
    const auto destination_line = read_line("Адрес канала (Enter: эл. почта): ");
    if (!destination_line) return false;
    const std::string destination =
        trim(*destination_line).empty() ? *email : trim(*destination_line);
    const AlertSeverity level = severity_from_choice(*severity);
    Subscriber subscriber(User(*id, *name, *email), trim(*region_line),
                          AlertLevel(level, severity_name(level)));
    subscriber.add_channel(AlertChannel(channel_from_choice(*channel), destination));
    const bool added = state.facade.subscriptions().add_subscriber(subscriber);
    std::cout << (added ? "Подписчик добавлен.\n" : "Подписчик с таким ID уже есть.\n");
    return true;
}

bool remove_subscriber_action(AppState& state) {
    const auto id = read_text("ID пользователя: ");
    if (!id) return false;
    if (state.facade.subscriptions().remove_subscriber(*id)) std::cout << "Подписчик удалён.\n";
    else std::cout << "Подписчик не найден.\n";
    return true;
}

bool change_location_action(AppState& state) {
    const CityPreset* city = nullptr;
    if (!choose_city(city)) return false;
    if (city == nullptr) return true;
    state.location = location_from(*city);
    std::cout << "Локация обновлена.\n";
    return true;
}

bool choose_setup(AppState& state) {
    std::cout << "Прогноз погоды\n1. Демонстрационные данные\n2. Настроить самому\n0. Выход\n";
    const auto choice = read_number("Выбор: ", 0, 2);
    if (!choice || *choice == 0) return false;
    if (*choice == 1) { seed_demo(state); std::cout << "Демонстрационные данные загружены.\n"; }
    else std::cout << "Данные пусты. Добавьте станции, правила и подписчиков через меню.\n";
    return true;
}

bool forecast_menu(AppState& state) {
    while (true) {
        std::cout << "\nПрогноз\n1. Показать прогноз\n0. Назад\n";
        const auto choice = read_number("Выбор: ", 0, 1);
        if (!choice) return false;
        if (*choice == 0) return true;
        const auto offset = read_number("Смещение старта, дней (0..30): ", 0, 30);
        if (!offset) return false;
        const auto days = read_number("Дней (1..16): ", 1, MAX_FORECAST_DAYS);
        if (!days) return false;
        const Timestamp start = add_days(now(), *offset);
        const Forecast forecast =
            state.facade.forecast_for(state.location, DateRange(start, add_days(start, *days)));
        std::cout << forecast.location().name() << ": " << forecast.day_count() << " дн.\n";
        int index = 1;
        for (const auto& day : forecast.days()) {
            std::cout << "  " << index++ << ". "
                      << format_time(day.period().start(), state.location.time_zone()) << " .. "
                      << format_time(day.period().end(), state.location.time_zone()) << ", "
                      << std::fixed << std::setprecision(1) << day.min_temperature() << ".."
                      << day.max_temperature() << " °C, точек: " << day.point_count()
                      << ", осадки: " << (day.precipitation_expected() ? "да" : "нет") << "\n";
        }
    }
}

bool reports_menu(AppState& state) {
    while (true) {
        std::cout << "\nОтчёты\n1. Дневной отчёт\n2. Недельный отчёт\n0. Назад\n";
        const auto choice = read_number("Выбор: ", 0, 2);
        if (!choice) return false;
        if (*choice == 0) return true;
        const auto offset = read_number("Смещение старта, дней (0..30): ", 0, 30);
        if (!offset) return false;
        const Timestamp start = add_days(now(), *offset);
        if (*choice == 1) {
            const auto report = state.facade.daily_report(state.location, start, "Дневной отчёт");
            std::cout << "Дневной отчёт: " << report.day().point_count() << " точек, "
                      << std::fixed << std::setprecision(1) << report.min_temperature() << ".."
                      << report.max_temperature() << " °C\n  период: "
                      << format_time(report.period().start(), state.location.time_zone())
                      << " .. " << format_time(report.period().end(), state.location.time_zone())
                      << ", осадки: " << (report.precipitation_expected() ? "да" : "нет") << "\n";
        } else {
            const auto report = state.facade.weekly_report(
                state.location, DateRange(start, add_days(start, DAYS_PER_WEEK)), "Недельный отчёт");
            std::cout << "Недельный отчёт: " << report.day_count() << " дней, "
                      << report.point_count() << " точек, " << std::fixed
                      << std::setprecision(1) << report.min_temperature() << ".."
                      << report.max_temperature() << " °C, дождливых: "
                      << report.precipitation_days() << "\n";
        }
    }
}

bool stations_menu(AppState& state) {
    while (true) {
        std::cout << "\nСтанции\n1. Список станций\n2. Добавить станцию\n"
                  << "3. Удалить станцию\n4. Добавить датчик\n5. Записать наблюдение\n"
                  << "6. Ближайшая станция\n7. Наблюдения станции\n0. Назад\n";
        const auto choice = read_number("Выбор: ", 0, 7);
        if (!choice) return false;
        if (*choice == 0) return true;
        try {
            switch (*choice) {
                case 1: print_stations(state); break;
                case 2: if (!add_station_action(state)) return false; break;
                case 3: if (!remove_station_action(state)) return false; break;
                case 4: if (!add_sensor_action(state)) return false; break;
                case 5: if (!record_reading_action(state)) return false; break;
                case 6: if (!nearest_station_action(state)) return false; break;
                case 7: if (!print_station_readings(state)) return false; break;
                default: break;
            }
        } catch (const WeatherException& error) { std::cout << "Ошибка: " << error.what() << "\n"; }
    }
}

bool alerts_menu(AppState& state) {
    while (true) {
        std::cout << "\nТревоги\n1. Список правил\n2. Добавить правило\n3. Удалить правило\n"
                  << "4. Активные тревоги\n5. История тревог\n6. Очистить истёкшие\n"
                  << "7. Оценить наблюдение вручную\n0. Назад\n";
        const auto choice = read_number("Выбор: ", 0, 7);
        if (!choice) return false;
        if (*choice == 0) return true;
        try {
            switch (*choice) {
                case 1:
                    if (state.facade.alerts().rule_count() == 0) std::cout << "Правил нет.\n";
                    for (const auto& rule : state.facade.alerts().engine().rules()) {
                        std::cout << "  " << rule.id() << " " << rule.name() << " ["
                                  << (rule.region().empty() ? "все" : rule.region()) << "]: "
                                  << sensor_type_name(rule.metric()) << " "
                                  << comparison_name(rule.comparison()) << " " << std::fixed
                                  << std::setprecision(1) << rule.threshold() << " ("
                                  << severity_name(rule.level().severity()) << ")\n";
                    }
                    break;
                case 2: if (!add_rule_action(state)) return false; break;
                case 3: if (!remove_rule_action(state)) return false; break;
                case 4:
                    print_alert_list(state, state.facade.alerts().active_alerts(now()));
                    break;
                case 5: {
                    const auto& alerts = state.facade.alerts().history().alerts();
                    if (alerts.empty()) std::cout << "История пуста.\n";
                    for (const auto& alert : alerts) {
                        print_alert(state, alert);
                        std::cout << "    " << (alert.is_active(now()) ? "активна" : "истекла") << "\n";
                    }
                    break;
                }
                case 6:
                    std::cout << "Удалено истёкших: " << state.facade.alerts().purge_expired(now()) << "\n";
                    break;
                case 7: if (!evaluate_manual_action(state)) return false; break;
                default: break;
            }
        } catch (const WeatherException& error) { std::cout << "Ошибка: " << error.what() << "\n"; }
    }
}

bool notifications_menu(AppState& state) {
    while (true) {
        std::cout << "\nУведомления и подписки\n1. Показать уведомления\n"<< "2. Список подписчиков\n"
        <<"3. Добавить подписчика\n4. Удалить подписчика\n5. Очистить уведомления\n0. Назад\n";
        const auto choice = read_number("Выбор: ", 0, 5);
        if (!choice) return false;
        if (*choice == 0) return true;
        try {
            switch (*choice) {
                case 1: print_notifications(state); break;
                case 2:
                    if (state.facade.subscriptions().subscriber_count() == 0) std::cout << "Подписчиков нет.\n";
                    for (const auto& subscriber : state.facade.subscriptions().subscribers()) {
                        std::cout << "  " << subscriber.user().name() << " ["
                                  << subscriber.user().id() << "], минимальный уровень: "
                                  << severity_name(subscriber.minimum_level().severity())
                                  << ", каналов: " << subscriber.channel_count() << "\n";
                    }
                    break;
                case 3: if (!add_subscriber_action(state)) return false; break;
                case 4: if (!remove_subscriber_action(state)) return false; break;
                case 5:
                    state.facade.subscriptions().clear_notifications();
                    std::cout << "Уведомления очищены.\n";
                    break;
                default: break;
            }
        } catch (const WeatherException& error) { std::cout << "Ошибка: " << error.what() << "\n"; }
    }
}

bool settings_menu(AppState& state) {
    while (true) {
        std::cout << "\nНастройки\n1. Показать локацию\n2. Изменить локацию\n"
                  << "3. Сбросить данные\n4. Загрузить демонстрационные данные\n0. Назад\n";
        const auto choice = read_number("Выбор: ", 0, 4);
        if (!choice) return false;
        if (*choice == 0) return true;
        switch (*choice) {
            case 1:
                std::cout << state.location.name() << " (" << state.location.country() << ", "
                          << state.location.region() << ")\n";
                break;
            case 2: if (!change_location_action(state)) return false; break;
            case 3: {
                const auto confirm = read_number("Сбросить все данные? 1: да, 0: нет: ", 0, 1);
                if (!confirm) return false;
                if (*confirm == 1) { state.facade = WeatherFacade(); std::cout << "Данные сброшены.\n"; }
                break;
            }
            case 4:
                state.facade = WeatherFacade();
                seed_demo(state);
                std::cout << "Демонстрационные данные загружены.\n";
                break;
            default: break;
        }
    }
}

void print_main_menu(const AppState& state) {
    std::cout << "Локация: " << state.location.name() << " (" << std::fixed
              << std::setprecision(2) << state.location.coordinates().latitude() << ", "
              << state.location.coordinates().longitude() << "), регион "
              << state.location.region() << "\n"
              << "Станции: " << state.facade.stations().station_count() << ", правила: "
              << state.facade.alerts().rule_count() << ", подписчики: "
              << state.facade.subscriptions().subscriber_count() << ", уведомления: "
              << state.facade.subscriptions().notifications().size() << "\n"
              << "1. Прогноз\n2. Отчёты\n3. Станции\n4. Тревоги\n"
              << "5. Уведомления и подписки\n6. Настройки\n0. Выход\n";
}
}

int main() {
    AppState state;
    if (!choose_setup(state)) return 0;
    bool running = true;
    while (running) {
        print_main_menu(state);
        const auto choice = read_number("Выбор: ", 0, 6);
        if (!choice || *choice == 0) break;
        try {
            switch (*choice) {
                case MENU_FORECAST: running = forecast_menu(state); break;
                case MENU_REPORTS: running = reports_menu(state); break;
                case MENU_STATIONS: running = stations_menu(state); break;
                case MENU_ALERTS: running = alerts_menu(state); break;
                case MENU_NOTIFICATIONS: running = notifications_menu(state); break;
                case MENU_SETTINGS: running = settings_menu(state); break;
                default: break;
            }
        } catch (const WeatherException& error) { std::cout << "Ошибка: " << error.what() << "\n"; }
        catch (const std::exception& error) { std::cout << "Ошибка: " << error.what() << "\n"; }
    }
    return 0;
}