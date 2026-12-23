#include "../include/tables.h"
#include <utility>

struct SessionTablePseudoIterator::Impl {
    std::set<Session>::iterator it;
    mutable std::shared_ptr<Record> current;
};

SessionTablePseudoIterator::SessionTablePseudoIterator(std::set<Session>::iterator&& it) {
    data = std::make_unique<Impl>();
    data->it = it;
}

SessionTablePseudoIterator::~SessionTablePseudoIterator() = default;

const Record& SessionTablePseudoIterator::operator*() const {
    if (!data->current) {
        data->current = std::make_shared<SessionRecord>(*data->it);
    }
    return *data->current;
}

TablePseudoIterator& SessionTablePseudoIterator::operator++() {
    ++data->it;
    data->current.reset();
    return *this;
}

bool SessionTablePseudoIterator::operator==(const TablePseudoIterator& other) const {
    auto* o = dynamic_cast<const SessionTablePseudoIterator*>(&other);
    if (!o) {
        return false;
    }
    return data->it == o->data->it;
}

struct SessionTable::Impl {
    std::set<Session> data_ = {};
    mutable std::vector<std::unique_ptr<TablePseudoIterator>> iterators;
};

SessionTable::SessionTable() {
    data = std::make_unique<Impl>();
}

SessionTable::SessionTable(const SessionTable& other) {
    data = std::make_unique<Impl>();
    if (other.data) {
        data->data_ = other.data->data_;
    }
}

SessionTable::SessionTable(SessionTable&& other) noexcept {
    data = std::move(other.data);
}

SessionTable& SessionTable::operator=(SessionTable other) {
    std::swap(data, other.data);
    return *this;
}

void SessionTable::swap(SessionTable& other) {
    std::swap(data, other.data);
}

TablePseudoIterator& SessionTable::find_record(const Record& r) {
    if (!dynamic_cast<const SessionRecord*>(&r)) {
        return this->end();
    }
    auto* s = static_cast<Session*>(r.get_data());
    if (!s) {
        return this->end();
    }
    auto it = data->data_.find(*s);
    auto iter = std::make_unique<SessionTablePseudoIterator>(std::move(it));
    auto* raw = iter.get();
    data->iterators.push_back(std::move(iter));
    return *raw;
}

bool SessionTable::add_record(const Record& r) {
    if (!dynamic_cast<const SessionRecord*>(&r)) {
        return false;
    }
    auto* s = static_cast<Session*>(r.get_data());
    if (!s) {
        return false;
    }
    return data->data_.insert(*s).second;
}

bool SessionTable::edit_record(const Record& old, const Record& new_) {
    if (!dynamic_cast<const SessionRecord*>(&new_)) {
        return false;
    }
    if (!dynamic_cast<const SessionRecord*>(&old)) {
        return false;
    }
    auto* old_s = static_cast<Session*>(old.get_data());
    if (!old_s) {
        return false;
    }
    if (data->data_.find(*old_s) == data->data_.end()) {
        return false;
    }
    return remove_record(old) && add_record(new_);
}

bool SessionTable::remove_record(const Record& r) {
    if (!dynamic_cast<const SessionRecord*>(&r)) {
        return false;
    }
    auto* s = static_cast<Session*>(r.get_data());
    if (!s) {
        return false;
    }
    return data->data_.erase(*s) > 0;
}

std::size_t SessionTable::size() const {
    return data->data_.size();
}

TablePseudoIterator& SessionTable::begin() const {
    auto iter = std::make_unique<SessionTablePseudoIterator>(data->data_.begin());
    auto* raw = iter.get();
    data->iterators.push_back(std::move(iter));
    return *raw;
}

TablePseudoIterator& SessionTable::end() const {
    auto iter = std::make_unique<SessionTablePseudoIterator>(data->data_.end());
    auto* raw = iter.get();
    data->iterators.push_back(std::move(iter));
    return *raw;
}

struct VisitTablePseudoIterator::Impl {
    std::vector<Visit>::iterator it;
    mutable std::shared_ptr<Record> current;
};

VisitTablePseudoIterator::VisitTablePseudoIterator(std::vector<Visit>::iterator&& it) {
    data = std::make_unique<Impl>();
    data->it = it;
}

VisitTablePseudoIterator::~VisitTablePseudoIterator() = default;

const Record& VisitTablePseudoIterator::operator*() const {
    if (!data->current) {
        data->current = std::make_shared<VisitRecord>(*data->it);
    }
    return *data->current;
}

