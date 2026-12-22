#include "../include/record.h"

struct VisitRecord::Impl {
    std::shared_ptr<Visit> content;
};

std::weak_ptr<void> VisitRecord::get_data() const {
    return std::weak_ptr<void>(data->content);
}

VisitRecord::VisitRecord(const Visit& v) {
    data->content = std::make_shared<Visit>(v);
}

struct AbonementRecord::Impl {
    std::shared_ptr<Abonement> content;
};

std::weak_ptr<void> AbonementRecord::get_data() const {
    return std::weak_ptr<void>(data->content);
}

AbonementRecord::AbonementRecord(const Abonement& a) {
    data->content = std::make_shared<Abonement>(a);
}

struct SessionRecord::Impl {
    std::shared_ptr<Session> content;
};

std::weak_ptr<void> SessionRecord::get_data() const {
    return std::weak_ptr<void>(data->content);
}

SessionRecord::SessionRecord(const Session& s) {
    data->content = std::make_shared<Session>(s);
}