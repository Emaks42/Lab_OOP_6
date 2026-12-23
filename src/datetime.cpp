#include "../include/datetime.h"
#include <stdexcept>

struct DateTime::Impl {
    unsigned int y = 0, m = 1, d = 1;
    unsigned int h = 0, m_ = 0, s = 0;
};

DateTime::DateTime(unsigned int year, unsigned int month, unsigned int day, unsigned int hour,
                   unsigned int minute, unsigned int second) {
    if (year < 1 || year > 9999) {
        throw std::invalid_argument("Year must be in range [1, 9999]");
    }
    if (month < 1 || month > 12) {
        throw std::invalid_argument("Month must be in range [1, 12]");
    }

    static const unsigned int days_per_month[13] = {
        0,  31, 28, 31, 30, 31, 30,
        31, 31, 30, 31, 30, 31
    };

    unsigned int maxDay = days_per_month[month];

    const bool is_visoc_year = (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);

    if (month == 2 && is_visoc_year) {
        maxDay = 29;
    }

    if (day < 1 || day > maxDay) {
        throw std::invalid_argument("Day is invalid for the given month and year");
    }

    if (hour > 23) {
        throw std::invalid_argument("Hour must be in range [0, 23]");
    }

    if (minute > 59) {
        throw std::invalid_argument("Minute must be in range [0, 59]");
    }

    if (second > 59) {
        throw std::invalid_argument("Second must be in range [0, 59]");
    }
    data = std::make_unique<Impl>();
    data->d = day;
    data->h = hour;
    data->m = month;
    data->m_ = minute;
    data->s = second;
    data->y = year;
}

DateTime::DateTime(const IDateTime& other) {
    data->d = other.day();
    data->h = other.hour();
    data->m = other.month();
    data->m_ = other.minute();
    data->s = other.second();
    data->y = other.year();
}

DateTime& DateTime::operator=(const IDateTime& other) {
    data->d = other.day();
    data->h = other.hour();
    data->m = other.month();
    data->m_ = other.minute();
    data->s = other.second();
    data->y = other.year();
    return *this;
}

bool DateTime::operator<(const IDateTime& other) const {
    if (data->y < other.year()) {
         return true;
    }
    if (data->m < other.month()) {
         return true;
    }
    if (data->d < other.day()) {
         return true;
    }
    if (data->h < other.hour()) {
         return true;
    }
    if (data->m_ < other.minute()) {
         return true;
    }
    if (data->s < other.second()) {
         return true;
    }
    return false;
}

bool DateTime::operator>(const IDateTime& other) const {
    if (data->y > other.year()) {
         return true;
    }
    if (data->m > other.month()) {
         return true;
    }
    if (data->d > other.day()) {
         return true;
    }
    if (data->h > other.hour()) {
         return true;
    }
    if (data->m_ > other.minute()) {
         return true;
    }
    if (data->s > other.second()) {
         return true;
    }
    return false;
}
bool DateTime::operator==(const IDateTime& other) const {
    return !(*this < other) && !(*this > other);
}
unsigned int DateTime::year() const {
    return data->y;
}
unsigned int DateTime::month() const {
    return data->m;
}
unsigned int DateTime::day() const {
    return data->d;
}
unsigned int DateTime::hour() const {
    return data->h;
}
unsigned int DateTime::minute() const {
    return data->m_;
}
unsigned int DateTime::second() const {
    return data->s;
}

DateTime::~DateTime() = default;
DateTime::DateTime(DateTime&&) noexcept = default;
DateTime& DateTime::operator=(DateTime&&) noexcept = default;