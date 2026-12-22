#pragma once

#include <memory>
#include "visit.h"
#include "session.h"
#include "abonement.h"

class Record {
public:
    virtual ~Record() = 0;
    virtual std::weak_ptr<void> get_data() const = 0;
};

class VisitRecord: public Record {
    struct Impl;
    std::unique_ptr<Impl> data;
public:
    VisitRecord(const Visit&);
    std::weak_ptr<void> get_data() const override;
};

class SessionRecord: public Record {
    struct Impl;
    std::unique_ptr<Impl> data;
public:
    SessionRecord(const Session&);
    std::weak_ptr<void> get_data() const override;
};

class AbonementRecord: public Record {
    struct Impl;
    std::unique_ptr<Impl> data;
public:
    AbonementRecord(const Abonement&);
    std::weak_ptr<void> get_data() const override;
};