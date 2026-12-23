#pragma once

#include <memory>
#include "visit.h"
#include "session.h"
#include "abonement.h"

class Record {
public:
    virtual ~Record() = default;
    virtual void* get_data() const = 0;
    virtual std::shared_ptr<Record> clone() const = 0;
};

class VisitRecord: public Record {
    struct Impl;
    std::unique_ptr<Impl> data;
public:
    VisitRecord(const Visit&);
    ~VisitRecord();
    void* get_data() const override;
    std::shared_ptr<Record> clone() const override;
};

class SessionRecord: public Record {
    struct Impl;
    std::unique_ptr<Impl> data;
public:
    SessionRecord(const Session&);
    ~SessionRecord();
    void* get_data() const override;
    std::shared_ptr<Record> clone() const override;
};

class AbonementRecord: public Record {
    struct Impl;
    std::unique_ptr<Impl> data;
public:
    AbonementRecord(Abonement&);
    ~AbonementRecord();
    void* get_data() const override;
    std::shared_ptr<Record> clone() const override;
};
