#pragma once

#include "Rehearsal.hpp"
#include "ShowSession.hpp"

#include <vector>

class Schedule {
public:
    Schedule() = default;
    ~Schedule() = default;

    void add_rehearsal(Rehearsal rehearsal);
    void remove_rehearsal(int index);
    void add_session(ShowSession session);
    bool has_conflict(const Rehearsal& rehearsal) const;
    int count_on_day(int day) const;

    const std::vector<Rehearsal>& get_rehearsals() const;
    const std::vector<ShowSession>& get_sessions() const;

private:
    std::vector<Rehearsal> rehearsals_;
    std::vector<ShowSession> sessions_;
};
