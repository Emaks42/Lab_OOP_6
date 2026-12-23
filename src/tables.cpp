#include "../include/tables.h"

struct SessionTablePseudoIterator::Impl {
    std::set<Session>::iterator it;
};

SessionTablePseudoIterator::SessionTablePseudoIterator(std::set<Session>::iterator&& it) {
    data->it = it;
}

const Record& SessionTablePseudoIterator::operator*() const {
    SessionRecord r = SessionRecord(*(data->it));
    SessionRecord* r_ = &r;
    return *r_;
}

TablePseudoIterator& SessionTablePseudoIterator::operator++() {
    ++data->it;
    return *this;
}

bool SessionTablePseudoIterator::operator==(const TablePseudoIterator& other) const {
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
    auto data__ = reinterpret_cast<Session*>(r.get_data());
    auto result = SessionTablePseudoIterator(std::move(data->data_.find(*data__)));
    auto result_ = &result;
    return *result_;
}

bool SessionTable::add_record(const Record& r) {
    if (!dynamic_cast<const SessionRecord*>(&r)) {
        return false;
    }
    auto data__ = reinterpret_cast<Session*>(r.get_data());
    auto d = *data__;
    return (data->data_.insert(*data__)).second;
}

bool SessionTable::edit_record(const Record& old, const Record& new_) {
    if (!dynamic_cast<const SessionRecord*>(&new_)) {
        return false;
    }
    if (!dynamic_cast<const SessionRecord*>(&old)) {
        return false;
    }
    auto data_o = reinterpret_cast<Session*>(old.get_data());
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
    auto data__ = reinterpret_cast<Session*>(r.get_data());
    return data->data_.erase(*data__);
}

struct VisitTablePseudoIterator::Impl {
    std::vector<Visit>::iterator it;
};

VisitTablePseudoIterator::VisitTablePseudoIterator(std::vector<Visit>::iterator&& it) {
    data->it = it;
}

const Record& VisitTablePseudoIterator::operator*() const {
    VisitRecord r = VisitRecord(*(data->it));
    VisitRecord* r_ = &r;
    return *r_;
}

TablePseudoIterator& VisitTablePseudoIterator::operator++() {
    ++data->it;
    return *this;
}

bool VisitTablePseudoIterator::operator==(const TablePseudoIterator& other) const {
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
    auto data__ = reinterpret_cast<Visit*>(r.get_data());
    auto i = data->data_.begin();
    for (; i != data->data_.end(); ++i) {
        if (*i == *data__) {
            break;
        }
    }
    auto result = VisitTablePseudoIterator(std::move(i));
    auto result_ = &result;
    return *result_;
}

bool VisitTable::add_record(const Record& r) {
    if (!dynamic_cast<const VisitRecord*>(&r)) {
        return false;
    }
    auto data__ =reinterpret_cast<Visit*>(r.get_data());
    data->data_.push_back(*data__);
    return true;
}

bool VisitTable::edit_record(const Record& old, const Record& new_) {
    if (!dynamic_cast<const VisitRecord*>(&new_)) {
        return false;
    }
    if (*dynamic_cast<VisitTablePseudoIterator*>(&(*this).find_record(old)) == *dynamic_cast<VisitTablePseudoIterator*>(&(*this).end())) {
        return false;
    }
    return remove_record(old) && add_record(new_);
}

bool VisitTable::remove_record(const Record& r) {
    if (!dynamic_cast<const VisitRecord*>(&r)) {
        return false;
    }
    auto data__ = reinterpret_cast<Visit*>(r.get_data());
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
    AbonementRecord r = AbonementRecord(*(*(data->it)));
    AbonementRecord* r_ = &r;
    return *r_;
}

TablePseudoIterator& AbonementTablePseudoIterator::operator++() {
    ++data->it;
    return *this;
}

bool AbonementTablePseudoIterator::operator==(const TablePseudoIterator& other) const {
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
    auto data__ = reinterpret_cast<Abonement*>(r.get_data());
    auto i = data->data_.begin();
    for (; i != data->data_.end(); ++i) {
        if (*(*i) == *data__) {
            break;
        }
    }
    auto result = AbonementTablePseudoIterator(std::move(i));
    auto result_ = &result;
    return *result_;
}

bool AbonementTable::add_record(const Record& r) {
    if (!dynamic_cast<const AbonementRecord*>(&r)) {
        return false;
    }
    auto data__ = reinterpret_cast<Abonement*>(r.get_data());
    data->data_.push_back(std::shared_ptr<Abonement>(data__));
    return true;
}

