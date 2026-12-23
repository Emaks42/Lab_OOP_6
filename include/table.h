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
    TableSample();
    TableSample(TableSample&&);
    TableSample(const TableSample&);
    ~TableSample();
};

class TablePseudoIterator {
public:
    virtual const Record& operator*() const = 0;
    virtual TablePseudoIterator& operator++() = 0;
    virtual bool operator==(const TablePseudoIterator&) const = 0;
};

class Table {
public:
    virtual TablePseudoIterator& find_record(const Record&) = 0;
    virtual bool add_record(const Record&) = 0;
    virtual bool edit_record(const Record&, const Record&) = 0;
    virtual bool remove_record(const Record&) = 0;
    virtual TablePseudoIterator& begin() const = 0;
    virtual TablePseudoIterator& end() const = 0;
    virtual std::size_t size() const = 0;
};

class TableSelector {
public:
    virtual TableSample select_by(const Table&, const Criterion&) = 0;
    virtual std::size_t count_by(const Table&, const Criterion&) = 0;
};

class TableAggregator {
public:
    virtual unsigned int sum(const Table&) = 0;
    virtual unsigned int mean(const Table&) = 0;
    virtual TableSample top_n(const Table&, std::size_t) = 0;
};

class TableCleaner {
public:
    virtual void remove_by(Table&, const Criterion&) = 0;
};