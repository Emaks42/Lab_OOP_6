#include <iostream>
#include <memory>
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
    VisitTable t_v;
    AbonementTable t_a;
    TableViewer table_viewer(cout);
    TableSampleViewer sample_viewer(cout);

    auto read_session_criterion = []() -> unique_ptr<Criterion> {
        string crit;
        if (!(cin >> crit)) {
            return nullptr;
        }
        if (crit == "all") {
            return make_unique<AllCriterion>();
        }
        if (crit == "price") {
            unsigned int value = 0;
            if (!(cin >> value)) {
                return nullptr;
            }
            return make_unique<PriceCriterion>(value);
        }
        if (crit == "visits") {
            size_t value = 0;
            if (!(cin >> value)) {
                return nullptr;
            }
            return make_unique<VisitCountCriterion>(value);
        }
        return nullptr;
    };

    auto read_visit_criterion = []() -> unique_ptr<Criterion> {
        string crit;
        if (!(cin >> crit)) {
            return nullptr;
        }
        if (crit == "all") {
            return make_unique<AllCriterion>();
        }
        if (crit == "price") {
            unsigned int value = 0;
            if (!(cin >> value)) {
                return nullptr;
            }
            return make_unique<PriceCriterion>(value);
        }
        return nullptr;
    };

    auto read_abonement_criterion = []() -> unique_ptr<Criterion> {
        string crit;
        if (!(cin >> crit)) {
            return nullptr;
        }
        if (crit == "all") {
            return make_unique<AllCriterion>();
        }
        return nullptr;
    };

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
        } else if (inp == "add_visit") {
            DateTime d = read_();
            if (d == DateTime()) {
                continue;
            }
            unsigned int p = 0;
            cin >> p;
            int by_ab = 0;
            cin >> by_ab;
            Visit v(d, p, by_ab != 0);
            t_v.add_record(VisitRecord(v));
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
        } else if (inp == "print_all") {
            table_viewer.print(t_s);
            table_viewer.print(t_v);
            table_viewer.print(t_a);
        } else if (inp == "show_sessions") {
            table_viewer.print(t_s);
        } else if (inp == "show_visits") {
            table_viewer.print(t_v);
        } else if (inp == "show_abonements") {
            table_viewer.print(t_a);
        } else if (inp == "select_sessions") {
            auto c = read_session_criterion();
            if (!c) {
                cout << "error\n";
                continue;
            }
            SessionTableSelector sel;
            auto sample = sel.select_by(t_s, *c);
            sample_viewer.print(sample);
        } else if (inp == "select_visits") {
            auto c = read_visit_criterion();
            if (!c) {
                cout << "error\n";
                continue;
            }
            VisitTableSelector sel;
            auto sample = sel.select_by(t_v, *c);
            sample_viewer.print(sample);
        } else if (inp == "select_abonements") {
            auto c = read_abonement_criterion();
            if (!c) {
                cout << "error\n";
                continue;
            }
            AbonementTableSelector sel;
            auto sample = sel.select_by(t_a, *c);
            sample_viewer.print(sample);
        } else if (inp == "count_sessions") {
            auto c = read_session_criterion();
            if (!c) {
                cout << "error\n";
                continue;
            }
            SessionTableSelector sel;
            cout << sel.count_by(t_s, *c) << "\n";
        } else if (inp == "count_visits") {
            auto c = read_visit_criterion();
            if (!c) {
                cout << "error\n";
                continue;
            }
            VisitTableSelector sel;
            cout << sel.count_by(t_v, *c) << "\n";
        } else if (inp == "count_abonements") {
            auto c = read_abonement_criterion();
            if (!c) {
                cout << "error\n";
                continue;
            }
            AbonementTableSelector sel;
            cout << sel.count_by(t_a, *c) << "\n";
        } else if (inp == "sum_sessions") {
            SessionTableAggregator agg;
            cout << agg.sum(t_s) << "\n";
        } else if (inp == "sum_visits") {
            VisitTableAggregator agg;
            cout << agg.sum(t_v) << "\n";
        } else if (inp == "mean_sessions") {
            SessionTableAggregator agg;
            cout << agg.mean(t_s) << "\n";
        } else if (inp == "mean_visits") {
            VisitTableAggregator agg;
            cout << agg.mean(t_v) << "\n";
        } else if (inp == "top_sessions") {
            size_t n = 0;
            cin >> n;
            SessionTableAggregator agg;
            auto sample = agg.top_n(t_s, n);
            sample_viewer.print(sample);
        } else if (inp == "top_visits") {
            size_t n = 0;
            cin >> n;
            VisitTableAggregator agg;
            auto sample = agg.top_n(t_v, n);
            sample_viewer.print(sample);
        } else if (inp == "find_session") {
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
            auto& it = t_s.find_record(rec);
            if (it == t_s.end()) {
                cout << "Not found\n";
            } else {
                TableSample sample;
                sample.add(*it);
                sample_viewer.print(sample);
            }
        } else if (inp == "find_visit") {
            DateTime d = read_();
            if (d == DateTime()) {
                continue;
            }
            unsigned int p = 0;
            cin >> p;
            int by_ab = 0;
            cin >> by_ab;
            Visit v(d, p, by_ab != 0);
            VisitRecord rec(v);
            auto& it = t_v.find_record(rec);
            if (it == t_v.end()) {
                cout << "Not found\n";
            } else {
                TableSample sample;
                sample.add(*it);
                sample_viewer.print(sample);
            }
        } else if (inp == "find_abonement") {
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
                AbonementRecord rec(ab);
                auto& it = t_a.find_record(rec);
                if (it == t_a.end()) {
                    cout << "Not found\n";
                } else {
                    TableSample sample;
                    sample.add(*it);
                    sample_viewer.print(sample);
                }
            } else if (kind == "year") {
                YearAbonement ab(d);
                AbonementRecord rec(ab);
                auto& it = t_a.find_record(rec);
                if (it == t_a.end()) {
                    cout << "Not found\n";
                } else {
                    TableSample sample;
                    sample.add(*it);
                    sample_viewer.print(sample);
                }
            }
        } else if (inp == "clear_sessions") {
            auto c = read_session_criterion();
            if (!c) {
                cout << "error\n";
                continue;
            }
            SessionTableCleaner cleaner;
            cleaner.remove_by(t_s, *c);
        } else if (inp == "clear_visits") {
            auto c = read_visit_criterion();
            if (!c) {
                cout << "error\n";
                continue;
            }
            VisitTableCleaner cleaner;
            cleaner.remove_by(t_v, *c);
        } else if (inp == "clear_abonements") {
            auto c = read_abonement_criterion();
            if (!c) {
                cout << "error\n";
                continue;
            }
            AbonementTableCleaner cleaner;
            cleaner.remove_by(t_a, *c);
        }
    }

    return 0;
}
