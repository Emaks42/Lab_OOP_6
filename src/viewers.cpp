#include "../include/viewers.h"

std::ostream& operator<<(std::ostream& out, const Session& t) {
    out << "Session: " << "price: " << t.price() << " visits count: " << t.visit_times() << t.allowed_abonement() ? "Allowed abonement " : "Not allowed abonement ";
    out << "Start time" << t.time();
    return out;
}

std::ostream& operator<<(std::ostream& out, const MonthAbonement& t) {
    out << "Month abonement: " << t.start_time();
    return out;
}

std::ostream& operator<<(std::ostream& out, const YearAbonement& t) {
    out << "Year abonement: " << t.start_time();
    return out;
}

std::ostream& operator<<(std::ostream& out, const Visit& t) {
    out << "Visit: " << "price: " << t.price() << " time: " << t.time();
    return out;
}

std::ostream& operator<<(std::ostream& out, const IDateTime& t) {
    out << t.day() << "." << t.month() << "." << t.year() << " " << t.hour() << ":" << t.minute() << ":" << t.second();
}

std::ostream& operator<<(std::ostream& out, const Table& t);