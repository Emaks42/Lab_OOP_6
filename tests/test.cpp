#include <gtest/gtest.h>
#include "../include/abonement.h"
#include "../include/criterion.h"
#include "../include/datetime.h"
#include "../include/record.h"
#include "../include/session.h"
#include "../include/table.h"
#include "../include/tables.h"
#include "../include/viewers.h"
#include "../include/visit.h"
#include <iostream>
#include <memory>
#include <sstream>
#include <string>
#include <utility>

TEST(DateTimeTests, DateTimeCreationTestBase)
{
    DateTime d = {1,1,1,1,1,1};
    ASSERT_TRUE(d.year() == 1);
    ASSERT_TRUE(d.month() == 1);
    ASSERT_TRUE(d.day() == 1);
    ASSERT_TRUE(d.hour() == 1);
    ASSERT_TRUE(d.minute() == 1);
    ASSERT_TRUE(d.second() == 1);
}

TEST(DateTimeTests, DateTimeCreationTestIncorrect)
{
    EXPECT_THROW(DateTime(-1,1,1,1,1,1), std::invalid_argument);
    EXPECT_THROW(DateTime(1,-1,1,1,1,1), std::invalid_argument);
    EXPECT_THROW(DateTime(1,13,1,1,1,1), std::invalid_argument);
    EXPECT_THROW(DateTime(1,1,-1,1,1,1), std::invalid_argument);
    EXPECT_THROW(DateTime(1,1,1,-1,1,1), std::invalid_argument);
    EXPECT_THROW(DateTime(1,1,1,67,1,1), std::invalid_argument);
    EXPECT_THROW(DateTime(1,1,1,1,-1,1), std::invalid_argument);
    EXPECT_THROW(DateTime(1,1,1,1,67,1), std::invalid_argument);
    EXPECT_THROW(DateTime(1,1,1,1,1,-1), std::invalid_argument);
    EXPECT_THROW(DateTime(1,1,1,1,1,67), std::invalid_argument);
}

TEST(DateTimeTests, DateTimeComparsionTest)
{
    DateTime d1 = {1,1,1,1,1,1};
    DateTime d2 = {1,1,1,1,1,2};
    ASSERT_TRUE(d1 == d1);
    ASSERT_TRUE(d1 < d2);
}

TEST(VisitTests, VisitCreationTest)
{
    DateTime d1 = {1,1,1,1,1,1};
    Visit v = Visit(d1, 10, false);

    ASSERT_TRUE(v.time() == d1);
    ASSERT_TRUE(v.price() == 10);
    ASSERT_TRUE(!v.is_by_abonement());
}

TEST(VisitTests, VisitComparsionTest)
{
    DateTime d1 = {1,1,1,1,1,1};
    Visit v1 = Visit(d1, 10, false);
    DateTime d2 = {1,1,1,1,1,2};
    Visit v2 = Visit(d2, 10, false);

    ASSERT_FALSE(v1 == v2);
    ASSERT_TRUE(v1 == v1);
}

TEST(SessionTests, SessionCreationTest)
{
    DateTime d = {1,1,1,1,1,1};

    Session s(d, 100, false);

    ASSERT_TRUE(s.time() == d);
    ASSERT_TRUE(s.price() == 100);
    ASSERT_TRUE(!s.allowed_abonement());
}

TEST(SessionTests, SessionComparsionTest)
{
    DateTime d = {1,1,1,1,1,1};

    Session s1(d, 100, false);
    Session s2(d, 200, false);

    ASSERT_TRUE(s1 < s2);
}

TEST(SessionTests, SessionVisitingTest)
{
    DateTime d = {1,1,1,1,1,2};

    Session s(d, 100, false);

    Visit v1 = s.add_visit(nullptr);

    ASSERT_TRUE(v1.price() == 100);
    ASSERT_TRUE(v1.time() == d);
    ASSERT_TRUE(!v1.is_by_abonement());

    DateTime d_ = {1,1,1,1,1,1};

    MonthAbonement a(d_);

    Visit v2 = s.add_visit(&a);

    ASSERT_TRUE(v2.price() == 100);
    ASSERT_TRUE(v2.time() == d);
    ASSERT_TRUE(v2.is_by_abonement());

    ASSERT_TRUE(s.visit_times() == 2);
}

TEST(SessionTableTests, SessionCreationTest)
{
    SessionTable t;

    ASSERT_TRUE(t.size() == 0);
}

