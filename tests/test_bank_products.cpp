#include "bank_product.hpp"
#include "deposit.hpp"
#include "credit.hpp"
#include "card.hpp"

#include <gtest/gtest.h>
#include <sstream>
#include <stdexcept>
#include <limits>
#include <type_traits>

static_assert(std::is_abstract_v<BankProduct>);
static_assert(std::has_virtual_destructor_v<BankProduct>);

TEST(BankProductTest, DefaultConstructor) {
    Deposit deposit;
    Credit credit;
    Card card;

    EXPECT_DOUBLE_EQ(deposit.metric(), 0.0);
    EXPECT_DOUBLE_EQ(credit.metric(), 0.0);
    EXPECT_DOUBLE_EQ(card.metric(), 0.0);

    EXPECT_FALSE(deposit.isCumulative());
    EXPECT_FALSE(credit.isAnnuity());
    EXPECT_FALSE(card.hasCashback());
}

TEST(DepositTest, Metric) {
    Deposit a(100000.0, 0.10, 2, false);
    Deposit b(100000.0, 0.10, 2, true);

    EXPECT_NEAR(a.metric(), 10000.0, 1e-6);
    EXPECT_NEAR(b.metric(), 10500.0, 1e-6);
}

TEST(DepositTest, IsCumulative) {
    Deposit a(100000.0, 0.10, 2, false);
    Deposit b(100000.0, 0.10, 2, true);

    EXPECT_FALSE(a.isCumulative());
    EXPECT_TRUE(b.isCumulative());
}

TEST(CreditTest, Metric) {
    Credit a(100000.0, 0.12, 2, false);
    Credit b(12000.0, 0.12, 1, true);

    EXPECT_NEAR(a.metric(), 12000.0, 1e-6);
    EXPECT_NEAR(b.metric(), 12794.23, 0.01);
}

TEST(CreditTest, ZeroInterestAnnuity) {
    Credit credit(120000.0, 0.0, 2, true);

    EXPECT_DOUBLE_EQ(credit.metric(), 60000.0);
}

TEST(CreditTest, IsAnnuity) {
    Credit a(100000.0, 0.12, 2, false);
    Credit b(100000.0, 0.12, 2, true);

    EXPECT_FALSE(a.isAnnuity());
    EXPECT_TRUE(b.isAnnuity());
}

TEST(CardTest, Metric) {
    Card card(50000.0, 0.05);

    EXPECT_NEAR(card.metric(), 2500.0, 1e-6);
}

TEST(CardTest, HasCashback) {
    Card a(50000.0, 0.0);
    Card b(50000.0, 0.05);

    EXPECT_FALSE(a.hasCashback());
    EXPECT_TRUE(b.hasCashback());
}

TEST(BankProductTest, Equality) {
    Deposit a(10000.0, 0.10, 1, false);
    Credit b(20000.0, 0.05, 2, false);
    Card c(10000.0, 0.05);

    EXPECT_TRUE(a == b);
    EXPECT_FALSE(a == c);
}

TEST(BankProductTest, FloatingPointEquality) {
    Card a(1.0, 0.1 + 0.2);
    Card b(1.0, 0.3);

    EXPECT_EQ(a, b);
}

TEST(BankProductTest, EpsilonComparison) {
    Card a(1.0, 1.0);
    Card close(1.0, 1.0 + 1e-8);
    Card different(1.0, 1.0 + 1e-5);

    EXPECT_EQ(a, close);
    EXPECT_FALSE(a == different);
}

TEST(BankProductTest, ConversionToDouble) {
    Deposit deposit(10000.0, 0.10, 1, false);
    Credit credit(20000.0, 0.10, 2, false);
    Card card(10000.0, 0.05);

    EXPECT_NEAR(static_cast<double>(deposit), 1000.0, 1e-6);
    EXPECT_NEAR(static_cast<double>(credit), 2000.0, 1e-6);
    EXPECT_NEAR(static_cast<double>(card), 500.0, 1e-6);
}

TEST(BankProductTest, Output) {
    Deposit deposit(1000.0, 0.10, 2, false);
    Credit credit(2000.0, 0.10, 2, false);
    Card card(1000.0, 0.05);

    std::ostringstream deposit_output;
    std::ostringstream credit_output;
    std::ostringstream card_output;

    deposit_output << deposit;
    credit_output << credit;
    card_output << card;

    EXPECT_EQ(deposit_output.str(),
        "Deposit: sum=1000 rate=0.1 years=2 cumulative=0 metric=100");

    EXPECT_EQ(credit_output.str(),
        "Credit: sum=2000 rate=0.1 years=2 annuity=0 metric=200");

    EXPECT_EQ(card_output.str(),
        "Card: spending=1000 rate=0.05 metric=50");
}

