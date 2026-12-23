#include "../include/abonement.h"

struct MonthAbonement::Impl {
    DateTime start_time{1,1,1,1,1,1};
};

struct YearAbonement::Impl {
    DateTime start_time{1,1,1,1,1,1};
};

MonthAbonement::MonthAbonement(const IDateTime& t) {
    data = std::make_unique<Impl>();
    data->start_time = {t.year(), t.month(), t.day(), t.hour(), t.minute(), t.second()};
}

YearAbonement::YearAbonement(const IDateTime& t) {
    data = std::make_unique<Impl>();
    data->start_time = {t.year(), t.month(), t.day(), t.hour(), t.minute(), t.second()};
}

bool YearAbonement::is_expried(const IDateTime& cur_time) const {
    if (data->start_time < cur_time) {
        return false;
    }
    if (data->start_time == cur_time) {
        return true;
    }
    if (cur_time.year() - data->start_time.year() > 1) {
        return false;
    }
    if (cur_time.year() - data->start_time.year() < 1) {
        return true;
    }
    if (cur_time.month() - data->start_time.month() > 0) {
        return false;
    }
    if (cur_time.day() - data->start_time.day() > 0) {
        return false;
    }
    if (cur_time.hour() - data->start_time.hour() > 0) {
        return false;
    }
    if (cur_time.minute() - data->start_time.minute() > 0) {
        return false;
    }
    if (cur_time.second() - data->start_time.second() > 0) {
        return false;
    }
    return true;
}

bool MonthAbonement::is_expried(const IDateTime& cur_time) const {
    if (data->start_time < cur_time) {
        return false;
    }
    if (data->start_time == cur_time) {
        return true;
    }
    if (cur_time.year() - data->start_time.year() > 0) {
        return false;
    }
    if (cur_time.month() - data->start_time.month() > 1) {
        return false;
    }
    if (cur_time.month() - data->start_time.month() < 1) {
        return true;
    }
    if (cur_time.day() - data->start_time.day() > 0) {
        return false;
    }
    if (cur_time.hour() - data->start_time.hour() > 0) {
        return false;
    }
    if (cur_time.minute() - data->start_time.minute() > 0) {
        return false;
    }
    if (cur_time.second() - data->start_time.second() > 0) {
        return false;
    }
    return true;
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

MonthAbonement::~MonthAbonement() = default;
YearAbonement::~YearAbonement() = default;