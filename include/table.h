#pragma once

#include <vector>
#include <memory>
#include "record.h"
#include "criterion.h"

class TableSample {
public:
    virtual const Record& operator[](std::size_t) const = 0;
    virtual Record& operator[](std::size_t) = 0;
    virtual void add(std::weak_ptr<Record>) = 0;
    virtual std::size_t size() const = 0;
};

class Table {
public:
    virtual bool find_record(const Record&) = 0;
    virtual bool add_record(const Record&) = 0;
    virtual bool edit_record(const Record&) = 0;
    virtual bool remove_record(const Record&) = 0;
};

class TableSelector {
public:
    virtual TableSample select_by(const Table&, const Criterion&) = 0;
    virtual std::size_t count_by(const Table&, const Criterion&) = 0;
};

class TableAggregator {
public:
    virtual int sum(const Table&) = 0;
    virtual int mean(const Table&) = 0;
    virtual std::vector<std::weak_ptr<Record>> top_n(const Table&, std::size_t) = 0;
};

class TableCleaner {
public:
    virtual void remove_by(const Table&, const Criterion&) = 0;
};