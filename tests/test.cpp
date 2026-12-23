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