TEST(SessionTableTests, SessionAddTest)
{
    SessionTable t;

    DateTime d = {1,1,1,1,1,1};

    Session s(d, 100, false);

    SessionRecord r(s);

    t.add_record(r);

    ASSERT_TRUE(t.size() == 1);
}

TEST(SessionTableTests, SessionFindTest)
{
    SessionTable t;

    DateTime d = {1,1,1,1,1,1};

    Session s(d, 100, false);

    SessionRecord r(s);

    t.add_record(r);

    ASSERT_TRUE(t.size() == 1);

    ASSERT_FALSE(t.end() == t.find_record(r));
}

TEST(VisitTableTests, VisitCreationTest)
{
    VisitTable t;

    ASSERT_TRUE(t.size() == 0);
}

TEST(VisitTableTests, VisitAddTest)
{
    VisitTable t;

    DateTime d = {1,1,1,1,1,1};

    Visit s(d, 100, false);

    VisitRecord r(s);

    t.add_record(r);

    ASSERT_TRUE(t.size() == 1);
}

TEST(VisitTableTests, VisitFindTest)
{
    VisitTable t;

    DateTime d = {1,1,1,1,1,1};

    Visit s(d, 100, false);

    VisitRecord r(s);

    t.add_record(r);

    ASSERT_TRUE(t.size() == 1);

    ASSERT_FALSE(t.end() == t.find_record(r));
}

TEST(AbonementTableTests, AbonementCreationTest)
{
    AbonementTable t;

    ASSERT_TRUE(t.size() == 0);
}

TEST(DateTimeExtraTests, DefaultValidationOrderingAndCopyTest)
{
    DateTime d;
    EXPECT_EQ(d.year(), 0u);
    EXPECT_EQ(d.month(), 1u);

    EXPECT_NO_THROW(DateTime(2024, 2, 29, 23, 59, 59));
    EXPECT_THROW(DateTime(2024, 2, 30, 0, 0, 0), std::invalid_argument);
    EXPECT_THROW(DateTime(2023, 2, 29, 0, 0, 0), std::invalid_argument);

    DateTime a(2025, 1, 1, 0, 0, 0);
    DateTime b(2024, 12, 31, 23, 59, 59);
    EXPECT_TRUE(b < a);
    EXPECT_FALSE(b > a);
    EXPECT_TRUE(a > b);
    EXPECT_FALSE(a < b);
    EXPECT_FALSE(a == b);

    DateTime c(a);
    EXPECT_TRUE(c == a);
    DateTime assigned;
    assigned = b;
    EXPECT_TRUE(assigned == b);
}

TEST(VisitExtraTests, CopyMoveAssignment)
{
    DateTime d(2024, 1, 1, 10, 0, 0);
    Visit v(d, 50, true);

    Visit copy(v);
    EXPECT_TRUE(copy == v);

    Visit assigned;
    assigned = v;
    EXPECT_TRUE(assigned == v);

    Visit moved(std::move(copy));
    EXPECT_TRUE(moved == v);

    Visit move_assigned;
    move_assigned = std::move(assigned);
    EXPECT_TRUE(move_assigned == v);
}

TEST(SessionExtraTests, CopyMoveAssignmentAndExpirationTest)
{
    DateTime d(2024, 1, 1, 10, 0, 0);
    Session s(d, 100, true);

    Session copy(s);
    EXPECT_TRUE(copy == s);

    Session assigned;
    assigned = s;
    EXPECT_TRUE(assigned == s);

    Session moved(std::move(copy));
    EXPECT_TRUE(moved == s);

    Session move_assigned;
    move_assigned = std::move(assigned);
    EXPECT_TRUE(move_assigned == s);

    DateTime start(2024, 1, 1, 10, 0, 0);
    Session current(DateTime(2024, 1, 20, 0, 0, 0), 100, true);
    MonthAbonement active(start);
    Visit visit = current.add_visit(&active);
    EXPECT_TRUE(visit.is_by_abonement());
    EXPECT_EQ(current.visit_times(), std::size_t{1});

    MonthAbonement expired(DateTime(2023, 1, 1, 0, 0, 0));
    EXPECT_THROW(current.add_visit(&expired), std::invalid_argument);
}