bool AbonementTable::edit_record(const Record& old, const Record& new_) {
    if (!dynamic_cast<const AbonementRecord*>(&new_)) {
        return false;
    }
    if (*dynamic_cast<AbonementTablePseudoIterator*>(&(*this).find_record(old)) == *dynamic_cast<AbonementTablePseudoIterator*>(&(*this).end())) {
        return false;
    }
    return remove_record(old) && add_record(new_);
}

bool AbonementTable::remove_record(const Record& r) {
    if (!dynamic_cast<const AbonementRecord*>(&r)) {
        return false;
    }
    auto data__ = reinterpret_cast<Abonement*>(r.get_data());
    auto i = data->data_.begin();
    for (; i != data->data_.end(); ++i) {
        if (*(*i) == *data__) {
            data->data_.erase(i);
            return true;
        }
    }
    return false;
}

VisitTable::~VisitTable() = default;
AbonementTable::~AbonementTable() = default;
SessionTable::~SessionTable() = default;

std::size_t VisitTable::size() const {
    return data->data_.size();
}

std::size_t SessionTable::size() const {
    return data->data_.size();
}

std::size_t AbonementTable::size() const {
    return data->data_.size();
}

TableSample AbonementTableSelector::select_by(const Table& t, const Criterion& c) {
    TableSample s;
    for (auto i = dynamic_cast<AbonementTablePseudoIterator*>(&t.begin()); !((*i) == *dynamic_cast<AbonementTablePseudoIterator*>(&(t.end()))); ++(*i)) {
        if (c.check_record(*(*i))) {
            s.add(*(*i));
        }
    }
}
std::size_t AbonementTableSelector::count_by(const Table& t, const Criterion& c) {
    std::size_t count = 0;
    for (auto i = dynamic_cast<AbonementTablePseudoIterator*>(&t.begin()); !((*i) == *dynamic_cast<AbonementTablePseudoIterator*>(&(t.end()))); ++(*i)) {
        count += (int)(c.check_record(*(*i)));
    }
}

void AbonementTableCleaner::remove_by(Table& t, const Criterion& c) {
    for (auto i = dynamic_cast<AbonementTablePseudoIterator*>(&t.begin()); !((*i) == *dynamic_cast<AbonementTablePseudoIterator*>(&(t.end()))); ++(*i)) {
        if (c.check_record(*(*i))) {
            t.remove_record(*(*i));
        }
    }
}

TableSample VisitTableSelector::select_by(const Table& t, const Criterion& c) {
    TableSample s;
    for (auto i = dynamic_cast<VisitTablePseudoIterator*>(&t.begin()); !((*i) == *dynamic_cast<VisitTablePseudoIterator*>(&(t.end()))); ++(*i)) {
        if (c.check_record(*(*i))) {
            s.add(*(*i));
        }
    }
}
std::size_t VisitTableSelector::count_by(const Table& t, const Criterion& c) {
    std::size_t count = 0;
    for (auto i = dynamic_cast<VisitTablePseudoIterator*>(&t.begin()); !((*i) == *dynamic_cast<VisitTablePseudoIterator*>(&(t.end()))); ++(*i)) {
        count += (int)(c.check_record(*(*i)));
    }
}

void VisitTableCleaner::remove_by(Table& t, const Criterion& c) {
    for (auto i = dynamic_cast<VisitTablePseudoIterator*>(&t.begin()); !((*i) == *dynamic_cast<VisitTablePseudoIterator*>(&(t.end()))); ++(*i)) {
        if (c.check_record(*(*i))) {
            t.remove_record(*(*i));
        }
    }
}

TableSample SessionTableSelector::select_by(const Table& t, const Criterion& c) {
    TableSample s;
    for (auto i = dynamic_cast<SessionTablePseudoIterator*>(&t.begin()); !((*i) == *dynamic_cast<SessionTablePseudoIterator*>(&(t.end()))); ++(*i)) {
        if (c.check_record(*(*i))) {
            s.add(*(*i));
        }
    }
}
std::size_t SessionTableSelector::count_by(const Table& t, const Criterion& c) {
    std::size_t count = 0;
    for (auto i = dynamic_cast<SessionTablePseudoIterator*>(&t.begin()); !((*i) == *dynamic_cast<SessionTablePseudoIterator*>(&(t.end()))); ++(*i)) {
        count += (int)(c.check_record(*(*i)));
    }
}

void SessionTableCleaner::remove_by(Table& t, const Criterion& c) {
    for (auto i = dynamic_cast<SessionTablePseudoIterator*>(&t.begin()); !((*i) == *dynamic_cast<SessionTablePseudoIterator*>(&(t.end()))); ++(*i)) {
        if (c.check_record(*(*i))) {
            t.remove_record(*(*i));
        }
    }
}

