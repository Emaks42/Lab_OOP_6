#pragma once

#include "abonement.h"
#include "session.h"
#include "visit.h"
#include "datetime.h"
#include "tables.h"

#include <ostream>

class SessionViewer {
public:
    friend std::ostream& operator<<(std::ostream&, const Session&);
};

class MonthAbonementViewer {
public:
    friend std::ostream& operator<<(std::ostream&, const MonthAbonement&);
};

class YearAbonementViewer {
public:
    friend std::ostream& operator<<(std::ostream&, const YearAbonement&);
};

class VisitViewer {
public:
    friend std::ostream& operator<<(std::ostream&, const Visit&);
};

class IDateTimeViewer {
public:
    friend std::ostream& operator<<(std::ostream&, const IDateTime&);
};

std::ostream& operator<<(std::ostream&, const IDateTime&);
std::ostream& operator<<(std::ostream&, const Session&);
std::ostream& operator<<(std::ostream&, const MonthAbonement&);
std::ostream& operator<<(std::ostream&, const YearAbonement&);
std::ostream& operator<<(std::ostream&, const Visit&);
std::ostream& operator<<(std::ostream&, const Table&);

class TableViewer {
    std::ostream& out;
public:
    explicit TableViewer(std::ostream& out);
    void print(const Table& table) const;
};

class TableSampleViewer {
    std::ostream& out;
public:
    explicit TableSampleViewer(std::ostream& out);
    void print(const TableSample& sample) const;
};