TEST(AbonementExtraTests, ExpirationEqualityAndCloneTest)
{
    DateTime start(2024, 1, 31, 12, 0, 0);
    MonthAbonement month(start);
    EXPECT_TRUE(month.start_time() == start);
    EXPECT_FALSE(month.is_expried(DateTime(2024, 2, 29, 11, 59, 59)));
    EXPECT_TRUE(month.is_expried(DateTime(2024, 2, 29, 12, 0, 0)));
    EXPECT_TRUE(month.is_expried(DateTime(2024, 3, 1, 0, 0, 0)));

    DateTime leap_start(2024, 2, 29, 0, 0, 0);
    YearAbonement year(leap_start);
    EXPECT_TRUE(year.start_time() == leap_start);
    EXPECT_FALSE(year.is_expried(DateTime(2025, 2, 27, 23, 59, 59)));
    EXPECT_TRUE(year.is_expried(DateTime(2025, 2, 28, 0, 0, 0)));

    MonthAbonement month_same(start);
    MonthAbonement month_other(DateTime(2024, 2, 1, 0, 0, 0));
    EXPECT_TRUE(month == month_same);
    EXPECT_FALSE(month == month_other);

    auto month_clone = month.clone();
    ASSERT_TRUE(month_clone != nullptr);
    EXPECT_TRUE(*month_clone == month);
    EXPECT_TRUE(dynamic_cast<MonthAbonement*>(month_clone.get()) != nullptr);

    auto year_clone = year.clone();
    ASSERT_TRUE(year_clone != nullptr);
    EXPECT_TRUE(*year_clone == year);
    EXPECT_TRUE(dynamic_cast<YearAbonement*>(year_clone.get()) != nullptr);

    MonthAbonement default_month;
    EXPECT_EQ(default_month.start_time().year(), 1u);
}

TEST(CriterionTests, PriceVisitCountAndAllTest)
{
    DateTime d(2024, 1, 1, 10, 0, 0);
    Session s(d, 500, true);
    SessionRecord sr(s);

    PriceCriterion p500(500);
    PriceCriterion p100(100);
    EXPECT_TRUE(p500.check_record(sr));
    EXPECT_FALSE(p100.check_record(sr));

    VisitCountCriterion vc0(0);
    VisitCountCriterion vc1(1);
    EXPECT_TRUE(vc0.check_record(sr));
    EXPECT_FALSE(vc1.check_record(sr));

    s.add_visit(nullptr);
    SessionRecord sr_after_visit(s);
    EXPECT_FALSE(vc0.check_record(sr_after_visit));
    EXPECT_TRUE(vc1.check_record(sr_after_visit));

    AllCriterion all;
    EXPECT_TRUE(all.check_record(sr));

    Visit v(d, 500, false);
    VisitRecord vr(v);
    EXPECT_TRUE(p500.check_record(vr));
    EXPECT_FALSE(p100.check_record(vr));
    EXPECT_FALSE(vc0.check_record(vr));

    MonthAbonement ab(d);
    AbonementRecord ar(ab);
    EXPECT_FALSE(p500.check_record(ar));
    EXPECT_FALSE(vc0.check_record(ar));
    EXPECT_TRUE(all.check_record(ar));
}

TEST(TableExtraTests, SessionTableCrudCopyAndIterationTest)
{
    SessionTable t;
    DateTime d1(2024, 1, 1, 0, 0, 0);
    DateTime d2(2024, 1, 2, 0, 0, 0);
    Session s1(d1, 100, false);
    Session s2(d2, 200, true);

    EXPECT_TRUE(t.add_record(SessionRecord(s1)));
    EXPECT_TRUE(t.add_record(SessionRecord(s2)));
    EXPECT_FALSE(t.add_record(SessionRecord(s1)));
    EXPECT_EQ(t.size(), std::size_t{2});

    auto& found = t.find_record(SessionRecord(s1));
    auto& end = t.end();
    EXPECT_FALSE(found == end);
    EXPECT_TRUE(found == t.find_record(SessionRecord(s1)));

    std::size_t count = 0;
    for (auto& it = t.begin(); !(it == end); ++it) {
        ++count;
        const Record& r = *it;
        auto* sr = dynamic_cast<const SessionRecord*>(&r);
        ASSERT_NE(sr, nullptr);
        const Session* sp = static_cast<const Session*>(sr->get_data());
        ASSERT_NE(sp, nullptr);
    }
    EXPECT_EQ(count, std::size_t{2});

    Session s1b(d1, 150, false);
    EXPECT_TRUE(t.edit_record(SessionRecord(s1), SessionRecord(s1b)));
    EXPECT_TRUE(t.find_record(SessionRecord(s1)) == t.end());
    EXPECT_FALSE(t.find_record(SessionRecord(s1b)) == t.end());

    SessionTable copy(t);
    EXPECT_EQ(copy.size(), std::size_t{2});
    EXPECT_FALSE(copy.find_record(SessionRecord(s1b)) == copy.end());

    SessionTable assigned;
    assigned = copy;
    EXPECT_EQ(assigned.size(), std::size_t{2});

    SessionTable moved(std::move(copy));
    EXPECT_EQ(moved.size(), std::size_t{2});

    EXPECT_TRUE(t.remove_record(SessionRecord(s1b)));
    EXPECT_EQ(t.size(), std::size_t{1});
    EXPECT_FALSE(t.remove_record(SessionRecord(s1b)));
}

