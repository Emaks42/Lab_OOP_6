#pragma once

#include "datetime.h"

class Visit {
    struct Impl;
    std::unique_ptr<Impl> data;
public:
    Visit();
    Visit(const IDateTime&, unsigned int, bool);
    Visit(const Visit&);
    Visit(Visit&&) noexcept;
    Visit& operator=(const Visit&);
    Visit& operator=(Visit&&) noexcept;
    ~Visit();
    bool is_by_abonement() const;
    unsigned int price() const;
    const IDateTime& time() const;
    bool operator==(const Visit&) const;
};
