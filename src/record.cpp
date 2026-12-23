#include "../include/record.h"

struct VisitRecord::Impl {
    std::shared_ptr<Visit> content;
};

void* VisitRecord::get_data() const {
    return data->content.get();
}

std::shared_ptr<Record> VisitRecord::clone() const {
    if (!data->content) {
        return nullptr;
    }
    return std::make_shared<VisitRecord>(*data->content);
}

VisitRecord::VisitRecord(const Visit& v) {
    data = std::make_unique<Impl>();
    data->content = std::make_shared<Visit>(v);
}

VisitRecord::~VisitRecord() = default;

struct AbonementRecord::Impl {
    std::shared_ptr<Abonement> content;
};

void* AbonementRecord::get_data() const {
    return data->content.get();
}

std::shared_ptr<Record> AbonementRecord::clone() const {
    if (!data->content) {
        return nullptr;
    }
    return std::make_shared<AbonementRecord>(*data->content);
}

AbonementRecord::AbonementRecord(Abonement& a) {
    data = std::make_unique<Impl>();
    data->content = a.clone();
}

AbonementRecord::~AbonementRecord() = default;

struct SessionRecord::Impl {
    std::shared_ptr<Session> content;
};

void* SessionRecord::get_data() const {
    return data->content.get();
}

std::shared_ptr<Record> SessionRecord::clone() const {
    if (!data->content) {
        return nullptr;
    }
    return std::make_shared<SessionRecord>(*data->content);
}

SessionRecord::SessionRecord(const Session& s) {
    data = std::make_unique<Impl>();
    data->content = std::make_shared<Session>(s);
}

SessionRecord::~SessionRecord() = default;
