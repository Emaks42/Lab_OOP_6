#include "../include/table.h"
#include <vector>
#include <stdexcept>

struct TableSample::Impl {
    std::vector<std::shared_ptr<Record>> data_;
};

const Record& TableSample::operator[](std::size_t pos) const {
    if (pos > data->data_.size()) {
        throw std::out_of_range("Out of bounds in TableSample");
    }
    return *data->data_[pos];
}

void TableSample::add(const Record& r) {
    data->data_.push_back(std::make_shared<Record>(r));
}
std::size_t TableSample::size() const {
    return data->data_.size();
}

TableSample TableSelector::select_by(const Table& t, const Criterion& c) {
    TableSample s;
    for (auto i = t.begin(); !(i == t.end()); ++i) {
        if (c.check_record(*i)) {
            s.add(*i);
        }
    }
}
std::size_t TableSelector::count_by(const Table& t, const Criterion& c) {
    std::size_t count = 0;
    for (auto i = t.begin(); !(i == t.end()); ++i) {
        count += (int)(c.check_record(*i));
    }
}

void TableCleaner::remove_by(Table& t, const Criterion& c) {
    for (auto i = t.begin(); !(i == t.end()); ++i) {
        if (c.check_record(*i)) {
            t.remove_record(*i);
        }
    }
}