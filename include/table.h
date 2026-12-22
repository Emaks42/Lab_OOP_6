#pragma once

#include <vector>
#include <memory>
#include "record.h"
#include "criterion.h"

class TableSample {
    struct Impl;
    std::unique_ptr<Impl> data;
public:
    const Record& operator[](std::size_t) const;
    void add(const Record&);
    std::size_t size() const;
};

class TablePseudoIterator {
public:
    virtual const Record& operator*() const = 0;
    virtual TablePseudoIterator& operator++() = 0;
    virtual bool operator==(const TablePseudoIterator&) = 0;
};

class Table {
public:
    virtual TablePseudoIterator& find_record(const Record&) = 0;
    virtual bool add_record(const Record&) = 0;
    virtual bool edit_record(const Record&, const Record&) = 0;
    virtual bool remove_record(const Record&) = 0;
    virtual TablePseudoIterator& begin() const = 0;
    virtual TablePseudoIterator& end() const = 0;
};

class TableSelector {
public:
    TableSample select_by(const Table&, const Criterion&);
    std::size_t count_by(const Table&, const Criterion&);
};

class TableAggregator {
public:
    virtual int sum(const Table&) = 0;
    virtual int mean(const Table&) = 0;
    virtual TableSample top_n(const Table&, std::size_t) = 0;
};

class TableCleaner {
public:
    void remove_by(Table&, const Criterion&);
};