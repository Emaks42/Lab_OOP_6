#include "../include/criterion.h"
#include "../include/visit.h"
#include "../include/session.h"

struct PriceCriterion::Impl {
    unsigned int price_;
};

PriceCriterion::PriceCriterion(unsigned int price) {
    data = std::make_unique<Impl>();
    data->price_ = price;
}

PriceCriterion::~PriceCriterion() = default;

struct VisitCountCriterion::Impl {
    std::size_t count_;
};

VisitCountCriterion::VisitCountCriterion(std::size_t count) {
    data = std::make_unique<Impl>();
    data->count_ = count;
}

VisitCountCriterion::~VisitCountCriterion() = default;

bool PriceCriterion::check_record(const Record& rec) const {
    if (auto* sr = dynamic_cast<const SessionRecord*>(&rec)) {
        const Session* s = static_cast<const Session*>(sr->get_data());
        return s && s->price() == data->price_;
    }
    if (auto* vr = dynamic_cast<const VisitRecord*>(&rec)) {
        const Visit* v = static_cast<const Visit*>(vr->get_data());
        return v && v->price() == data->price_;
    }
    return false;
}

bool VisitCountCriterion::check_record(const Record& rec) const {
    if (!dynamic_cast<const SessionRecord*>(&rec)) {
        return false;
    }
    const Session* s = static_cast<const Session*>(rec.get_data());
    return s && s->visit_times() == data->count_;
}

bool AllCriterion::check_record(const Record& rec [[maybe_unused]]) const {
    return true;
}
