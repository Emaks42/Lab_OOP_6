#include "../include/session.h"
#include <stdexcept>

struct Session::Impl {
    DateTime start_time = {1, 1, 1, 1, 1, 1};
    unsigned int price = 0;
    std::size_t visited_times = 0;
    bool abonement_allowed = false;
};

Session::Session() {
    data = std::make_unique<Impl>();
}

Session::Session(const IDateTime& s, unsigned int price_, bool al_ab) {
    data = std::make_unique<Impl>();
    data->start_time = DateTime(s.year(), s.month(), s.day(), s.hour(), s.minute(), s.second());
    data->price = price_;
    data->abonement_allowed = al_ab;
}

Session::Session(const Session& other) {
    data = std::make_unique<Impl>();
    if (other.data) {
        data->start_time = DateTime(other.data->start_time.year(), other.data->start_time.month(), other.data->start_time.day(),
                                    other.data->start_time.hour(), other.data->start_time.minute(), other.data->start_time.second());
        data->price = other.data->price;
        data->abonement_allowed = other.data->abonement_allowed;
        data->visited_times = other.data->visited_times;
    }
}

Session& Session::operator=(const Session& other) {
    if (this == &other) {
        return *this;
    }
    if (!data) {
        data = std::make_unique<Impl>();
    }
    if (other.data) {
        data->start_time = DateTime(other.data->start_time.year(), other.data->start_time.month(), other.data->start_time.day(),
                                    other.data->start_time.hour(), other.data->start_time.minute(), other.data->start_time.second());
        data->price = other.data->price;
        data->abonement_allowed = other.data->abonement_allowed;
        data->visited_times = other.data->visited_times;
    }
    return *this;
}

Visit Session::add_visit(const Abonement* a) {
    if (!a) {
        ++data->visited_times;
        Visit v = Visit(data->start_time, data->price, false);
        return v;
    }
    if (!(a->is_expried(data->start_time))) {
        ++data->visited_times;
        return Visit(data->start_time, data->price, true);
    }
    throw std::invalid_argument("Incorrect Abonement");
}

unsigned int Session::price() const {
    return data->price;
}

const IDateTime& Session::time() const {
    return data->start_time;
}

std::size_t Session::visit_times() const {
    return data->visited_times;
}

bool Session::allowed_abonement() const {
    return data->abonement_allowed;
}

bool Session::operator==(const Session& other) const {
    return (*this).time() == other.time() &&
           (*this).allowed_abonement() == other.allowed_abonement() &&
           (*this).price() == other.price() &&
           (*this).visit_times() == other.visit_times();
}

bool Session::operator<(const Session& other) const {
    if (!((*this).time() == other.time())) {
        return (*this).time() < other.time();
    }
    if ((*this).price() != other.price()) {
        return (*this).price() < other.price();
    }
    if ((*this).allowed_abonement() != other.allowed_abonement()) {
        return (*this).allowed_abonement() < other.allowed_abonement();
    }
    return (*this).visit_times() < other.visit_times();
}

Session::~Session() = default;
Session::Session(Session&&) noexcept = default;
Session& Session::operator=(Session&&) noexcept = default;
