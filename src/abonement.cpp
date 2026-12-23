#include "../include/abonement.h"
#include <algorithm>

struct MonthAbonement::Impl {
    DateTime start_time{1, 1, 1, 1, 1, 1};
};

struct YearAbonement::Impl {
    DateTime start_time{1, 1, 1, 1, 1, 1};
};

namespace {
bool is_leap(unsigned int year) {
    return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}

unsigned int days_in_month(unsigned int year, unsigned int month) {
    static const unsigned int days[13] = {
        0, 31, 28, 31, 30, 31, 30,
        31, 31, 30, 31, 30, 31
    };
    if (month == 2 && is_leap(year)) {
        return 29;
    }
    return days[month];
}

DateTime add_months(const IDateTime& start, unsigned int months) {
    unsigned int total = (start.month() - 1) + months;
    unsigned int year = start.year() + total / 12;
    unsigned int month = total % 12 + 1;
    unsigned int day = std::min(start.day(), days_in_month(year, month));
    return DateTime(year, month, day, start.hour(), start.minute(), start.second());
}
}

MonthAbonement::MonthAbonement() {
    data = std::make_unique<Impl>();
}

YearAbonement::YearAbonement() {
    data = std::make_unique<Impl>();
}

MonthAbonement::MonthAbonement(const IDateTime& t) {
    data = std::make_unique<Impl>();
    data->start_time = DateTime(t.year(), t.month(), t.day(), t.hour(), t.minute(), t.second());
}

YearAbonement::YearAbonement(const IDateTime& t) {
    data = std::make_unique<Impl>();
    data->start_time = DateTime(t.year(), t.month(), t.day(), t.hour(), t.minute(), t.second());
}

bool YearAbonement::is_expried(const IDateTime& cur_time) const {
    DateTime end = add_months(data->start_time, 12);
    return !(cur_time < end);
}

bool MonthAbonement::is_expried(const IDateTime& cur_time) const {
    DateTime end = add_months(data->start_time, 1);
    return !(cur_time < end);
}

const IDateTime& YearAbonement::start_time() const {
    return data->start_time;
}

const IDateTime& MonthAbonement::start_time() const {
    return data->start_time;
}

bool MonthAbonement::operator==(const Abonement& other) const {
    if (!dynamic_cast<const MonthAbonement*>(&other)) {
        return false;
    }
    return other.start_time() == (*this).start_time();
}

bool YearAbonement::operator==(const Abonement& other) const {
    if (!dynamic_cast<const YearAbonement*>(&other)) {
        return false;
    }
    return other.start_time() == (*this).start_time();
}

std::shared_ptr<Abonement> MonthAbonement::clone() const {
    return std::make_shared<MonthAbonement>(start_time());
}

std::shared_ptr<Abonement> YearAbonement::clone() const {
    return std::make_shared<YearAbonement>(start_time());
}

MonthAbonement::~MonthAbonement() = default;
YearAbonement::~YearAbonement() = default;
