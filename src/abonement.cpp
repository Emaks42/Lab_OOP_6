#include "../include/abonement.h"

struct MonthAbonement::Impl {
    IDateTime& start_time;
};

struct YearAbonement::Impl {
    IDateTime& start_time;
};

MonthAbonement::MonthAbonement(const IDateTime& time) {
    data->start_time = time;
}

YearAbonement::YearAbonement(const IDateTime& time) {
    data->start_time = time;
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
}

bool YearAbonement::is_expried(const IDateTime& cur_time) const {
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