unsigned int SessionTableAggregator::sum(const Table& t) {
    unsigned int res = 0;
    for (auto i = dynamic_cast<SessionTablePseudoIterator*>(&t.begin()); !((*i) == *dynamic_cast<SessionTablePseudoIterator*>(&(t.end()))); ++(*i)) {
        std::shared_ptr<Session> data_ = std::shared_ptr<Session>(reinterpret_cast<Session*>((&(*(*i)))->get_data()));
        if (data_) {
            res += data_->price();
        }
    }
    return res;
}

unsigned int SessionTableAggregator::mean(const Table& t) {
    return sum(t) / t.size();
}

TableSample SessionTableAggregator::top_n(const Table& t, std::size_t n) {
    auto i = dynamic_cast<SessionTablePseudoIterator*>(&t.begin());
    TableSample s;
    if (t.size() <= n) {
        for (; !(*i == *dynamic_cast<SessionTablePseudoIterator*>(&(t.end()))); ++(*i)) {
            s.add(*(*i));
        }
    } else {
        for (std::size_t iteration = 0; !(*i == *dynamic_cast<SessionTablePseudoIterator*>(&(t.end()))); ++(*i), ++iteration) {
            if (t.size() <= n + iteration) {
                s.add(*(*i));
            }
        }
    }
    return s;
}

unsigned int VisitTableAggregator::sum(const Table& t) {
    unsigned int res = 0;
    for (auto i = dynamic_cast<VisitTablePseudoIterator*>(&t.begin()); !((*i) == *dynamic_cast<VisitTablePseudoIterator*>(&(t.end()))); ++(*i)) {
        std::shared_ptr<Visit> data_ = std::shared_ptr<Visit>(reinterpret_cast<Visit*>((&(*(*i)))->get_data()));
        if (data_) {
            res += data_->price();
        }
    }
    return res;
}

unsigned int VisitTableAggregator::mean(const Table& t) {
    return sum(t) / t.size();
}

TableSample VisitTableAggregator::top_n(const Table& t, std::size_t n) {
    auto i = dynamic_cast<VisitTablePseudoIterator*>(&t.begin());
    TableSample s;
    if (t.size() <= n) {
        for (; !(*i == *dynamic_cast<VisitTablePseudoIterator*>(&(t.end()))); ++(*i)) {
            s.add(*(*i));
        }
    } else {
        TableSample s_;
        for (; !(*i == *dynamic_cast<VisitTablePseudoIterator*>(&(t.end()))); ++(*i)) {
            s_.add(*(*i));
        }
        std::vector<std::size_t> max_pos;
        for (std::size_t ite; ite < n; ++ite) {
            std::size_t m_p = 0;
            unsigned int max_price = 0;
            for (std::size_t pos; pos < s_.size(); ++pos) {
                std::shared_ptr<Visit> data_ = std::shared_ptr<Visit>(reinterpret_cast<Visit*>(s_[pos].get_data()));
                if (data_ && data_->price() >= max_price) {
                    bool m_p_found = true;
                    for (auto m_p_: max_pos) {
                        if (m_p_ == pos) {
                            m_p_found = false;
                            break;
                        }
                    }
                    if (!m_p_found) {
                        continue;
                    }
                    max_price = data_->price();
                    m_p = pos;
                }
            }
            max_pos.push_back(m_p);
        }
        for (std::size_t pos = 0; pos < n; ++pos) {
            s.add(s_[max_pos[pos]]);
        }
    }
    return s;
}

TablePseudoIterator& AbonementTable::begin() const {
    auto result = AbonementTablePseudoIterator(data->data_.begin());
    auto result_ = &result;
    return *result_;
}

TablePseudoIterator& AbonementTable::end() const {
    auto result = AbonementTablePseudoIterator(data->data_.end());
    auto result_ = &result;
    return *result_;
}

TablePseudoIterator& VisitTable::begin() const {
    auto result = VisitTablePseudoIterator(data->data_.begin());
    auto result_ = &result;
    return *result_;
}

TablePseudoIterator& VisitTable::end() const {
    auto result = VisitTablePseudoIterator(data->data_.end());
    auto result_ = &result;
    return *result_;
}

TablePseudoIterator& SessionTable::begin() const {
    auto result = SessionTablePseudoIterator(data->data_.begin());
    auto result_ = &result;
    return *result_;
}

TablePseudoIterator& SessionTable::end() const {
    auto result = SessionTablePseudoIterator(data->data_.end());
    auto result_ = &result;
    return *result_;
}

VisitTable::VisitTable() {
    data = std::make_unique<Impl>();
    data->data_ = std::vector<Visit>();
}

SessionTable::SessionTable() {
    data = std::make_unique<Impl>();
    data->data_ = std::set<Session>();
}

AbonementTable::AbonementTable() {
    data = std::make_unique<Impl>();
    data->data_ = std::vector<std::shared_ptr<Abonement>>();
}