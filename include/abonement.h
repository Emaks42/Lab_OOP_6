#pragma once

#include <memory>
#include "datetime.h"

class Abonement {
public:
    virtual ~Abonement() = default;
    virtual bool is_expried(const IDateTime&) const = 0;
    virtual const IDateTime& start_time() const = 0;
    virtual bool operator==(const Abonement& other) const = 0;
    virtual std::shared_ptr<Abonement> clone() const = 0;
};

struct abonement_data;

class MonthAbonement: public Abonement {
    struct Impl;
    std::unique_ptr<Impl> data;
public:
    MonthAbonement();
    ~MonthAbonement();
    MonthAbonement(const IDateTime&);
    bool is_expried(const IDateTime&) const override;
    const IDateTime& start_time() const override;
    bool operator==(const Abonement& other) const override;
    std::shared_ptr<Abonement> clone() const override;
};

class YearAbonement: public Abonement {
    struct Impl;
    std::unique_ptr<Impl> data;
public:
    YearAbonement();
    ~YearAbonement();
    YearAbonement(const IDateTime&);
    bool is_expried(const IDateTime&) const override;
    const IDateTime& start_time() const override;
    bool operator==(const Abonement& other) const override;
    std::shared_ptr<Abonement> clone() const override;
};
