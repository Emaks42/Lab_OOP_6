#include "../include/record.h"

struct VisitRecord::Impl {
    void* content;
};

void* VisitRecord::get_data() const {
    return data->content;
}

VisitRecord::VisitRecord(const Visit& v) {
    data = std::make_unique<Impl>();
    data->content = (void*)(new Visit(v));
}

struct AbonementRecord::Impl {
    void* content;
};

void* AbonementRecord::get_data() const {
    return data->content;
}

AbonementRecord::AbonementRecord(Abonement& a) {
    data = std::make_unique<Impl>();
    data->content = (void*)(&a);
}

struct SessionRecord::Impl {
    void* content;
};

void* SessionRecord::get_data() const {
    return data->content;
}

SessionRecord::SessionRecord(const Session& s) {
    data = std::make_unique<Impl>();
    data->content = (void*)(new Session(s));
}

VisitRecord::~VisitRecord() = default;
SessionRecord::~SessionRecord() = default;
AbonementRecord::~AbonementRecord() = default;