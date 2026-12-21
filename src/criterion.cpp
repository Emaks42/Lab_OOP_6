#include "../include/criterion.h"
#include "../include/visit.h"
#include "../include/session.h"

struct PriceCriterion::Impl {
    unsigned int price_;
};

PriceCriterion::PriceCriterion(unsigned int price) {
    data->price_ = price;
}

struct VisitCountCriterion::Impl {
    std::size_t count_;
};

VisitCountCriterion::VisitCountCriterion(std::size_t count) {
    data->count_ = count;
}

bool PriceCriterion::check_record(const Record& rec) const {
    std::shared_ptr<void> check_ = rec.get_data().lock();
    if (!check_) {
        return false;
    }
    std::shared_ptr<Visit> data_ = std::dynamic_pointer_cast<Visit>(rec.get_data().lock());
    if (!data_) {
        std::shared_ptr<Session> data__ = std::dynamic_pointer_cast<Session>(rec.get_data().lock());
        if (!data__) {
            return false;
        }
        return data__->price() == data->price_;
    }
    return data_->price() == data->price_;
}

bool VisitCountCriterion::check_record(const Record& rec) const {
    std::shared_ptr<void> check_ = rec.get_data().lock();
    if (!check_) {
        return false;
    }
    std::shared_ptr<Session> data_ = std::dynamic_pointer_cast<Session>(rec.get_data().lock());
    if (!data_) {
        return false;
    }
    return data_->visit_times() == data->count_;
}

bool AllCriterion::check_record(const Record& rec) const {
    return true;
}