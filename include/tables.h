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
    TablePseudoIterator& find_record(const Record&) override;
    bool add_record(const Record&) override;
    bool edit_record(const Record&, const Record&) override;
    bool remove_record(const Record&) override;
    TablePseudoIterator& begin() const;
    TablePseudoIterator& end() const;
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
    TablePseudoIterator& find_record(const Record&) override;
    bool add_record(const Record&) override;
    bool edit_record(const Record&, const Record&) override;
    bool remove_record(const Record&) override;
    TablePseudoIterator& begin() const;
    TablePseudoIterator& end() const;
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
    TablePseudoIterator& find_record(const Record&) override;
    bool add_record(const Record&) override;
    bool edit_record(const Record&, const Record&) override;
    bool remove_record(const Record&) override;
    TablePseudoIterator& begin() const;
    TablePseudoIterator& end() const;
};

class VisitTablePseudoIterator: public TablePseudoIterator {
    struct Impl;
    std::unique_ptr<Impl> data;
public:
    VisitTablePseudoIterator(std::vector<Visit>::iterator&&);
    const Record& operator*() const override;
    TablePseudoIterator& operator++() override;
    bool operator==(const TablePseudoIterator&) override;
};

class AbonementTablePseudoIterator: public TablePseudoIterator {
    struct Impl;
    std::unique_ptr<Impl> data;
public:
    AbonementTablePseudoIterator(std::vector<std::shared_ptr<Abonement>>::iterator&&);
    const Record& operator*() const override;
    TablePseudoIterator& operator++() override;
    bool operator==(const TablePseudoIterator&) override;
};

class SessionTablePseudoIterator: public TablePseudoIterator {
    struct Impl;
    std::unique_ptr<Impl> data;
public:
    SessionTablePseudoIterator(std::set<Session>::iterator&&);
    const Record& operator*() const override;
    TablePseudoIterator& operator++() override;
    bool operator==(const TablePseudoIterator&) override;
};

class VisitTableAggregator: public TableAggregator {
    int sum(const Table&) override;
    int mean(const Table&) override;
    TableSample top_n(const Table&, std::size_t) override;
};

class SessionTableAggregator: public TableAggregator {
    int sum(const Table&) override;
    int mean(const Table&) override;
    TableSample top_n(const Table&, std::size_t) override;
};