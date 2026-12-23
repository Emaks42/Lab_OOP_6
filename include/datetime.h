#pragma once

#include <memory>

class IDateTime {
public:
    virtual bool operator<(const IDateTime&) const = 0;
    virtual bool operator>(const IDateTime&) const = 0;
    virtual bool operator==(const IDateTime&) const = 0;
    virtual unsigned int year() const = 0;
    virtual unsigned int month() const = 0;
    virtual unsigned int day() const = 0;
    virtual unsigned int hour() const = 0;
    virtual unsigned int minute() const = 0;
    virtual unsigned int second() const = 0;
    virtual ~IDateTime() = default;
};

class DateTime: public IDateTime {
    struct Impl;
    std::unique_ptr<Impl> data;
public:
    DateTime();
    ~DateTime();
    DateTime(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int);
    DateTime(const DateTime&);
    DateTime(const IDateTime&);
    DateTime(DateTime&&) noexcept;
    DateTime& operator=(const DateTime&);
    DateTime& operator=(const IDateTime&);
    DateTime& operator=(DateTime&&) noexcept;
    bool operator<(const IDateTime&) const override;
    bool operator>(const IDateTime&) const override;
    bool operator==(const IDateTime&) const override;
    unsigned int year() const override;
    unsigned int month() const override;
    unsigned int day() const override;
    unsigned int hour() const override;
    unsigned int minute() const override;
    unsigned int second() const override;
};
