#pragma once

#include "table.h"
#include <set>
#include <vector>

class SessionTable: public Table {
    struct Impl;
    std::unique_ptr<Impl> data;
public:
    SessionTable();
    SessionTable(const SessionTable&);
    SessionTable(SessionTable&&) noexcept;
    SessionTable& operator=(SessionTable);
    void swap(SessionTable&);
    ~SessionTable();
    TablePseudoIterator& find_record(const Record&) override;
    bool add_record(const Record&) override;
    bool edit_record(const Record&, const Record&) override;
    bool remove_record(const Record&) override;
    TablePseudoIterator& begin() const override;
    TablePseudoIterator& end() const override;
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
    ~AbonementTable();
    TablePseudoIterator& find_record(const Record&) override;
    bool add_record(const Record&) override;
    bool edit_record(const Record&, const Record&) override;
    bool remove_record(const Record&) override;
    TablePseudoIterator& begin() const override;
    TablePseudoIterator& end() const override;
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
    ~VisitTable();
    TablePseudoIterator& find_record(const Record&) override;
    bool add_record(const Record&) override;
    bool edit_record(const Record&, const Record&) override;
    bool remove_record(const Record&) override;
    TablePseudoIterator& begin() const override;
    TablePseudoIterator& end() const override;
    std::size_t size() const override;
};

class VisitTablePseudoIterator: public TablePseudoIterator {
    struct Impl;
    std::unique_ptr<Impl> data;
public:
    VisitTablePseudoIterator(std::vector<Visit>::iterator&&);
    ~VisitTablePseudoIterator() override;
    const Record& operator*() const override;
    TablePseudoIterator& operator++() override;
    bool operator==(const TablePseudoIterator&) const override;
};

class AbonementTablePseudoIterator: public TablePseudoIterator {
    struct Impl;
    std::unique_ptr<Impl> data;
public:
    AbonementTablePseudoIterator(std::vector<std::shared_ptr<Abonement>>::iterator&&);
    ~AbonementTablePseudoIterator() override;
    const Record& operator*() const override;
    TablePseudoIterator& operator++() override;
    bool operator==(const TablePseudoIterator&) const override;
};

class SessionTablePseudoIterator: public TablePseudoIterator {
    struct Impl;
    std::unique_ptr<Impl> data;
public:
    SessionTablePseudoIterator(std::set<Session>::iterator&&);
    ~SessionTablePseudoIterator() override;
    const Record& operator*() const override;
    TablePseudoIterator& operator++() override;
    bool operator==(const TablePseudoIterator&) const override;
};

class VisitTableAggregator: public TableAggregator {
public:
    unsigned int sum(const Table&) override;
    unsigned int mean(const Table&) override;
    TableSample top_n(const Table&, std::size_t) override;
};

class SessionTableAggregator: public TableAggregator {
public:
    unsigned int sum(const Table&) override;
    unsigned int mean(const Table&) override;
    TableSample top_n(const Table&, std::size_t) override;
};

class AbonementTableSelector: public TableSelector {
public:
    TableSample select_by(const Table&, const Criterion&) override;
    std::size_t count_by(const Table&, const Criterion&) override;
};

class AbonementTableCleaner: public TableCleaner {
public:
    void remove_by(Table&, const Criterion&) override;
};

class SessionTableSelector: public TableSelector {
public:
    TableSample select_by(const Table&, const Criterion&) override;
    std::size_t count_by(const Table&, const Criterion&) override;
};

class SessionTableCleaner: public TableCleaner {
public:
    void remove_by(Table&, const Criterion&) override;
};

class VisitTableSelector: public TableSelector {
public:
    TableSample select_by(const Table&, const Criterion&) override;
    std::size_t count_by(const Table&, const Criterion&) override;
};

class VisitTableCleaner: public TableCleaner {
public:
    void remove_by(Table&, const Criterion&) override;
};
