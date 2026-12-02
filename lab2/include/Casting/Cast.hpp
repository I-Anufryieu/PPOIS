#pragma once

#include "Role.hpp"

#include <string>
#include <vector>

class Cast {
public:
    explicit Cast(std::string performance_title);
    ~Cast() = default;

    void add_role(Role role);
    void assign_actor(int role_index, int actor_id);
    void unassign_actor(int role_index);
    int find_actor(int role_index) const;
    bool is_complete() const;
    int count_assigned() const;

    const std::string& get_performance_title() const;
    const std::vector<Role>& get_roles() const;
    const std::vector<int>& get_assigned_actor_ids() const;

private:
    std::string performance_title_;
    std::vector<Role> roles_;
    std::vector<int> assigned_actor_ids_;
};
