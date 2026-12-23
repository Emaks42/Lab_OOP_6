#pragma once

#include <memory>
#include "record.h"

class Criterion {
public:
    virtual ~Criterion() = default;
    virtual bool check_record(const Record&) const = 0;
};

class PriceCriterion: public Criterion {
    struct Impl;
    std::unique_ptr<Impl> data;
public:
    PriceCriterion(unsigned int);
    ~PriceCriterion() override;
    bool check_record(const Record&) const override;
};

class VisitCountCriterion: public Criterion {
    struct Impl;
    std::unique_ptr<Impl> data;
public:
    VisitCountCriterion(std::size_t);
    ~VisitCountCriterion() override;
    bool check_record(const Record&) const override;
};

class AllCriterion: public Criterion {
public:
    bool check_record(const Record&) const override;
};
