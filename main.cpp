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
        return DateTime(y, m, d, h, m_, s);
    } catch (const std::invalid_argument&) {
        cout << "error\n";
        return {};
    }
}

int main() {
    SessionTable t_s;
    AbonementTable t_a;
    string inp = "";
    while (cin >> inp && inp != "exit") {
        if (inp == "add_abonement") {
            string kind;
            if (!(cin >> kind)) {
                break;
            }
            DateTime d = read_();
            if (d == DateTime()) {
                continue;
            }
            if (kind == "month") {
                MonthAbonement ab(d);
                t_a.add_record(AbonementRecord(ab));
            } else if (kind == "year") {
                YearAbonement ab(d);
                t_a.add_record(AbonementRecord(ab));
            }
        } else if (inp == "add_session") {
            DateTime d = read_();
            if (d == DateTime()) {
                continue;
            }
            unsigned int p = 0;
            cin >> p;
            int pr = 0;
            cin >> pr;
            Session s(d, p, pr != 0);
            t_s.add_record(SessionRecord(s));
        } else if (inp == "visit_session") {
            DateTime d = read_();
            if (d == DateTime()) {
                continue;
            }
            unsigned int p = 0;
            cin >> p;
            int pr = 0;
            cin >> pr;
            Session s(d, p, pr != 0);
            SessionRecord rec(s);
            if (t_s.find_record(rec) == t_s.end()) {
                cout << "error\n";
            }
        }
    }

    return 0;
}