TablePseudoIterator& VisitTablePseudoIterator::operator++() {
    ++data->it;
    data->current.reset();
    return *this;
}

bool VisitTablePseudoIterator::operator==(const TablePseudoIterator& other) const {
    auto* o = dynamic_cast<const VisitTablePseudoIterator*>(&other);
    if (!o) {
        return false;
    }
    return data->it == o->data->it;
}

struct VisitTable::Impl {
    std::vector<Visit> data_ = {};
    mutable std::vector<std::unique_ptr<TablePseudoIterator>> iterators;
};

VisitTable::VisitTable() {
    data = std::make_unique<Impl>();
}

VisitTable::VisitTable(const VisitTable& other) {
    data = std::make_unique<Impl>();
    if (other.data) {
        data->data_ = other.data->data_;
    }
}

VisitTable::VisitTable(VisitTable&& other) noexcept {
    data = std::move(other.data);
}

VisitTable& VisitTable::operator=(VisitTable other) {
    std::swap(data, other.data);
    return *this;
}

void VisitTable::swap(VisitTable& other) {
    std::swap(data, other.data);
}

TablePseudoIterator& VisitTable::find_record(const Record& r) {
    if (!dynamic_cast<const VisitRecord*>(&r)) {
        return this->end();
    }
    auto* v = static_cast<Visit*>(r.get_data());
    if (!v) {
        return this->end();
    }
    auto it = data->data_.begin();
    for (; it != data->data_.end(); ++it) {
        if (*it == *v) {
            break;
        }
    }
    auto iter = std::make_unique<VisitTablePseudoIterator>(std::move(it));
    auto* raw = iter.get();
    data->iterators.push_back(std::move(iter));
    return *raw;
}

bool VisitTable::add_record(const Record& r) {
    if (!dynamic_cast<const VisitRecord*>(&r)) {
        return false;
    }
    auto* v = static_cast<Visit*>(r.get_data());
    if (!v) {
        return false;
    }
    data->data_.push_back(*v);
    return true;
}

bool VisitTable::edit_record(const Record& old, const Record& new_) {
    if (!dynamic_cast<const VisitRecord*>(&new_)) {
        return false;
    }
    if (!dynamic_cast<const VisitRecord*>(&old)) {
        return false;
    }
    if (find_record(old) == end()) {
        return false;
    }
    return remove_record(old) && add_record(new_);
}

bool VisitTable::remove_record(const Record& r) {
    if (!dynamic_cast<const VisitRecord*>(&r)) {
        return false;
    }
    auto* v = static_cast<Visit*>(r.get_data());
    if (!v) {
        return false;
    }
    auto it = data->data_.begin();
    for (; it != data->data_.end(); ++it) {
        if (*it == *v) {
            data->data_.erase(it);
            return true;
        }
    }
    return false;
}

std::size_t VisitTable::size() const {
    return data->data_.size();
}

TablePseudoIterator& VisitTable::begin() const {
    auto iter = std::make_unique<VisitTablePseudoIterator>(data->data_.begin());
    auto* raw = iter.get();
    data->iterators.push_back(std::move(iter));
    return *raw;
}

TablePseudoIterator& VisitTable::end() const {
    auto iter = std::make_unique<VisitTablePseudoIterator>(data->data_.end());
    auto* raw = iter.get();
    data->iterators.push_back(std::move(iter));
    return *raw;
}

struct AbonementTablePseudoIterator::Impl {
    std::vector<std::shared_ptr<Abonement>>::iterator it;
    mutable std::shared_ptr<Record> current;
};

AbonementTablePseudoIterator::AbonementTablePseudoIterator(std::vector<std::shared_ptr<Abonement>>::iterator&& it) {
    data = std::make_unique<Impl>();
    data->it = it;
}

AbonementTablePseudoIterator::~AbonementTablePseudoIterator() = default;

const Record& AbonementTablePseudoIterator::operator*() const {
    if (!data->current) {
        data->current = std::make_shared<AbonementRecord>(**data->it);
    }
    return *data->current;
}

TablePseudoIterator& AbonementTablePseudoIterator::operator++() {
    ++data->it;
    data->current.reset();
    return *this;
}

bool AbonementTablePseudoIterator::operator==(const TablePseudoIterator& other) const {
    auto* o = dynamic_cast<const AbonementTablePseudoIterator*>(&other);
    if (!o) {
        return false;
    }
    return data->it == o->data->it;
}

