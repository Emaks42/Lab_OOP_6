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
    virtual ~TablePseudoIterator() = default;
    virtual const Record& operator*() const = 0;
    virtual TablePseudoIterator& operator++() = 0;
    virtual bool operator==(const TablePseudoIterator&) const = 0;
};

class Table {
public:
    virtual ~Table() = default;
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
    virtual ~TableSelector() = default;
    virtual TableSample select_by(const Table&, const Criterion&) = 0;
    virtual std::size_t count_by(const Table&, const Criterion&) = 0;
};

class TableAggregator {
public:
    virtual ~TableAggregator() = default;
    virtual unsigned int sum(const Table&) = 0;
    virtual unsigned int mean(const Table&) = 0;
    virtual TableSample top_n(const Table&, std::size_t) = 0;
};

class TableCleaner {
public:
    virtual ~TableCleaner() = default;
    virtual void remove_by(Table&, const Criterion&) = 0;
};