TEST(TableExtraTests, VisitTableCrudCopyAndIterationTest)
{
    VisitTable t;
    DateTime d1(2024, 1, 1, 0, 0, 0);
    DateTime d2(2024, 1, 2, 0, 0, 0);
    Visit v1(d1, 10, false);
    Visit v2(d2, 20, true);

    EXPECT_TRUE(t.add_record(VisitRecord(v1)));
    EXPECT_TRUE(t.add_record(VisitRecord(v2)));
    EXPECT_EQ(t.size(), std::size_t{2});

    auto& found = t.find_record(VisitRecord(v1));
    auto& end = t.end();
    EXPECT_FALSE(found == end);
    Visit missing(d1, 999, false);
    EXPECT_TRUE(t.find_record(VisitRecord(missing)) == end);

    std::size_t count = 0;
    for (auto& it = t.begin(); !(it == end); ++it) {
        ++count;
        const Record& r = *it;
        auto* vr = dynamic_cast<const VisitRecord*>(&r);
        ASSERT_NE(vr, nullptr);
        ASSERT_NE(static_cast<const Visit*>(vr->get_data()), nullptr);
    }
    EXPECT_EQ(count, std::size_t{2});

    Visit v1b(d1, 15, false);
    EXPECT_TRUE(t.edit_record(VisitRecord(v1), VisitRecord(v1b)));
    EXPECT_TRUE(t.find_record(VisitRecord(v1)) == t.end());
    EXPECT_FALSE(t.find_record(VisitRecord(v1b)) == t.end());

    VisitTable copy(t);
    EXPECT_EQ(copy.size(), std::size_t{2});
    VisitTable assigned;
    assigned = copy;
    EXPECT_EQ(assigned.size(), std::size_t{2});

    EXPECT_TRUE(t.remove_record(VisitRecord(v1b)));
    EXPECT_EQ(t.size(), std::size_t{1});
    EXPECT_FALSE(t.remove_record(VisitRecord(v1b)));
}

TEST(TableExtraTests, AbonementTableCrudCopyAndIterationTest)
{
    AbonementTable t;
    MonthAbonement m1(DateTime(2024, 1, 1, 0, 0, 0));
    YearAbonement y1(DateTime(2024, 6, 1, 0, 0, 0));

    EXPECT_TRUE(t.add_record(AbonementRecord(m1)));
    EXPECT_TRUE(t.add_record(AbonementRecord(y1)));
    EXPECT_EQ(t.size(), std::size_t{2});

    EXPECT_FALSE(t.find_record(AbonementRecord(m1)) == t.end());
    MonthAbonement missing(DateTime(2024, 2, 1, 0, 0, 0));
    EXPECT_TRUE(t.find_record(AbonementRecord(missing)) == t.end());

    std::size_t count = 0;
    for (auto& it = t.begin(); !(it == t.end()); ++it) {
        ++count;
        const Record& r = *it;
        ASSERT_NE(dynamic_cast<const AbonementRecord*>(&r), nullptr);
    }
    EXPECT_EQ(count, std::size_t{2});

    MonthAbonement m1b(DateTime(2024, 3, 1, 0, 0, 0));
    EXPECT_TRUE(t.edit_record(AbonementRecord(m1), AbonementRecord(m1b)));
    EXPECT_TRUE(t.find_record(AbonementRecord(m1)) == t.end());
    EXPECT_FALSE(t.find_record(AbonementRecord(m1b)) == t.end());

    AbonementTable copy(t);
    EXPECT_EQ(copy.size(), std::size_t{2});
    EXPECT_TRUE(t.remove_record(AbonementRecord(y1)));
    EXPECT_EQ(t.size(), std::size_t{1});
    EXPECT_FALSE(t.remove_record(AbonementRecord(y1)));
}