TEST(BankProductTest, Input) {
    Deposit deposit;
    Credit credit;
    Card card;

    std::istringstream deposit_input("100000 0.10 2 1");
    std::istringstream credit_input("100000 0.12 2 0");
    std::istringstream card_input("50000 0.05");

    ASSERT_TRUE(static_cast<bool>(deposit_input >> deposit));
    ASSERT_TRUE(static_cast<bool>(credit_input >> credit));
    ASSERT_TRUE(static_cast<bool>(card_input >> card));

    EXPECT_NEAR(deposit.metric(), 10500.0, 1e-6);
    EXPECT_NEAR(credit.metric(), 12000.0, 1e-6);
    EXPECT_NEAR(card.metric(), 2500.0, 1e-6);

    EXPECT_TRUE(deposit.isCumulative());
    EXPECT_FALSE(credit.isAnnuity());
    EXPECT_TRUE(card.hasCashback());
}

TEST(BankProductTest, InvalidInput) {
    Deposit deposit(1000.0, 0.10, 1, false);
    Credit credit(1000.0, 0.10, 1, false);
    Card card(1000.0, 0.10);

    std::istringstream deposit_input("2000 0.10 2 3");
    std::istringstream credit_input("2000 0.10 0 1");
    std::istringstream card_input("-1000 0.10");

    deposit_input >> deposit;
    credit_input >> credit;
    card_input >> card;

    EXPECT_TRUE(deposit_input.fail());
    EXPECT_TRUE(credit_input.fail());
    EXPECT_TRUE(card_input.fail());

    EXPECT_DOUBLE_EQ(deposit.metric(), 100.0);
    EXPECT_DOUBLE_EQ(credit.metric(), 100.0);
    EXPECT_DOUBLE_EQ(card.metric(), 100.0);

    EXPECT_FALSE(deposit.isCumulative());
    EXPECT_FALSE(credit.isAnnuity());
}

TEST(BankProductTest, ZeroValues) {
    Deposit deposit(0.0, 0.10, 1, true);
    Credit credit(0.0, 0.10, 1, true);
    Card card(0.0, 0.05);

    EXPECT_DOUBLE_EQ(deposit.metric(), 0.0);
    EXPECT_DOUBLE_EQ(credit.metric(), 0.0);
    EXPECT_DOUBLE_EQ(card.metric(), 0.0);
}

TEST(BankProductTest, InvalidConstructorArguments) {
    EXPECT_THROW(Deposit(-1000.0, 0.10, 1, false),
        std::invalid_argument);
    EXPECT_THROW(Deposit(1000.0, -0.10, 1, false),
        std::invalid_argument);
    EXPECT_THROW(Deposit(1000.0, 0.10, 0, false),
        std::invalid_argument);

    EXPECT_THROW(Credit(-1000.0, 0.10, 1, false),
        std::invalid_argument);
    EXPECT_THROW(Credit(1000.0, -0.10, 1, false),
        std::invalid_argument);
    EXPECT_THROW(Credit(1000.0, 0.10, -1, false),
        std::invalid_argument);

    EXPECT_THROW(Card(-1000.0, 0.05),
        std::invalid_argument);
    EXPECT_THROW(Card(1000.0, -0.05),
        std::invalid_argument);
}

TEST(BankProductTest, NonFiniteArguments) {
    const double inf = std::numeric_limits<double>::infinity();
    const double nan = std::numeric_limits<double>::quiet_NaN();

    EXPECT_THROW(Deposit(inf, 0.10, 1, false),
        std::invalid_argument);
    EXPECT_THROW(Deposit(1000.0, nan, 1, false),
        std::invalid_argument);

    EXPECT_THROW(Credit(nan, 0.10, 1, false),
        std::invalid_argument);
    EXPECT_THROW(Credit(1000.0, inf, 1, false),
        std::invalid_argument);

    EXPECT_THROW(Card(inf, 0.05),
        std::invalid_argument);
    EXPECT_THROW(Card(1000.0, nan),
        std::invalid_argument);
}