struct AbonementTable::Impl {
    std::vector<std::shared_ptr<Abonement>> data_ = {};
    mutable std::vector<std::unique_ptr<TablePseudoIterator>> iterators;
};

AbonementTable::AbonementTable() {
    data = std::make_unique<Impl>();
}

AbonementTable::AbonementTable(const AbonementTable& other) {
    data = std::make_unique<Impl>();
    if (other.data) {
        data->data_ = other.data->data_;
    }
}

AbonementTable::AbonementTable(AbonementTable&& other) noexcept {
    data = std::move(other.data);
}

AbonementTable& AbonementTable::operator=(AbonementTable other) {
    std::swap(data, other.data);
    return *this;
}

void AbonementTable::swap(AbonementTable& other) {
    std::swap(data, other.data);
}

TablePseudoIterator& AbonementTable::find_record(const Record& r) {
    if (!dynamic_cast<const AbonementRecord*>(&r)) {
        return this->end();
    }
    auto* a = static_cast<Abonement*>(r.get_data());
    if (!a) {
        return this->end();
    }
    auto it = data->data_.begin();
    for (; it != data->data_.end(); ++it) {
        if (*(*it) == *a) {
            break;
        }
    }
    auto iter = std::make_unique<AbonementTablePseudoIterator>(std::move(it));
    auto* raw = iter.get();
    data->iterators.push_back(std::move(iter));
    return *raw;
}

bool AbonementTable::add_record(const Record& r) {
    if (!dynamic_cast<const AbonementRecord*>(&r)) {
        return false;
    }
    auto* a = static_cast<Abonement*>(r.get_data());
    if (!a) {
        return false;
    }
    auto copy = a->clone();
    if (!copy) {
        return false;
    }
    data->data_.push_back(std::move(copy));
    return true;
}

bool AbonementTable::edit_record(const Record& old, const Record& new_) {
    if (!dynamic_cast<const AbonementRecord*>(&new_)) {
        return false;
    }
    if (!dynamic_cast<const AbonementRecord*>(&old)) {
        return false;
    }
    if (find_record(old) == end()) {
        return false;
    }
    return remove_record(old) && add_record(new_);
}

bool AbonementTable::remove_record(const Record& r) {
    if (!dynamic_cast<const AbonementRecord*>(&r)) {
        return false;
    }
    auto* a = static_cast<Abonement*>(r.get_data());
    if (!a) {
        return false;
    }
    auto it = data->data_.begin();
    for (; it != data->data_.end(); ++it) {
        if (*(*it) == *a) {
            data->data_.erase(it);
            return true;
        }
    }
    return false;
}

std::size_t AbonementTable::size() const {
    return data->data_.size();
}

TablePseudoIterator& AbonementTable::begin() const {
    auto iter = std::make_unique<AbonementTablePseudoIterator>(data->data_.begin());
    auto* raw = iter.get();
    data->iterators.push_back(std::move(iter));
    return *raw;
}

TablePseudoIterator& AbonementTable::end() const {
    auto iter = std::make_unique<AbonementTablePseudoIterator>(data->data_.end());
    auto* raw = iter.get();
    data->iterators.push_back(std::move(iter));
    return *raw;
}

VisitTable::~VisitTable() = default;
AbonementTable::~AbonementTable() = default;
SessionTable::~SessionTable() = default;

TableSample AbonementTableSelector::select_by(const Table& t, const Criterion& c) {
    TableSample s;
    auto& it = t.begin();
    auto& e = t.end();
    for (; !(it == e); ++it) {
        const Record& r = *it;
        if (c.check_record(r)) {
            s.add(r);
        }
    }
    return s;
}

std::size_t AbonementTableSelector::count_by(const Table& t, const Criterion& c) {
    std::size_t count = 0;
    auto& it = t.begin();
    auto& e = t.end();
    for (; !(it == e); ++it) {
        if (c.check_record(*it)) {
            ++count;
        }
    }
    return count;
}

void AbonementTableCleaner::remove_by(Table& t, const Criterion& c) {
    TableSample s;
    auto& it = t.begin();
    auto& e = t.end();
    for (; !(it == e); ++it) {
        const Record& r = *it;
        if (c.check_record(r)) {
            s.add(r);
        }
    }
    for (std::size_t i = 0; i < s.size(); ++i) {
        t.remove_record(s[i]);
    }
}

