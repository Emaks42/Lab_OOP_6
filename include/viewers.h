#pragma once

#include "abonement.h"
#include "session.h"
#include "visit.h"
#include "datetime.h"
#include "tables.h"

#include <ostream>

class SessionViewer{
public:
    friend std::ostream& operator<<(std::ostream&, const Session&);
};

class MonthAbonementViewer{
public:
    friend std::ostream& operator<<(std::ostream&, const MonthAbonement&);
};

class YearAbonementViewer{
public:
    friend std::ostream& operator<<(std::ostream&, const YearAbonement&);
};

class VisitViewer{
public:
    friend std::ostream& operator<<(std::ostream&, const Visit&);
};

class IDateTimeViewer{
public:
    friend std::ostream& operator<<(std::ostream&, const IDateTime&);
};

class SessionTableViewer{
public:
    friend std::ostream& operator<<(std::ostream&, const SessionTable&);
};

class AbonementTableViewer{
public:
    friend std::ostream& operator<<(std::ostream&, const AbonementTable&);
};

class VisitTableViewer{
public:
    friend std::ostream& operator<<(std::ostream&, const VisitTable&);
};