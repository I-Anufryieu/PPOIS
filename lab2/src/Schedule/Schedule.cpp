#include "Schedule.hpp"

#include "ScheduleConflictException.hpp"
#include "TheatreException.hpp"

#include <utility>

void Schedule::add_rehearsal(Rehearsal rehearsal) {
    if (has_conflict(rehearsal)) {
        throw ScheduleConflictException("Репетиция пересекается с уже запланированной");
    }
    rehearsals_.push_back(std::move(rehearsal));
}

void Schedule::remove_rehearsal(int index) {
    if (index < 0 || index >= static_cast<int>(rehearsals_.size())) {
        throw TheatreException("Неверный индекс репетиции");
    }
    rehearsals_.erase(rehearsals_.begin() + index);
}

void Schedule::add_session(ShowSession session) {
    for (const auto& existing : sessions_) {
        bool same_day = existing.get_day() == session.get_day();
        bool same_hour = existing.get_start_hour() == session.get_start_hour();
        if (same_day && same_hour) {
            throw ScheduleConflictException("Сеанс совпадает с уже запланированным");
        }
    }
    sessions_.push_back(std::move(session));
}

bool Schedule::has_conflict(const Rehearsal& rehearsal) const {
    for (const auto& existing : rehearsals_) {
        if (existing.overlaps(rehearsal)) {
            return true;
        }
    }
    return false;
}

int Schedule::count_on_day(int day) const {
    int total = 0;
    for (const auto& rehearsal : rehearsals_) {
        if (rehearsal.get_day() == day) {
            ++total;
        }
    }
    for (const auto& session : sessions_) {
        if (session.get_day() == day) {
            ++total;
        }
    }
    return total;
}

const std::vector<Rehearsal>& Schedule::get_rehearsals() const {
    return rehearsals_;
}

const std::vector<ShowSession>& Schedule::get_sessions() const {
    return sessions_;
}
