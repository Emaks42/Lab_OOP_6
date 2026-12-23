#include "../include/table.h"
#include <vector>
#include <stdexcept>

struct TableSample::Impl {
    std::vector<std::shared_ptr<const Record>> data_;
};

const Record& TableSample::operator[](std::size_t pos) const {
    if (pos > data->data_.size()) {
        throw std::out_of_range("Out of bounds in TableSample");
    }
    return *data->data_[pos];
}

void TableSample::add(const Record& r) {
    data->data_.push_back(std::shared_ptr<const Record>(&r));
}
std::size_t TableSample::size() const {
    return data->data_.size();
}

TableSample::~TableSample() = default;

TableSample::TableSample(const TableSample& other) {
    data->data_ = other.data->data_;
}

TableSample::TableSample() {
    data->data_ = std::vector<std::shared_ptr<const Record>>();
}

TableSample::TableSample(TableSample&& other) {
    data = std::move(other.data);
}