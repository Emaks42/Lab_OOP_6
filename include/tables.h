#pragma once

#include "table.h"

class SessionTableSample: public TableSample {
    struct Impl;
    std::unique_ptr<Impl> data;
public:
    SessionTableSample();
    SessionTableSample(const SessionTableSample&);
    SessionTableSample(SessionTableSample&&) noexcept;
    SessionTableSample& operator=(SessionTableSample);
    void swap(SessionTableSample&);
    const Record& operator[](std::size_t) const override;
    Record& operator[](std::size_t) override;
    void add(std::weak_ptr<Record>) override;
    std::size_t size() const override;
};

class SessionTable: public Table {
    struct Impl;
    std::unique_ptr<Impl> data;
public:
    SessionTable();
    SessionTable(const SessionTable&);
    SessionTable(SessionTable&&) noexcept;
    SessionTable& operator=(SessionTable);
    void swap(SessionTable&);
    virtual bool find_record(const Record&) override;
    virtual bool add_record(const Record&) override;
    virtual bool edit_record(const Record&) override;
    virtual bool remove_record(const Record&) override;
};

class SessionTableSelector: public TableSelector {
public:
    virtual TableSample select_by(const Table&, const Criterion&) override;
    virtual std::size_t count_by(const Table&, const Criterion&) override;
};

class SessionTableAggregator: public TableAggregator {
public:
    virtual int sum(const Table&) override;
    virtual int mean(const Table&) override;
    virtual std::vector<std::weak_ptr<Record>> top_n(const Table&, std::size_t) override;
};

class SessionTableCleaner: public TableCleaner {
public:
    virtual void remove_by(const Table&, const Criterion&) override;
};

class AbonementTableSample: public TableSample {
    struct Impl;
    std::unique_ptr<Impl> data;
public:
    AbonementTableSample();
    AbonementTableSample(const AbonementTableSample&);
    AbonementTableSample(AbonementTableSample&&) noexcept;
    AbonementTableSample& operator=(AbonementTableSample);
    void swap(AbonementTableSample&);
    const Record& operator[](std::size_t) const override;
    Record& operator[](std::size_t) override;
    void add(std::weak_ptr<Record>) override;
    std::size_t size() const override;
};

class AbonementTable: public Table {
    struct Impl;
    std::unique_ptr<Impl> data;
public:
    AbonementTable();
    AbonementTable(const AbonementTable&);
    AbonementTable(AbonementTable&&) noexcept;
    AbonementTable& operator=(AbonementTable);
    void swap(AbonementTable&);
    virtual bool find_record(const Record&) override;
    virtual bool add_record(const Record&) override;
    virtual bool edit_record(const Record&) override;
    virtual bool remove_record(const Record&) override;
};

class AbonementTableSelector: public TableSelector {
public:
    virtual TableSample select_by(const Table&, const Criterion&) override;
    virtual std::size_t count_by(const Table&, const Criterion&) override;
};

class AbonementTableAggregator: public TableAggregator {
public:
    virtual int sum(const Table&) override;
    virtual int mean(const Table&) override;
    virtual std::vector<std::weak_ptr<Record>> top_n(const Table&, std::size_t) override;
};

class AbonementTableCleaner: public TableCleaner {
public:
    virtual void remove_by(const Table&, const Criterion&) override;
};

class VisitTableSample: public TableSample {
    struct Impl;
    std::unique_ptr<Impl> data;
public:
    VisitTableSample();
    VisitTableSample(const VisitTableSample&);
    VisitTableSample(VisitTableSample&&) noexcept;
    VisitTableSample& operator=(VisitTableSample);
    void swap(VisitTableSample&);
    const Record& operator[](std::size_t) const override;
    Record& operator[](std::size_t) override;
    void add(std::weak_ptr<Record>) override;
    std::size_t size() const override;
};

class VisitTable: public Table {
    struct Impl;
    std::unique_ptr<Impl> data;
public:
    VisitTable();
    VisitTable(const VisitTable&);
    VisitTable(VisitTable&&) noexcept;
    VisitTable& operator=(VisitTable);
    void swap(VisitTable&);
    virtual bool find_record(const Record&) override;
    virtual bool add_record(const Record&) override;
    virtual bool edit_record(const Record&) override;
    virtual bool remove_record(const Record&) override;
};

class VisitTableSelector: public TableSelector {
public:
    virtual TableSample select_by(const Table&, const Criterion&) override;
    virtual std::size_t count_by(const Table&, const Criterion&) override;
};

class VisitTableAggregator: public TableAggregator {
public:
    virtual int sum(const Table&) override;
    virtual int mean(const Table&) override;
    virtual std::vector<std::weak_ptr<Record>> top_n(const Table&, std::size_t) override;
};

class VisitTableCleaner: public TableCleaner {
public:
    virtual void remove_by(const Table&, const Criterion&) override;
};