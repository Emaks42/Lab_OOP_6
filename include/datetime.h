#pragma once

#include <memory>

class IDateTime {
public:
    virtual bool operator<(const IDateTime&) const = 0;
    virtual bool operator>(const IDateTime&) const = 0;
    virtual bool operator==(const IDateTime&) const = 0;
    virtual int year() const = 0;
    virtual int month() const = 0;
    virtual int day() const = 0;
    virtual int hour() const = 0;
    virtual int minute() const = 0;
    virtual int second() const = 0;
    virtual ~IDateTime() = default;
};

class DateTime: public IDateTime {
    struct Impl;
    std::unique_ptr<Impl> data;
public:
    DateTime();
    DateTime(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int);
    bool operator<(const IDateTime&) const override;
    bool operator>(const IDateTime&) const override;
    bool operator==(const IDateTime&) const override;
    int year() const override;
    int month() const override;
    int day() const override;
    int hour() const override;
    int minute() const override;
    int second() const override;
};
