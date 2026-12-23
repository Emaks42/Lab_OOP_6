#include "../include/viewers.h"

std::ostream& operator<<(std::ostream& out, const IDateTime& t) {
    out << t.day() << "." << t.month() << "." << t.year() << " "
        << t.hour() << ":" << t.minute() << ":" << t.second();
    return out;
}

std::ostream& operator<<(std::ostream& out, const Session& t) {
    out << "Session: " << "price: " << t.price() << " visits count: " << t.visit_times()
        << " " << (t.allowed_abonement() ? "Allowed abonement " : "Not allowed abonement ")
        << "Start time " << t.time();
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

std::ostream& operator<<(std::ostream& out, const Table& t) {
    out << "Table(size=" << t.size() << ")";
    return out;
}

namespace {
void print_record(std::ostream& out, const Record& rec) {
    if (auto* sr = dynamic_cast<const SessionRecord*>(&rec)) {
        const Session* s = static_cast<const Session*>(sr->get_data());
        if (s) {
            out << *s;
        }
    } else if (auto* vr = dynamic_cast<const VisitRecord*>(&rec)) {
        const Visit* v = static_cast<const Visit*>(vr->get_data());
        if (v) {
            out << *v;
        }
    } else if (auto* ar = dynamic_cast<const AbonementRecord*>(&rec)) {
        const Abonement* a = static_cast<const Abonement*>(ar->get_data());
        if (auto* m = dynamic_cast<const MonthAbonement*>(a)) {
            out << *m;
        } else if (auto* y = dynamic_cast<const YearAbonement*>(a)) {
            out << *y;
        }
    }
    out << "\n";
}
}

TableViewer::TableViewer(std::ostream& out_) : out(out_) {}

void TableViewer::print(const Table& table) const {
    out << "Table (" << table.size() << " records):\n";
    auto& it = table.begin();
    auto& e = table.end();
    for (; !(it == e); ++it) {
        print_record(out, *it);
    }
}

TableSampleViewer::TableSampleViewer(std::ostream& out_) : out(out_) {}

void TableSampleViewer::print(const TableSample& sample) const {
    out << "Sample (" << sample.size() << " records):\n";
    for (std::size_t i = 0; i < sample.size(); ++i) {
        print_record(out, sample[i]);
    }
}
