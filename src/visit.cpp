#include "../include/visit.h"

struct Visit::Impl {
    DateTime time{1, 1, 1, 1, 1, 1};
    unsigned int price = 0;
    bool by_abonement = false;
};

Visit::Visit() {
    data = std::make_unique<Impl>();
}

Visit::Visit(const IDateTime& t, unsigned int price_, bool by_ab) {
    data = std::make_unique<Impl>();
    data->time = DateTime(t.year(), t.month(), t.day(), t.hour(), t.minute(), t.second());
    data->price = price_;
    data->by_abonement = by_ab;
}

Visit::Visit(const Visit& other) {
    data = std::make_unique<Impl>();
    if (other.data) {
        data->time = DateTime(other.data->time.year(), other.data->time.month(), other.data->time.day(),
                              other.data->time.hour(), other.data->time.minute(), other.data->time.second());
        data->price = other.data->price;
        data->by_abonement = other.data->by_abonement;
    }
}

Visit::Visit(Visit&& other) noexcept {
    data = std::move(other.data);
}

Visit& Visit::operator=(const Visit& other) {
    if (this == &other) {
        return *this;
    }
    if (!data) {
        data = std::make_unique<Impl>();
    }
    if (other.data) {
        data->time = DateTime(other.data->time.year(), other.data->time.month(), other.data->time.day(),
                              other.data->time.hour(), other.data->time.minute(), other.data->time.second());
        data->price = other.data->price;
        data->by_abonement = other.data->by_abonement;
    }
    return *this;
}

Visit& Visit::operator=(Visit&& other) noexcept {
    if (this != &other) {
        data = std::move(other.data);
    }
    return *this;
}

bool Visit::is_by_abonement() const {
    return data->by_abonement;
}

unsigned int Visit::price() const {
    return data->price;
}

const IDateTime& Visit::time() const {
    return data->time;
}

bool Visit::operator==(const Visit& other) const {
    return other.is_by_abonement() == (*this).is_by_abonement() &&
           other.time() == (*this).time() &&
           other.price() == (*this).price();
}

Visit::~Visit() = default;
