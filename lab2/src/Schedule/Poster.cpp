#include "Poster.hpp"

#include "TheatreException.hpp"

#include <utility>

Poster::Poster(std::string title, std::string season)
    : title_(std::move(title)), season_(std::move(season)) {
    if (title_.empty()) {
        throw TheatreException("Название афиши не может быть пустым");
    }
    if (season_.empty()) {
        throw TheatreException("Сезон афиши не может быть пустым");
    }
}

void Poster::add_entry(std::string text) {
    if (text.empty()) {
        throw TheatreException("Строка афиши не может быть пустой");
    }
    entries_.push_back(std::move(text));
}

void Poster::remove_entry(int index) {
    if (index < 0 || index >= static_cast<int>(entries_.size())) {
        throw TheatreException("Неверный индекс строки афиши");
    }
    entries_.erase(entries_.begin() + index);
}

void Poster::publish() {
    if (is_published_) {
        throw TheatreException("Афиша уже опубликована");
    }
    is_published_ = true;
}

void Poster::unpublish() {
    if (!is_published_) {
        throw TheatreException("Афиша ещё не опубликована");
    }
    is_published_ = false;
}

const std::string& Poster::get_title() const {
    return title_;
}

const std::string& Poster::get_season() const {
    return season_;
}

const std::vector<std::string>& Poster::get_entries() const {
    return entries_;
}

bool Poster::is_published() const {
    return is_published_;
}
