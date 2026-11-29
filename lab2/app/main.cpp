#include "Auditorium.hpp"
#include "Balcony.hpp"
#include "BoxOffice.hpp"
#include "Cashier.hpp"
#include "DressCircle.hpp"
#include "FinancialReport.hpp"
#include "InvalidTicketException.hpp"
#include "LostItemClaim.hpp"
#include "ParterreBoxes.hpp"
#include "Poster.hpp"
#include "RearStalls.hpp"
#include "Seat.hpp"
#include "Stage.hpp"
#include "Stalls.hpp"
#include "Theatre.hpp"
#include "TheatreException.hpp"
#include "Ticket.hpp"
#include "TicketOffice.hpp"
#include "Wardrobe.hpp"
#include "WardrobeRecord.hpp"

#include <iostream>
#include <memory>
#include <optional>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

namespace {

constexpr double STAGE_WIDTH_M = 14.0;
constexpr double STAGE_DEPTH_M = 10.0;
constexpr double STAGE_HEIGHT_M = 7.0;
constexpr int WARDROBE_HANGERS_DEFAULT = 40;
constexpr int WARDROBE_TOKENS_DEFAULT = 40;
constexpr double BASE_PRICE_DEFAULT = 50.0;
constexpr int CASHIER_ID = 1;
constexpr int CASHIER_BIRTH_YEAR = 1992;
constexpr double CASHIER_SALARY = 1500.0;
constexpr int CASHIER_HIRE_YEAR = 2018;
constexpr double TAX_PERCENT = 13.0;
constexpr int FIRST_ITEM_ID = 1;
constexpr int FIRST_ENTRY_INDEX = 1;

constexpr int MENU_EXIT = 0;

constexpr int MAIN_TICKETS = 1;
constexpr int MAIN_WARDROBE = 2;
constexpr int MAIN_POSTER = 3;
constexpr int MAIN_FINANCE = 4;
constexpr int MAIN_THEATRE = 5;

constexpr int TICKETS_MAP = 1;
constexpr int TICKETS_BUY = 2;
constexpr int TICKETS_REFUND = 3;
constexpr int TICKETS_LIST = 4;

constexpr int WARDROBE_STORE = 1;
constexpr int WARDROBE_RETURN = 2;
constexpr int WARDROBE_CLAIM = 3;
constexpr int WARDROBE_RESOLVE_CLAIM = 4;
constexpr int WARDROBE_CLAIMS = 5;
constexpr int WARDROBE_STATE = 6;
constexpr int WARDROBE_OPEN = 7;
constexpr int WARDROBE_CLOSE = 8;

constexpr int POSTER_SHOW = 1;
constexpr int POSTER_ADD = 2;
constexpr int POSTER_REMOVE = 3;
constexpr int POSTER_PUBLISH = 4;
constexpr int POSTER_UNPUBLISH = 5;

constexpr int FINANCE_SHOW = 1;
constexpr int FINANCE_EXPENSE = 2;

constexpr int THEATRE_OPEN = 1;
constexpr int THEATRE_CLOSE = 2;
constexpr int THEATRE_INFO = 3;

constexpr int SETUP_QUICK = 1;
constexpr int SETUP_MANUAL = 2;

constexpr int ZONE_STALLS = 1;
constexpr int ZONE_BALCONY = 2;
constexpr int ZONE_DRESS_CIRCLE = 3;
constexpr int ZONE_REAR_STALLS = 4;
constexpr int ZONE_PARTERRE_BOXES = 5;

struct ZoneConfig {
    int type = 0;
    int rows = 0;
    int seats = 0;
};

struct SetupConfig {
    std::string theatre_name;
    double base_price = 0.0;
    int hangers = 0;
    int tokens = 0;
    std::vector<ZoneConfig> zones;
};

struct ZonePreset {
    int type;
    const char* title;
    int quick_rows;
    int quick_seats;
};

constexpr ZonePreset ZONE_PRESETS[] = {
    {ZONE_STALLS, "Партер", 5, 8},
    {ZONE_BALCONY, "Балкон", 3, 6},
    {ZONE_DRESS_CIRCLE, "Бельэтаж", 3, 6},
    {ZONE_REAR_STALLS, "Задние ряды партера", 2, 8},
    {ZONE_PARTERRE_BOXES, "Ложи партера", 2, 4},
};

struct AppState {
    Auditorium auditorium;
    std::shared_ptr<TicketOffice> ticket_office;
    Wardrobe wardrobe;
    BoxOffice box_office;
    Poster poster;
    FinancialReport report;
    Cashier cashier;
    Theatre theatre;
    double base_price;
    int next_item_id;
};

struct SeatRequest {
    std::string zone_name;
    int row = 0;
    int seat_number = 0;
};

class SeatGuard {
public:
    explicit SeatGuard(Seat& seat) : seat_(&seat) {}
    ~SeatGuard() {
        if (seat_ != nullptr) {
            seat_->release();
        }
    }
    SeatGuard(const SeatGuard&) = delete;
    SeatGuard& operator=(const SeatGuard&) = delete;
    void dismiss() {
        seat_ = nullptr;
    }

private:
    Seat* seat_;
};

bool parse_int(const std::string& line, int& value) {
    std::istringstream stream(line);
    int parsed = 0;
    if (!(stream >> parsed)) {
        return false;
    }
    stream >> std::ws;
    if (!stream.eof()) {
        return false;
    }
    value = parsed;
    return true;
}

bool parse_double(const std::string& line, double& value) {
    std::istringstream stream(line);
    double parsed = 0.0;
    if (!(stream >> parsed)) {
        return false;
    }
    stream >> std::ws;
    if (!stream.eof()) {
        return false;
    }
    value = parsed;
    return true;
}

bool read_int(const std::string& prompt, int& value) {
    while (true) {
        std::cout << prompt;
        std::string line;
        if (!std::getline(std::cin, line)) {
            return false;
        }
        if (parse_int(line, value)) {
            return true;
        }
        std::cout << "Введите целое число.\n";
    }
}

bool read_double(const std::string& prompt, double& value) {
    while (true) {
        std::cout << prompt;
        std::string line;
        if (!std::getline(std::cin, line)) {
            return false;
        }
        if (parse_double(line, value)) {
            return true;
        }
        std::cout << "Введите число.\n";
    }
}

bool read_text(const std::string& prompt, std::string& value) {
    while (true) {
        std::cout << prompt;
        if (!std::getline(std::cin, value)) {
            return false;
        }
        if (!value.empty()) {
            return true;
        }
        std::cout << "Строка не может быть пустой.\n";
    }
}

bool read_positive_int(const std::string& prompt, int& value) {
    while (true) {
        int parsed = 0;
        if (!read_int(prompt, parsed)) {
            return false;
        }
        if (parsed > 0) {
            value = parsed;
            return true;
        }
        std::cout << "Значение должно быть положительным.\n";
    }
}

bool read_positive_double(const std::string& prompt, double& value) {
    while (true) {
        double parsed = 0.0;
        if (!read_double(prompt, parsed)) {
            return false;
        }
        if (parsed > 0.0) {
            value = parsed;
            return true;
        }
        std::cout << "Значение должно быть положительным.\n";
    }
}

std::shared_ptr<AuditoriumZone> make_zone(int type, int rows, int seats) {
    switch (type) {
        case ZONE_STALLS:
            return std::make_shared<Stalls>(rows, seats);
        case ZONE_BALCONY:
            return std::make_shared<Balcony>(rows, seats);
        case ZONE_DRESS_CIRCLE:
            return std::make_shared<DressCircle>(rows, seats);
        case ZONE_REAR_STALLS:
            return std::make_shared<RearStalls>(rows, seats);
        case ZONE_PARTERRE_BOXES:
            return std::make_shared<ParterreBoxes>(rows, seats);
        default:
            throw TheatreException("Неизвестный тип зоны");
    }
}

SetupConfig quick_config() {
    SetupConfig config;
    config.theatre_name = "Национальный театр";
    config.base_price = BASE_PRICE_DEFAULT;
    config.hangers = WARDROBE_HANGERS_DEFAULT;
    config.tokens = WARDROBE_TOKENS_DEFAULT;
    for (const auto& preset : ZONE_PRESETS) {
        config.zones.push_back(ZoneConfig{preset.type, preset.quick_rows, preset.quick_seats});
    }
    return config;
}

bool read_row_count(const std::string& prompt, int& rows) {
    while (true) {
        if (!read_int(prompt, rows)) {
            return false;
        }
        if (rows >= 0) {
            return true;
        }
        std::cout << "Количество рядов не может быть отрицательным.\n";
    }
}

bool read_zone_spec(const ZonePreset& preset, ZoneConfig& zone) {
    int rows = 0;
    if (!read_row_count("  " + std::string(preset.title) + " — рядов (0 — пропустить): ", rows)) {
        return false;
    }
    if (rows == 0) {
        zone.rows = 0;
        return true;
    }
    int seats = 0;
    if (!read_positive_int("  Мест в ряду: ", seats)) {
        return false;
    }
    zone.type = preset.type;
    zone.rows = rows;
    zone.seats = seats;
    return true;
}

bool read_theatre_settings(SetupConfig& config) {
    if (!read_text("Название театра: ", config.theatre_name)) {
        return false;
    }
    if (!read_positive_double("Базовая цена билета: ", config.base_price)) {
        return false;
    }
    if (!read_positive_int("Количество вешалок: ", config.hangers)) {
        return false;
    }
    return read_positive_int("Количество номерков: ", config.tokens);
}

bool read_zones(std::vector<ZoneConfig>& zones) {
    while (true) {
        zones.clear();
        for (const auto& preset : ZONE_PRESETS) {
            ZoneConfig zone;
            if (!read_zone_spec(preset, zone)) {
                return false;
            }
            if (zone.rows > 0) {
                zones.push_back(zone);
            }
        }
        if (!zones.empty()) {
            return true;
        }
        std::cout << "Нужно добавить хотя бы одну зону.\n";
    }
}

bool build_manual_config(SetupConfig& config) {
    if (!read_theatre_settings(config)) {
        return false;
    }
    return read_zones(config.zones);
}

std::optional<SetupConfig> run_setup_wizard() {
    std::cout << "=== Настройка театра ===\n";
    while (true) {
        int mode = 0;
        if (!read_int("1 — быстрый старт, 2 — ручная настройка: ", mode)) {
            return std::nullopt;
        }
        if (mode == SETUP_QUICK) {
            return quick_config();
        }
        if (mode == SETUP_MANUAL) {
            SetupConfig config;
            if (!build_manual_config(config)) {
                return std::nullopt;
            }
            return config;
        }
        std::cout << "Введите 1 или 2.\n";
    }
}

Auditorium create_auditorium(const SetupConfig& config) {
    auto stage = std::make_shared<Stage>(STAGE_WIDTH_M, STAGE_DEPTH_M, STAGE_HEIGHT_M);
    Auditorium hall("Большой зал", stage);
    for (const auto& zone : config.zones) {
        hall.add_zone(make_zone(zone.type, zone.rows, zone.seats));
    }
    return hall;
}

Poster create_poster() {
    Poster poster("Афиша сезона", "2026/2027");
    poster.add_entry("Гамлет");
    poster.add_entry("Ревизор");
    poster.publish();
    return poster;
}

Cashier create_cashier() {
    Cashier cashier(CASHIER_ID, "Анна Соколова", CASHIER_BIRTH_YEAR, "+375291234567",
                    "cashier@theatre.by", CASHIER_SALARY, CASHIER_HIRE_YEAR, TAX_PERCENT);
    cashier.open_register();
    return cashier;
}

AppState create_app_state(const SetupConfig& config) {
    Auditorium hall = create_auditorium(config);
    auto office = std::make_shared<TicketOffice>("Главная касса");
    office->open();
    BoxOffice box_office("Кассовый зал");
    box_office.add_counter(office);
    box_office.open();
    Wardrobe wardrobe("Основной гардероб", config.hangers, config.tokens);
    wardrobe.open();
    Poster poster = create_poster();
    FinancialReport report("Отчёт за вечер");
    Cashier cashier = create_cashier();
    Theatre theatre(config.theatre_name, hall, *office, wardrobe, box_office);
    theatre.open();
    return AppState{std::move(hall), std::move(office), std::move(wardrobe),
                    std::move(box_office), std::move(poster), std::move(report),
                    std::move(cashier), std::move(theatre), config.base_price, FIRST_ITEM_ID};
}

void ensure_theatre_open(const AppState& state) {
    if (!state.theatre.is_open()) {
        throw TheatreException("Театр закрыт");
    }
}

void print_main_menu(const AppState& state) {
    std::cout << "\n=== " << state.theatre.get_name() << " ["
              << (state.theatre.is_open() ? "открыт" : "закрыт") << "] ===\n"
              << MAIN_TICKETS << ". Билеты\n"
              << MAIN_WARDROBE << ". Гардероб\n"
              << MAIN_POSTER << ". Афиша\n"
              << MAIN_FINANCE << ". Финансы\n"
              << MAIN_THEATRE << ". Театр\n"
              << MENU_EXIT << ". Выход\n";
}

void print_tickets_menu() {
    std::cout << "\n--- Билеты ---\n"
              << TICKETS_MAP << ". Схема зала\n"
              << TICKETS_BUY << ". Купить билет\n"
              << TICKETS_REFUND << ". Вернуть билет\n"
              << TICKETS_LIST << ". Проданные билеты\n"
              << MENU_EXIT << ". Назад\n";
}

void print_wardrobe_menu() {
    std::cout << "\n--- Гардероб ---\n"
              << WARDROBE_STORE << ". Сдать вещь\n"
              << WARDROBE_RETURN << ". Забрать вещь\n"
              << WARDROBE_CLAIM << ". Подать заявку о пропаже\n"
              << WARDROBE_RESOLVE_CLAIM << ". Закрыть заявку\n"
              << WARDROBE_CLAIMS << ". Показать заявки\n"
              << WARDROBE_STATE << ". Состояние гардероба\n"
              << WARDROBE_OPEN << ". Открыть гардероб\n"
              << WARDROBE_CLOSE << ". Закрыть гардероб\n"
              << MENU_EXIT << ". Назад\n";
}

void print_poster_menu() {
    std::cout << "\n--- Афиша ---\n"
              << POSTER_SHOW << ". Показать афишу\n"
              << POSTER_ADD << ". Добавить строку\n"
              << POSTER_REMOVE << ". Удалить строку\n"
              << POSTER_PUBLISH << ". Опубликовать\n"
              << POSTER_UNPUBLISH << ". Снять с публикации\n"
              << MENU_EXIT << ". Назад\n";
}

void print_finance_menu() {
    std::cout << "\n--- Финансы ---\n"
              << FINANCE_SHOW << ". Показать отчёт\n"
              << FINANCE_EXPENSE << ". Добавить расход\n"
              << MENU_EXIT << ". Назад\n";
}

void print_theatre_menu() {
    std::cout << "\n--- Театр ---\n"
              << THEATRE_OPEN << ". Открыть театр\n"
              << THEATRE_CLOSE << ". Закрыть театр\n"
              << THEATRE_INFO << ". Информация\n"
              << MENU_EXIT << ". Назад\n";
}

std::string seat_marker(const Seat& seat) {
    if (seat.is_available()) {
        return "[" + std::to_string(seat.get_number()) + "]";
    }
    return "[X]";
}

void show_seat_map(const AppState& state) {
    std::cout << "Зал «" << state.auditorium.get_name() << "», мест: "
              << state.auditorium.total_capacity() << ", свободно: "
              << state.auditorium.count_available_seats() << "\n";
    for (const auto& zone : state.auditorium.get_zones()) {
        std::cout << "\nЗона «" << zone->get_name() << "», цена "
                  << zone->calculate_seat_price(state.base_price) << "\n";
        for (const auto& row : zone->get_rows()) {
            std::cout << "  Ряд " << row.get_number() << ":";
            for (const auto& seat : row.get_seats()) {
                std::cout << " " << seat_marker(seat);
            }
            std::cout << "\n";
        }
    }
}

void show_tickets(const AppState& state) {
    const std::vector<Ticket>& tickets = state.ticket_office->get_tickets();
    if (tickets.empty()) {
        std::cout << "Билеты ещё не проданы\n";
        return;
    }
    for (const auto& ticket : tickets) {
        std::cout << "#" << ticket.get_ticket_id() << ": " << ticket.get_zone_name()
                  << ", ряд " << ticket.get_row() << ", место " << ticket.get_seat_number()
                  << ", цена " << ticket.calculate_final_price()
                  << (ticket.is_sold() ? " (продан)" : " (возвращён)") << "\n";
    }
}

const Ticket& find_ticket(const TicketOffice& office, int ticket_id) {
    for (const auto& ticket : office.get_tickets()) {
        if (ticket.get_ticket_id() == ticket_id) {
            return ticket;
        }
    }
    throw InvalidTicketException("Билет с таким идентификатором не найден");
}

bool read_seat_request(SeatRequest& request) {
    if (!read_text("Название зоны: ", request.zone_name)) {
        return false;
    }
    if (!read_positive_int("Ряд: ", request.row)) {
        return false;
    }
    return read_positive_int("Место: ", request.seat_number);
}

void handle_buy_ticket(AppState& state) {
    ensure_theatre_open(state);
    SeatRequest request;
    if (!read_seat_request(request)) {
        return;
    }
    auto zone = state.auditorium.find_zone(request.zone_name);
    double price = zone->calculate_seat_price(state.base_price);
    Seat& seat = zone->find_seat(request.row, request.seat_number);
    seat.reserve();
    SeatGuard guard(seat);
    Ticket ticket = state.ticket_office->sell_ticket(request.zone_name, request.row,
                                                     request.seat_number, price);
    guard.dismiss();
    state.report.add_income(ticket.calculate_final_price());
    std::cout << "Продан билет #" << ticket.get_ticket_id() << " за "
              << ticket.calculate_final_price() << "\n";
}

void handle_refund_ticket(AppState& state) {
    int ticket_id = 0;
    if (!read_positive_int("Номер билета: ", ticket_id)) {
        return;
    }
    const Ticket& ticket = find_ticket(*state.ticket_office, ticket_id);
    double amount = ticket.calculate_final_price();
    std::string zone_name = ticket.get_zone_name();
    int row = ticket.get_row();
    int seat_number = ticket.get_seat_number();
    state.ticket_office->refund_ticket(ticket_id);
    state.report.add_refund(amount);
    auto zone = state.auditorium.find_zone(zone_name);
    zone->find_seat(row, seat_number).release();
    std::cout << "Билет #" << ticket_id << " возвращён, сумма " << amount << "\n";
}

void handle_store_item(AppState& state) {
    ensure_theatre_open(state);
    std::string description;
    if (!read_text("Описание вещи: ", description)) {
        return;
    }
    WardrobeRecord record = state.wardrobe.accept_item(state.next_item_id, description);
    ++state.next_item_id;
    std::cout << "Вещь принята, номерок #" << record.get_token_number() << ", вешалка #"
              << record.get_hanger_number() << "\n";
}

void handle_return_item(AppState& state) {
    int token_number = 0;
    if (!read_positive_int("Номер номерка: ", token_number)) {
        return;
    }
    int item_id = state.wardrobe.return_item(token_number);
    std::cout << "Возвращена вещь ID " << item_id << "\n";
}

void handle_register_claim(AppState& state) {
    std::string description;
    if (!read_text("Описание пропавшей вещи: ", description)) {
        return;
    }
    std::string claimant;
    if (!read_text("Имя заявителя: ", claimant)) {
        return;
    }
    LostItemClaim claim = state.wardrobe.register_claim(description, claimant);
    std::cout << "Заявка #" << claim.get_claim_id() << " зарегистрирована\n";
}

void handle_resolve_claim(AppState& state) {
    int claim_id = 0;
    if (!read_positive_int("Номер заявки: ", claim_id)) {
        return;
    }
    state.wardrobe.resolve_claim(claim_id);
    std::cout << "Заявка #" << claim_id << " закрыта\n";
}

void show_claims(const AppState& state) {
    if (state.wardrobe.get_claims().empty()) {
        std::cout << "Заявок нет\n";
        return;
    }
    for (const auto& claim : state.wardrobe.get_claims()) {
        std::cout << "#" << claim.get_claim_id() << ": " << claim.get_item_description()
                  << ", заявитель " << claim.get_claimant_name() << " — "
                  << (claim.is_resolved() ? "закрыта" : "открыта") << "\n";
    }
}

void show_wardrobe_state(const AppState& state) {
    std::cout << "Гардероб «" << state.wardrobe.get_name() << "» "
              << (state.wardrobe.is_open() ? "открыт" : "закрыт")
              << ", вещей на хранении: " << state.wardrobe.count_stored() << "\n";
    for (const auto& record : state.wardrobe.get_records()) {
        std::cout << "  Запись #" << record.get_record_id() << ": вещь "
                  << record.get_item_id() << ", номерок " << record.get_token_number()
                  << (record.is_open() ? " (на хранении)" : " (возвращена)") << "\n";
    }
}

void handle_open_wardrobe(AppState& state) {
    state.wardrobe.open();
    std::cout << "Гардероб открыт\n";
}

void handle_close_wardrobe(AppState& state) {
    state.wardrobe.close();
    std::cout << "Гардероб закрыт\n";
}

void show_poster(const AppState& state) {
    std::cout << "«" << state.poster.get_title() << "», сезон " << state.poster.get_season()
              << " (" << (state.poster.is_published() ? "опубликована" : "черновик") << ")\n";
    if (state.poster.get_entries().empty()) {
        std::cout << "  Афиша пуста\n";
        return;
    }
    int index = FIRST_ENTRY_INDEX;
    for (const auto& entry : state.poster.get_entries()) {
        std::cout << "  " << index << ". " << entry << "\n";
        ++index;
    }
}

void handle_add_poster_entry(AppState& state) {
    std::string entry;
    if (!read_text("Новая строка афиши: ", entry)) {
        return;
    }
    state.poster.add_entry(entry);
    std::cout << "Строка добавлена\n";
}

void handle_remove_poster_entry(AppState& state) {
    show_poster(state);
    int index = 0;
    if (!read_positive_int("Номер строки для удаления: ", index)) {
        return;
    }
    state.poster.remove_entry(index - FIRST_ENTRY_INDEX);
    std::cout << "Строка удалена\n";
}

void handle_publish_poster(AppState& state) {
    state.poster.publish();
    std::cout << "Афиша опубликована\n";
}

void handle_unpublish_poster(AppState& state) {
    state.poster.unpublish();
    std::cout << "Афиша снята с публикации\n";
}

void show_finance(const AppState& state) {
    std::cout << state.report.get_title() << "\n"
              << "Доход: " << state.report.get_income() << "\n"
              << "Расход: " << state.report.get_expenses() << "\n"
              << "Возвраты: " << state.report.get_refunds() << "\n"
              << "Прибыль: " << state.report.calculate_profit() << "\n";
    for (const auto& operation : state.report.get_operations()) {
        std::cout << "  " << operation << "\n";
    }
}

void handle_add_expense(AppState& state) {
    double amount = 0.0;
    if (!read_positive_double("Сумма расхода: ", amount)) {
        return;
    }
    state.report.add_expense(amount);
    std::cout << "Расход добавлен\n";
}

void handle_open_theatre(AppState& state) {
    state.theatre.open();
    std::cout << "Театр открыт\n";
}

void handle_close_theatre(AppState& state) {
    state.theatre.close();
    std::cout << "Театр закрыт\n";
}

void show_theatre_info(const AppState& state) {
    std::cout << "Театр: " << state.theatre.get_name() << "\n"
              << "Статус: " << (state.theatre.is_open() ? "открыт" : "закрыт") << "\n"
              << "Зал: " << state.auditorium.get_name() << "\n"
              << "Вместимость: " << state.auditorium.total_capacity()
              << ", свободно: " << state.auditorium.count_available_seats() << "\n"
              << "Касса: " << state.ticket_office->get_name() << " ("
              << (state.ticket_office->is_open() ? "открыта" : "закрыта") << ")\n"
              << "Гардероб: " << state.wardrobe.get_name() << " ("
              << (state.wardrobe.is_open() ? "открыт" : "закрыт") << "), вещей: "
              << state.wardrobe.count_stored() << "\n"
              << "Кассовый зал: " << state.box_office.get_hall_name() << " ("
              << (state.box_office.is_open() ? "открыт" : "закрыт") << "), касс открыто: "
              << state.box_office.count_open_counters() << " из "
              << state.box_office.get_counters().size() << "\n"
              << "Кассир: " << state.cashier.get_full_name() << ", баланс: "
              << state.cashier.get_balance() << ", платежей: "
              << state.cashier.get_processed_payments() << "\n";
}

void execute_tickets_choice(int choice, AppState& state) {
    switch (choice) {
        case TICKETS_MAP: show_seat_map(state); break;
        case TICKETS_BUY: handle_buy_ticket(state); break;
        case TICKETS_REFUND: handle_refund_ticket(state); break;
        case TICKETS_LIST: show_tickets(state); break;
        default: std::cout << "Неизвестный пункт меню\n"; break;
    }
}

void execute_wardrobe_choice(int choice, AppState& state) {
    switch (choice) {
        case WARDROBE_STORE: handle_store_item(state); break;
        case WARDROBE_RETURN: handle_return_item(state); break;
        case WARDROBE_CLAIM: handle_register_claim(state); break;
        case WARDROBE_RESOLVE_CLAIM: handle_resolve_claim(state); break;
        case WARDROBE_CLAIMS: show_claims(state); break;
        case WARDROBE_STATE: show_wardrobe_state(state); break;
        case WARDROBE_OPEN: handle_open_wardrobe(state); break;
        case WARDROBE_CLOSE: handle_close_wardrobe(state); break;
        default: std::cout << "Неизвестный пункт меню\n"; break;
    }
}

void execute_poster_choice(int choice, AppState& state) {
    switch (choice) {
        case POSTER_SHOW: show_poster(state); break;
        case POSTER_ADD: handle_add_poster_entry(state); break;
        case POSTER_REMOVE: handle_remove_poster_entry(state); break;
        case POSTER_PUBLISH: handle_publish_poster(state); break;
        case POSTER_UNPUBLISH: handle_unpublish_poster(state); break;
        default: std::cout << "Неизвестный пункт меню\n"; break;
    }
}

void execute_finance_choice(int choice, AppState& state) {
    switch (choice) {
        case FINANCE_SHOW: show_finance(state); break;
        case FINANCE_EXPENSE: handle_add_expense(state); break;
        default: std::cout << "Неизвестный пункт меню\n"; break;
    }
}

void execute_theatre_choice(int choice, AppState& state) {
    switch (choice) {
        case THEATRE_OPEN: handle_open_theatre(state); break;
        case THEATRE_CLOSE: handle_close_theatre(state); break;
        case THEATRE_INFO: show_theatre_info(state); break;
        default: std::cout << "Неизвестный пункт меню\n"; break;
    }
}

bool run_tickets_menu(AppState& state) {
    while (true) {
        print_tickets_menu();
        int choice = 0;
        if (!read_int("Выберите пункт: ", choice)) {
            return false;
        }
        if (choice == MENU_EXIT) {
            return true;
        }
        try {
            execute_tickets_choice(choice, state);
        } catch (const TheatreException& ex) {
            std::cout << "Ошибка: " << ex.what() << "\n";
        }
    }
}

bool run_wardrobe_menu(AppState& state) {
    while (true) {
        print_wardrobe_menu();
        int choice = 0;
        if (!read_int("Выберите пункт: ", choice)) {
            return false;
        }
        if (choice == MENU_EXIT) {
            return true;
        }
        try {
            execute_wardrobe_choice(choice, state);
        } catch (const TheatreException& ex) {
            std::cout << "Ошибка: " << ex.what() << "\n";
        }
    }
}

bool run_poster_menu(AppState& state) {
    while (true) {
        print_poster_menu();
        int choice = 0;
        if (!read_int("Выберите пункт: ", choice)) {
            return false;
        }
        if (choice == MENU_EXIT) {
            return true;
        }
        try {
            execute_poster_choice(choice, state);
        } catch (const TheatreException& ex) {
            std::cout << "Ошибка: " << ex.what() << "\n";
        }
    }
}

bool run_finance_menu(AppState& state) {
    while (true) {
        print_finance_menu();
        int choice = 0;
        if (!read_int("Выберите пункт: ", choice)) {
            return false;
        }
        if (choice == MENU_EXIT) {
            return true;
        }
        try {
            execute_finance_choice(choice, state);
        } catch (const TheatreException& ex) {
            std::cout << "Ошибка: " << ex.what() << "\n";
        }
    }
}

bool run_theatre_menu(AppState& state) {
    while (true) {
        print_theatre_menu();
        int choice = 0;
        if (!read_int("Выберите пункт: ", choice)) {
            return false;
        }
        if (choice == MENU_EXIT) {
            return true;
        }
        try {
            execute_theatre_choice(choice, state);
        } catch (const TheatreException& ex) {
            std::cout << "Ошибка: " << ex.what() << "\n";
        }
    }
}

bool execute_main_choice(int choice, AppState& state) {
    switch (choice) {
        case MAIN_TICKETS:
            return run_tickets_menu(state);
        case MAIN_WARDROBE:
            return run_wardrobe_menu(state);
        case MAIN_POSTER:
            return run_poster_menu(state);
        case MAIN_FINANCE:
            return run_finance_menu(state);
        case MAIN_THEATRE:
            return run_theatre_menu(state);
        default:
            std::cout << "Неизвестный пункт меню\n";
            return true;
    }
}

void run_main_menu(AppState& state) {
    while (true) {
        print_main_menu(state);
        int choice = 0;
        if (!read_int("Выберите пункт: ", choice)) {
            return;
        }
        if (choice == MENU_EXIT) {
            return;
        }
        try {
            if (!execute_main_choice(choice, state)) {
                return;
            }
        } catch (const TheatreException& ex) {
            std::cout << "Ошибка: " << ex.what() << "\n";
        }
    }
}

}

int main() {
    try {
        std::optional<SetupConfig> config = run_setup_wizard();
        if (!config) {
            std::cout << "Настройка отменена.\n";
            return 0;
        }
        AppState state = create_app_state(*config);
        run_main_menu(state);
    } catch (const TheatreException& ex) {
        std::cout << "Ошибка: " << ex.what() << "\n";
        return 1;
    }
    return 0;
}
