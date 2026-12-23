#include <iostream>
#include <string>
#include "include/abonement.h"
#include "include/criterion.h"
#include "include/datetime.h"
#include "include/record.h"
#include "include/session.h"
#include "include/table.h"
#include "include/tables.h"
#include "include/viewers.h"
#include "include/visit.h"
#include <stdexcept>

using namespace std;

DateTime read_() {
    unsigned int y = 0, m = 1, d = 1;
    unsigned int h = 0, m_ = 0, s = 0;
    cin >> y >> m >> d >> h >> m_ >> s;
    try {
        return DateTime(y,m,d,h,m_,s);
    } catch (std::invalid_argument) {
        cout << "error\n";
        return {};
    }
}

int main() {
    SessionTable t_s;
    VisitTable t_v;
    AbonementTable t_a;
    string inp = "";
    cin >> inp;
    while (inp != "exit")
    {
        cin >> inp;
        if (inp == "add_abonement") {
            cin >> inp;
            if (inp == "month") {
                DateTime d = read_();
                MonthAbonement ab(d);
                t_a.add_record(AbonementRecord(ab));
            } else if (inp == "year") {
                DateTime d = read_();
                YearAbonement ab(d);
                t_a.add_record(AbonementRecord(ab));
            }
        } else if (inp == "add_session") {
            DateTime d = read_();
            if (d == DateTime()) {
                continue;
            }
            unsigned int p{};
            cin >> p;
            int pr = 0;
            cin >> pr;
            Session s = Session(d,p,(bool)pr);
            t_s.add_record(SessionRecord(s));
        } else if (inp == "visit_session") {
            DateTime d = read_();
            if (d == DateTime()) {
                continue;
            }
            unsigned int p{};
            cin >> p;
            int pr = 0;
            cin >> pr;
            Session s = Session(d,p,(bool)pr);
            if (t_s.find_record(SessionRecord(s)) == t_s.end()) {
                cout << "error\n";
                continue;
            }
        }
    }
    
    return 0;
}