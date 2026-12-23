#include "../include/table.h"
#include <vector>
#include <stdexcept>
#include <utility>

struct TableSample::Impl {
    std::vector<std::shared_ptr<Record>> data_;
};

const Record& TableSample::operator[](std::size_t pos) const {
    if (pos >= data->data_.size()) {
        throw std::out_of_range("Out of bounds in TableSample");
    }
    return *data->data_[pos];
}

void TableSample::add(const Record& r) {
    auto copy = r.clone();
    if (copy) {
        data->data_.push_back(std::move(copy));
    }
}

std::size_t TableSample::size() const {
    return data->data_.size();
}

TableSample::TableSample() {
    data = std::make_unique<Impl>();
}

TableSample::TableSample(const TableSample& other) {
    data = std::make_unique<Impl>();
    if (other.data) {
        data->data_ = other.data->data_;
    }
}

TableSample::TableSample(TableSample&& other) {
    data = std::move(other.data);
}

TableSample::~TableSample() = default;
