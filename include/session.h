#pragma once

#include "datetime.h"
#include "abonement.h"
#include "visit.h"

struct session_data;

class Session {
private:
    struct Impl;
    std::unique_ptr<Impl> data;
public:
    Session();
    Session(const IDateTime&, unsigned int, bool);
    Session(const Session&);
    Session(Session&&) noexcept = default;
    Session& operator=(const Session&) = default;
    Session& operator=(Session&&) noexcept = default;
    ~Session();
    Visit add_visit(const Abonement*);
    unsigned int price() const;
    const IDateTime& time() const;
    std::size_t visit_times() const;
    bool allowed_abonement() const;
    bool operator==(const Session&) const;
    bool operator<(const Session&) const;
};

