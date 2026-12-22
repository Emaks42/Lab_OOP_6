#include "../include/tables.h"

struct SessionTablePseudoIterator::Impl {
    std::set<Session>::iterator it;
};

SessionTablePseudoIterator::SessionTablePseudoIterator(std::set<Session>::iterator&& it) {
    data->it = it;
}

const Record& SessionTablePseudoIterator::operator*() const {
    return SessionRecord(*(data->it));
}

TablePseudoIterator& SessionTablePseudoIterator::operator++() {
    ++data->it;
    return *this;
}

bool SessionTablePseudoIterator::operator==(const TablePseudoIterator& other) {
    if (!dynamic_cast<const SessionTablePseudoIterator*>(&other)) {
        return false;
    }
    return data->it == (*dynamic_cast<const SessionTablePseudoIterator*>(&other)).data->it;
}

struct SessionTable::Impl {
    std::set<Session> data_ = {};
};

SessionTable::SessionTable(const SessionTable& other) {
    data->data_ = {};
    for (auto i = other.data->data_.begin(); i != other.data->data_.end(); ++i) {
        data->data_.insert(*i);
    }
}

SessionTable::SessionTable(SessionTable&& other) noexcept {
    data = std::move(other.data);
}

SessionTable& SessionTable::operator=(SessionTable other) {
    if (other.data == data) {
        return *this;
    }
    swap(other);
    return *this;
}

void SessionTable::swap(SessionTable& other) {
    std::swap(data->data_, other.data->data_);
}

TablePseudoIterator& SessionTable::find_record(const Record& r) {
    if (!dynamic_cast<const SessionRecord*>(&r)) {
        return (*this).end();
    }
    if (r.get_data().expired()) {
        return (*this).end();
    }
    auto data__ = std::static_pointer_cast<Session>(r.get_data().lock());
    auto result = SessionTablePseudoIterator(std::move(data->data_.find(*data__)));
    return result;
}

bool SessionTable::add_record(const Record& r) {
    if (!dynamic_cast<const SessionRecord*>(&r)) {
        return false;
    }
    if (r.get_data().expired()) {
        return false;
    }
    auto data__ = std::static_pointer_cast<Session>(r.get_data().lock());
    return (data->data_.insert(*data__)).second;
}

bool SessionTable::edit_record(const Record& old, const Record& new_) {
    if (!dynamic_cast<const SessionRecord*>(&new_)) {
        return false;
    }
    if (new_.get_data().expired()) {
        return false;
    }
    if (!dynamic_cast<const SessionRecord*>(&old)) {
        return false;
    }
    if (old.get_data().expired()) {
        return false;
    }
    auto data_o = std::static_pointer_cast<Session>(old.get_data().lock());
    auto res = data->data_.find(*data_o);
    if (res == data->data_.end()) {
        return false;
    }
    return remove_record(old) && add_record(new_);
}

bool SessionTable::remove_record(const Record& r) {
    if (!dynamic_cast<const SessionRecord*>(&r)) {
        return false;
    }
    if (r.get_data().expired()) {
        return false;
    }
    auto data__ = std::static_pointer_cast<Session>(r.get_data().lock());
    return data->data_.erase(*data__);
}

struct VisitTablePseudoIterator::Impl {
    std::vector<Visit>::iterator it;
};

VisitTablePseudoIterator::VisitTablePseudoIterator(std::vector<Visit>::iterator&& it) {
    data->it = it;
}

const Record& VisitTablePseudoIterator::operator*() const {
    return VisitRecord(*(data->it));
}

TablePseudoIterator& VisitTablePseudoIterator::operator++() {
    ++data->it;
    return *this;
}

bool VisitTablePseudoIterator::operator==(const TablePseudoIterator& other) {
    if (!dynamic_cast<const VisitTablePseudoIterator*>(&other)) {
        return false;
    }
    return data->it == (*dynamic_cast<const VisitTablePseudoIterator*>(&other)).data->it;
}

struct VisitTable::Impl {
    std::vector<Visit> data_ = {};
};

VisitTable::VisitTable(const VisitTable& other) {
    data->data_ = {};
    for (auto i = other.data->data_.begin(); i != other.data->data_.end(); ++i) {
        data->data_.push_back(*i);
    }
}

VisitTable::VisitTable(VisitTable&& other) noexcept {
    data = std::move(other.data);
}

VisitTable& VisitTable::operator=(VisitTable other) {
    if (other.data == data) {
        return *this;
    }
    swap(other);
    return *this;
}

void VisitTable::swap(VisitTable& other) {
    std::swap(data->data_, other.data->data_);
}