TEST(TableSampleTests, AddIndexCopyAndMoveTest)
{
    TableSample sample;
    EXPECT_EQ(sample.size(), std::size_t{0});
    EXPECT_THROW(sample[0], std::out_of_range);

    DateTime d(2024, 1, 1, 0, 0, 0);
    Session s(d, 100, false);
    sample.add(SessionRecord(s));
    EXPECT_EQ(sample.size(), std::size_t{1});
    auto* sr = dynamic_cast<const SessionRecord*>(&sample[0]);
    ASSERT_NE(sr, nullptr);
    const Session* sp = static_cast<const Session*>(sr->get_data());
    ASSERT_NE(sp, nullptr);
    EXPECT_TRUE(*sp == s);
    EXPECT_THROW(sample[1], std::out_of_range);

    TableSample copy(sample);
    EXPECT_EQ(copy.size(), std::size_t{1});
    TableSample moved(std::move(copy));
    EXPECT_EQ(moved.size(), std::size_t{1});
}

TEST(SelectorAndCleanerTests, SessionVisitAndAbonementTest)
{
    SessionTable sessions;
    sessions.add_record(SessionRecord(Session(DateTime(2024, 1, 1, 0, 0, 0), 100, false)));
    sessions.add_record(SessionRecord(Session(DateTime(2024, 1, 2, 0, 0, 0), 200, false)));
    sessions.add_record(SessionRecord(Session(DateTime(2024, 1, 3, 0, 0, 0), 100, true)));

    SessionTableSelector session_selector;
    PriceCriterion price100(100);
    EXPECT_EQ(session_selector.count_by(sessions, price100), std::size_t{2});
    auto session_sample = session_selector.select_by(sessions, price100);
    EXPECT_EQ(session_sample.size(), std::size_t{2});
    AllCriterion all;
    EXPECT_EQ(session_selector.count_by(sessions, all), std::size_t{3});

    SessionTableCleaner session_cleaner;
    session_cleaner.remove_by(sessions, price100);
    EXPECT_EQ(sessions.size(), std::size_t{1});
    EXPECT_EQ(session_selector.count_by(sessions, price100), std::size_t{0});

    VisitTable visits;
    visits.add_record(VisitRecord(Visit(DateTime(2024, 1, 1, 0, 0, 0), 100, false)));
    visits.add_record(VisitRecord(Visit(DateTime(2024, 1, 2, 0, 0, 0), 200, false)));
    visits.add_record(VisitRecord(Visit(DateTime(2024, 1, 3, 0, 0, 0), 100, true)));

    VisitTableSelector visit_selector;
    EXPECT_EQ(visit_selector.count_by(visits, price100), std::size_t{2});
    auto visit_sample = visit_selector.select_by(visits, price100);
    EXPECT_EQ(visit_sample.size(), std::size_t{2});
    VisitTableCleaner visit_cleaner;
    visit_cleaner.remove_by(visits, price100);
    EXPECT_EQ(visits.size(), std::size_t{1});

    AbonementTable abonements;
    MonthAbonement m1(DateTime(2024, 1, 1, 0, 0, 0));
    YearAbonement y1(DateTime(2024, 6, 1, 0, 0, 0));
    abonements.add_record(AbonementRecord(m1));
    abonements.add_record(AbonementRecord(y1));

    AbonementTableSelector abonement_selector;
    EXPECT_EQ(abonement_selector.count_by(abonements, all), std::size_t{2});
    auto abonement_sample = abonement_selector.select_by(abonements, all);
    EXPECT_EQ(abonement_sample.size(), std::size_t{2});
    AbonementTableCleaner abonement_cleaner;
    abonement_cleaner.remove_by(abonements, all);
    EXPECT_EQ(abonements.size(), std::size_t{0});
}