TableSample VisitTableSelector::select_by(const Table& t, const Criterion& c) {
    TableSample s;
    auto& it = t.begin();
    auto& e = t.end();
    for (; !(it == e); ++it) {
        const Record& r = *it;
        if (c.check_record(r)) {
            s.add(r);
        }
    }
    return s;
}

std::size_t VisitTableSelector::count_by(const Table& t, const Criterion& c) {
    std::size_t count = 0;
    auto& it = t.begin();
    auto& e = t.end();
    for (; !(it == e); ++it) {
        if (c.check_record(*it)) {
            ++count;
        }
    }
    return count;
}

void VisitTableCleaner::remove_by(Table& t, const Criterion& c) {
    TableSample s;
    auto& it = t.begin();
    auto& e = t.end();
    for (; !(it == e); ++it) {
        const Record& r = *it;
        if (c.check_record(r)) {
            s.add(r);
        }
    }
    for (std::size_t i = 0; i < s.size(); ++i) {
        t.remove_record(s[i]);
    }
}

TableSample SessionTableSelector::select_by(const Table& t, const Criterion& c) {
    TableSample s;
    auto& it = t.begin();
    auto& e = t.end();
    for (; !(it == e); ++it) {
        const Record& r = *it;
        if (c.check_record(r)) {
            s.add(r);
        }
    }
    return s;
}

std::size_t SessionTableSelector::count_by(const Table& t, const Criterion& c) {
    std::size_t count = 0;
    auto& it = t.begin();
    auto& e = t.end();
    for (; !(it == e); ++it) {
        if (c.check_record(*it)) {
            ++count;
        }
    }
    return count;
}

void SessionTableCleaner::remove_by(Table& t, const Criterion& c) {
    TableSample s;
    auto& it = t.begin();
    auto& e = t.end();
    for (; !(it == e); ++it) {
        const Record& r = *it;
        if (c.check_record(r)) {
            s.add(r);
        }
    }
    for (std::size_t i = 0; i < s.size(); ++i) {
        t.remove_record(s[i]);
    }
}

unsigned int SessionTableAggregator::sum(const Table& t) {
    unsigned int res = 0;
    auto& it = t.begin();
    auto& e = t.end();
    for (; !(it == e); ++it) {
        const Record& r = *it;
        const Session* s = static_cast<const Session*>(r.get_data());
        if (s) {
            res += s->price();
        }
    }
    return res;
}

unsigned int SessionTableAggregator::mean(const Table& t) {
    if (t.size() == 0) {
        return 0;
    }
    return sum(t) / t.size();
}

TableSample SessionTableAggregator::top_n(const Table& t, std::size_t n) {
    TableSample s;
    std::size_t total = t.size();
    std::size_t idx = 0;
    auto& it = t.begin();
    auto& e = t.end();
    for (; !(it == e); ++it, ++idx) {
        if (total <= n || idx >= total - n) {
            s.add(*it);
        }
    }
    return s;
}

unsigned int VisitTableAggregator::sum(const Table& t) {
    unsigned int res = 0;
    auto& it = t.begin();
    auto& e = t.end();
    for (; !(it == e); ++it) {
        const Record& r = *it;
        const Visit* v = static_cast<const Visit*>(r.get_data());
        if (v) {
            res += v->price();
        }
    }
    return res;
}

unsigned int VisitTableAggregator::mean(const Table& t) {
    if (t.size() == 0) {
        return 0;
    }
    return sum(t) / t.size();
}

TableSample VisitTableAggregator::top_n(const Table& t, std::size_t n) {
    TableSample s;
    if (n == 0) {
        return s;
    }
    if (t.size() <= n) {
        auto& it = t.begin();
        auto& e = t.end();
        for (; !(it == e); ++it) {
            s.add(*it);
        }
        return s;
    }

    TableSample all;
    auto& it = t.begin();
    auto& e = t.end();
    for (; !(it == e); ++it) {
        all.add(*it);
    }

    std::vector<bool> used(all.size(), false);
    for (std::size_t k = 0; k < n; ++k) {
        std::size_t best = 0;
        bool found = false;
        unsigned int max_price = 0;
        for (std::size_t pos = 0; pos < all.size(); ++pos) {
            if (used[pos]) {
                continue;
            }
            const Visit* v = static_cast<const Visit*>(all[pos].get_data());
            if (!v) {
                continue;
            }
            if (!found || v->price() > max_price) {
                found = true;
                best = pos;
                max_price = v->price();
            }
        }
        if (!found) {
            break;
        }
        used[best] = true;
        s.add(all[best]);
    }
    return s;
}
