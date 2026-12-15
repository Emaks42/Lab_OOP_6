#pragma once

#include "datetime.h"

struct session_data;

class  Session {
private:
    struct Impl;
    std::unique_ptr<Impl> data;
    IDateTime& start_time;
    unsigned int price = 0;
    unsigned int visited_times = 0;
    bool abonement_allowed = false;
public:
    Session();
    Session(const IDateTime& s, unsigned int price_);
    bool is_outdated() const;
    void add_visit();
    unsigned int price() const;
    const IDateTime& time() const;
    unsigned int visit_times() const;
    bool allowed_abonement() const;
};