TEST(AggregatorTests, SessionAndVisitSumMeanTopNTest)
{
    SessionTable sessions;
    sessions.add_record(SessionRecord(Session(DateTime(2024, 1, 1, 0, 0, 0), 100, false)));
    sessions.add_record(SessionRecord(Session(DateTime(2024, 1, 2, 0, 0, 0), 300, false)));
    sessions.add_record(SessionRecord(Session(DateTime(2024, 1, 3, 0, 0, 0), 200, false)));

    SessionTableAggregator session_agg;
    EXPECT_EQ(session_agg.sum(sessions), 600u);
    EXPECT_EQ(session_agg.mean(sessions), 200u);

    auto top_sessions = session_agg.top_n(sessions, 2);
    ASSERT_EQ(top_sessions.size(), std::size_t{2});
    unsigned int top_sessions_sum = 0;
    for (std::size_t i = 0; i < top_sessions.size(); ++i) {
        const SessionRecord* sr = dynamic_cast<const SessionRecord*>(&top_sessions[i]);
        ASSERT_NE(sr, nullptr);
        const Session* sp = static_cast<const Session*>(sr->get_data());
        ASSERT_NE(sp, nullptr);
        top_sessions_sum += sp->price();
    }
    EXPECT_EQ(top_sessions_sum, 500u);

    SessionTable empty_sessions;
    EXPECT_EQ(session_agg.sum(empty_sessions), 0u);
    EXPECT_EQ(session_agg.mean(empty_sessions), 0u);
    EXPECT_EQ(session_agg.top_n(empty_sessions, 2).size(), std::size_t{0});

    VisitTable visits;
    visits.add_record(VisitRecord(Visit(DateTime(2024, 1, 1, 0, 0, 0), 10, false)));
    visits.add_record(VisitRecord(Visit(DateTime(2024, 1, 2, 0, 0, 0), 50, false)));
    visits.add_record(VisitRecord(Visit(DateTime(2024, 1, 3, 0, 0, 0), 30, false)));

    VisitTableAggregator visit_agg;
    EXPECT_EQ(visit_agg.sum(visits), 90u);
    EXPECT_EQ(visit_agg.mean(visits), 30u);

    auto top_visits = visit_agg.top_n(visits, 2);
    ASSERT_EQ(top_visits.size(), std::size_t{2});
    unsigned int top_visits_sum = 0;
    for (std::size_t i = 0; i < top_visits.size(); ++i) {
        auto* vr = dynamic_cast<const VisitRecord*>(&top_visits[i]);
        ASSERT_NE(vr, nullptr);
        const Visit* vp = static_cast<const Visit*>(vr->get_data());
        ASSERT_NE(vp, nullptr);
        top_visits_sum += vp->price();
    }
    EXPECT_EQ(top_visits_sum, 80u);

    VisitTable empty_visits;
    EXPECT_EQ(visit_agg.sum(empty_visits), 0u);
    EXPECT_EQ(visit_agg.mean(empty_visits), 0u);
}

TEST(ViewerTests, StreamAndConsoleOutputTest)
{
    DateTime d(2024, 2, 1, 12, 30, 45);
    std::ostringstream out;

    out << d;
    EXPECT_NE(out.str().find("1.2.2024 12:30:45"), std::string::npos);

    out.str("");
    out.clear();
    Session s(d, 100, true);
    s.add_visit(nullptr);
    out << s;
    EXPECT_NE(out.str().find("Allowed abonement"), std::string::npos);

    out.str("");
    out.clear();
    Visit v(d, 50, false);
    out << v;
    EXPECT_NE(out.str().find("Visit:"), std::string::npos);

    out.str("");
    out.clear();
    MonthAbonement month(d);
    out << month;
    EXPECT_NE(out.str().find("Month abonement:"), std::string::npos);

    out.str("");
    out.clear();
    YearAbonement year(d);
    out << year;
    EXPECT_NE(out.str().find("Year abonement:"), std::string::npos);

    SessionTable sessions;
    sessions.add_record(SessionRecord(s));
    out.str("");
    out.clear();
    TableViewer table_viewer(out);
    table_viewer.print(sessions);
    EXPECT_NE(out.str().find("Table (1 records):"), std::string::npos);
    EXPECT_NE(out.str().find("Session:"), std::string::npos);

    out.str("");
    out.clear();
    VisitTable visits;
    visits.add_record(VisitRecord(v));
    table_viewer.print(visits);
    EXPECT_NE(out.str().find("Visit:"), std::string::npos);

    out.str("");
    out.clear();
    AbonementTable abonements;
    abonements.add_record(AbonementRecord(month));
    table_viewer.print(abonements);
    EXPECT_NE(out.str().find("Month abonement:"), std::string::npos);

    out.str("");
    out.clear();
    TableSample sample;
    sample.add(SessionRecord(s));
    TableSampleViewer sample_viewer(out);
    sample_viewer.print(sample);
    EXPECT_NE(out.str().find("Sample (1 records):"), std::string::npos);
    EXPECT_NE(out.str().find("Session:"), std::string::npos);

    out.str("");
    out.clear();
    out << sessions;
    EXPECT_NE(out.str().find("Table(size=1)"), std::string::npos);
}
