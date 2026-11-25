#pragma once

#include "Actor.hpp"
#include "Director.hpp"

#include <memory>
#include <string>
#include <vector>

class Troupe {
public:
    Troupe(std::string name, int max_size);
    ~Troupe() = default;

    void add_actor(const std::shared_ptr<Actor>& actor);
    void remove_actor(int employee_id);
    bool has_actor(int employee_id) const;
    void set_director(const std::shared_ptr<Director>& director);
    std::shared_ptr<Actor> find_actor_for_role(const std::string& role_name,
                                               int min_height_cm) const;
    bool is_full() const;
    int get_actor_count() const;

    const std::string& get_name() const;
    int get_max_size() const;
    std::shared_ptr<Director> get_director() const;
    const std::vector<std::shared_ptr<Actor>>& get_actors() const;

private:
    std::string name_;
    int max_size_;
    std::vector<std::shared_ptr<Actor>> actors_;
    std::shared_ptr<Director> director_;
};