TablePseudoIterator& VisitTable::find_record(const Record& r) {
    if (!dynamic_cast<const VisitRecord*>(&r)) {
        return (*this).end();
    }
    if (r.get_data().expired()) {
        return (*this).end();
    }
    auto data__ = std::static_pointer_cast<Visit>(r.get_data().lock());
    auto i = data->data_.begin();
    for (; i != data->data_.end(); ++i) {
        if (*i == *data__) {
            break;
        }
    }
    auto result = VisitTablePseudoIterator(std::move(i));
    return result;
}

bool VisitTable::add_record(const Record& r) {
    if (!dynamic_cast<const VisitRecord*>(&r)) {
        return false;
    }
    if (r.get_data().expired()) {
        return false;
    }
    auto data__ = std::static_pointer_cast<Visit>(r.get_data().lock());
    data->data_.push_back(*data__);
    return true;
}

bool VisitTable::edit_record(const Record& old, const Record& new_) {
    if (!dynamic_cast<const VisitRecord*>(&new_)) {
        return false;
    }
    if (new_.get_data().expired()) {
        return false;
    }
    auto res = (*this).find_record(old);
    if (res == (*this).end()) {
        return false;
    }
    return remove_record(old) && add_record(new_);
}

bool VisitTable::remove_record(const Record& r) {
    if (!dynamic_cast<const VisitRecord*>(&r)) {
        return false;
    }
    if (r.get_data().expired()) {
        return false;
    }
    auto data__ = std::static_pointer_cast<Visit>(r.get_data().lock());
    auto i = data->data_.begin();
    for (; i != data->data_.end(); ++i) {
        if (*i == *data__) {
            data->data_.erase(i);
            return true;
        }
    }
    return false;
}

struct AbonementTablePseudoIterator::Impl {
    std::vector<std::shared_ptr<Abonement>>::iterator it;
};

AbonementTablePseudoIterator::AbonementTablePseudoIterator(std::vector<std::shared_ptr<Abonement>>::iterator&& it) {
    data->it = it;
}

const Record& AbonementTablePseudoIterator::operator*() const {
    return AbonementRecord(*(*(data->it)));
}

TablePseudoIterator& AbonementTablePseudoIterator::operator++() {
    ++data->it;
    return *this;
}

bool AbonementTablePseudoIterator::operator==(const TablePseudoIterator& other) {
    if (!dynamic_cast<const AbonementTablePseudoIterator*>(&other)) {
        return false;
    }
    return data->it == (*dynamic_cast<const AbonementTablePseudoIterator*>(&other)).data->it;
}

struct AbonementTable::Impl {
    std::vector<std::shared_ptr<Abonement>> data_ = {};
};

AbonementTable::AbonementTable(const AbonementTable& other) {
    data->data_ = {};
    for (auto i = other.data->data_.begin(); i != other.data->data_.end(); ++i) {
        data->data_.push_back(*i);
    }
}

AbonementTable::AbonementTable(AbonementTable&& other) noexcept {
    data = std::move(other.data);
}

AbonementTable& AbonementTable::operator=(AbonementTable other) {
    if (other.data == data) {
        return *this;
    }
    swap(other);
    return *this;
}

void AbonementTable::swap(AbonementTable& other) {
    std::swap(data->data_, other.data->data_);
}

TablePseudoIterator& AbonementTable::find_record(const Record& r) {
    if (!dynamic_cast<const AbonementRecord*>(&r)) {
        return (*this).end();
    }
    if (r.get_data().expired()) {
        return (*this).end();
    }
    auto data__ = std::static_pointer_cast<Abonement>(r.get_data().lock());
    auto i = data->data_.begin();
    for (; i != data->data_.end(); ++i) {
        if (*(*i) == *data__) {
            break;
        }
    }
    auto result = AbonementTablePseudoIterator(std::move(i));
    return result;
}

bool AbonementTable::add_record(const Record& r) {
    if (!dynamic_cast<const AbonementRecord*>(&r)) {
        return false;
    }
    if (r.get_data().expired()) {
        return false;
    }
    auto data__ = std::static_pointer_cast<Abonement>(r.get_data().lock());
    data->data_.push_back(std::make_shared<Abonement>(*data__));
    return true;
}

bool AbonementTable::edit_record(const Record& old, const Record& new_) {
    if (!dynamic_cast<const AbonementRecord*>(&new_)) {
        return false;
    }
    if (new_.get_data().expired()) {
        return false;
    }
    auto res = (*this).find_record(old);
    if (res == (*this).end()) {
        return false;
    }
    return remove_record(old) && add_record(new_);
}

bool AbonementTable::remove_record(const Record& r) {
    if (!dynamic_cast<const AbonementRecord*>(&r)) {
        return false;
    }
    if (r.get_data().expired()) {
        return false;
    }
    auto data__ = std::static_pointer_cast<Abonement>(r.get_data().lock());
    auto i = data->data_.begin();
    for (; i != data->data_.end(); ++i) {
        if (*(*i) == *data__) {
            data->data_.erase(i);
            return true;
        }
    }
    return false;
}