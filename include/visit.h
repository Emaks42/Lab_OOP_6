#pragma once

#include "datetime.h"

class Visit {
    struct Impl;
    std::unique_ptr<Impl> data;
    IDateTime& time;
    unsigned int price = 0;
    bool by_abonement = false;
public:
    Visit();
    Visit(const IDateTime&, unsigned int, bool);
    bool is_by_abonement() const;
    unsigned int price() const;
    const IDateTime& time() const;
};