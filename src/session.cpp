#include "../include/session.h"
#include <stdexcept>

struct Session::Impl {
    DateTime start_time = {1,1,1,1,1,1};
    unsigned int price = 0;
    std::size_t visited_times = 0;
    bool abonement_allowed = false;
};

Session::Session(const IDateTime& s, unsigned int price_, bool al_ab) {
    data = std::make_unique<Impl>();
    data->start_time = {s.year(), s.month(), s.day(), s.hour(), s.minute(), s.second()};
    data->price = price_;
    data->abonement_allowed = al_ab;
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
    return (*this).time() == other.time() && (*this).allowed_abonement() == other.allowed_abonement() && (*this).price() == other.price() && (*this).visit_times() == other.visit_times(); 
}

bool Session::operator<(const Session& other) const {
    if (!((*this).time() == other.time())) {
        return (*this).time() < other.time();
    }
    return (*this).price() < other.price();
}

Session::Session(const Session& other) {
    if ((*this).data != other.data) {
        return;
    }
    data = std::make_unique<Impl>();
    data->start_time = *static_cast<IDateTime*>(&other.data->start_time);
    data->price = other.data->price;
    data->abonement_allowed = other.data->abonement_allowed;
    data->visited_times = other.data->visited_times;
}

Session::~Session() = default;
