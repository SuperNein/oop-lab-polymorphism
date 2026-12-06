#include "bank_product_collection.hpp"
#include "deposit.hpp"
#include "credit.hpp"
#include "card.hpp"

#include <gtest/gtest.h>
#include <sstream>
#include <utility>
#include <stdexcept>

TEST(BankProductCollectionTest, EmptyCollection) {
    BankProductCollection collection;

    EXPECT_TRUE(collection.empty());
    EXPECT_EQ(collection.size(), 0u);
    EXPECT_DOUBLE_EQ(collection.sum(), 0.0);
}

TEST(BankProductCollectionTest, AddAndDuplicate) {
    BankProductCollection collection;
    Card card(10000.0, 0.05);

    collection.add(card);
    collection.add(card);

    ASSERT_EQ(collection.size(), 2u);
    EXPECT_FALSE(collection.empty());

    EXPECT_EQ(collection[0], card);
    EXPECT_EQ(collection[1], card);

    EXPECT_NE(&collection[0], &collection[1]);
}

TEST(BankProductCollectionTest, AddIndependence) {
    BankProductCollection collection;
    Card card(10000.0, 0.05);

    collection.add(card);

    card = Card(20000.0, 0.05);

    ASSERT_EQ(collection.size(), 1u);

    EXPECT_NE(&collection[0], &card);
    EXPECT_NEAR(collection[0].metric(), 500.0, 1e-6);
    EXPECT_NEAR(card.metric(), 1000.0, 1e-6);
}

TEST(BankProductCollectionTest, Sum) {
    BankProductCollection collection;

    collection.add(Deposit(10000.0, 0.10, 1, false));
    collection.add(Credit(20000.0, 0.10, 2, false));
    collection.add(Card(10000.0, 0.05));

    EXPECT_EQ(collection.size(), 3u);
    EXPECT_NEAR(collection.sum(), 3500.0, 1e-6);
}

TEST(BankProductCollectionTest, DynamicCast) {
    BankProductCollection collection;

    collection.add(Deposit(10000.0, 0.10, 2, true));
    collection.add(Credit(20000.0, 0.10, 2, true));
    collection.add(Card(10000.0, 0.05));

    const BankProductCollection& view = collection;

    ASSERT_EQ(view.size(), 3u);

    const auto* deposit = dynamic_cast<const Deposit*>(&view[0]);
    const auto* credit = dynamic_cast<const Credit*>(&view[1]);
    const auto* card = dynamic_cast<const Card*>(&view[2]);

    ASSERT_NE(deposit, nullptr);
    ASSERT_NE(credit, nullptr);
    ASSERT_NE(card, nullptr);

    EXPECT_TRUE(deposit->isCumulative());
    EXPECT_TRUE(credit->isAnnuity());
    EXPECT_TRUE(card->hasCashback());

    EXPECT_EQ(dynamic_cast<const Credit*>(&view[0]), nullptr);
    EXPECT_EQ(dynamic_cast<const Card*>(&view[1]), nullptr);
    EXPECT_EQ(dynamic_cast<const Deposit*>(&view[2]), nullptr);
}

TEST(BankProductCollectionTest, Remove) {
    BankProductCollection collection;

    collection.add(Card(1000.0, 0.10));
    collection.add(Card(2000.0, 0.10));
    collection.add(Card(3000.0, 0.10));
    collection.add(Card(4000.0, 0.10));

    collection.remove(1);

    ASSERT_EQ(collection.size(), 3u);

    EXPECT_NEAR(collection[0].metric(), 100.0, 1e-6);
    EXPECT_NEAR(collection[1].metric(), 300.0, 1e-6);
    EXPECT_NEAR(collection[2].metric(), 400.0, 1e-6);

    collection.remove(0);
    collection.remove(1);

    ASSERT_EQ(collection.size(), 1u);
    EXPECT_NEAR(collection[0].metric(), 300.0, 1e-6);

    collection.remove(0);

    EXPECT_TRUE(collection.empty());
    EXPECT_DOUBLE_EQ(collection.sum(), 0.0);
}

TEST(BankProductCollectionTest, IndexOutOfRange) {
    BankProductCollection collection;

    EXPECT_THROW(collection[0], std::out_of_range);
    EXPECT_THROW(collection.remove(0), std::out_of_range);

    collection.add(Card(10000.0, 0.05));

    const BankProductCollection& view = collection;

    EXPECT_NO_THROW(collection[0]);
    EXPECT_NO_THROW(view[0]);

    EXPECT_THROW(collection[1], std::out_of_range);
    EXPECT_THROW(view[1], std::out_of_range);
    EXPECT_THROW(collection.remove(1), std::out_of_range);
}

TEST(BankProductCollectionTest, Clear) {
    BankProductCollection collection;

    collection.add(Deposit(10000.0, 0.10, 1, false));
    collection.add(Card(10000.0, 0.05));

    collection.clear();

    EXPECT_TRUE(collection.empty());
    EXPECT_EQ(collection.size(), 0u);
    EXPECT_DOUBLE_EQ(collection.sum(), 0.0);

    collection.clear();

    EXPECT_TRUE(collection.empty());

    collection.add(Card(20000.0, 0.05));

    EXPECT_EQ(collection.size(), 1u);
    EXPECT_NEAR(collection.sum(), 1000.0, 1e-6);
}

TEST(BankProductCollectionTest, CopyConstructor) {
    BankProductCollection original;

    original.add(Deposit(10000.0, 0.10, 1, false));
    original.add(Credit(20000.0, 0.10, 2, false));
    original.add(Card(10000.0, 0.05));

    BankProductCollection copy(original);

    ASSERT_EQ(copy.size(), original.size());
    EXPECT_DOUBLE_EQ(copy.sum(), original.sum());

    for (std::size_t i = 0; i < original.size(); ++i) {
        EXPECT_EQ(copy[i], original[i]);
        EXPECT_NE(&copy[i], &original[i]);
    }

    EXPECT_NE(dynamic_cast<Deposit*>(&copy[0]), nullptr);
    EXPECT_NE(dynamic_cast<Credit*>(&copy[1]), nullptr);
    EXPECT_NE(dynamic_cast<Card*>(&copy[2]), nullptr);

    std::istringstream input("20000 0.10 1 0");
    ASSERT_TRUE(static_cast<bool>(input >> copy[0]));

    EXPECT_NEAR(original[0].metric(), 1000.0, 1e-6);
    EXPECT_NEAR(copy[0].metric(), 2000.0, 1e-6);

    copy.remove(1);

    EXPECT_EQ(original.size(), 3u);
    EXPECT_EQ(copy.size(), 2u);
    EXPECT_NEAR(original.sum(), 3500.0, 1e-6);
    EXPECT_NEAR(copy.sum(), 2500.0, 1e-6);
}

TEST(BankProductCollectionTest, CopyAssignment) {
    BankProductCollection a;
    BankProductCollection b;

    a.add(Deposit(10000.0, 0.10, 1, false));
    b.add(Card(10000.0, 0.05));

    b = a;

    ASSERT_EQ(b.size(), a.size());

    EXPECT_EQ(a[0], b[0]);
    EXPECT_NE(&a[0], &b[0]);
    EXPECT_NE(dynamic_cast<Deposit*>(&b[0]), nullptr);

    b.clear();

    EXPECT_EQ(a.size(), 1u);
    EXPECT_TRUE(b.empty());
    EXPECT_NEAR(a.sum(), 1000.0, 1e-6);
}

TEST(BankProductCollectionTest, MoveConstructor) {
    BankProductCollection source;

    source.add(Card(10000.0, 0.05));

    const BankProduct* address = &source[0];

    BankProductCollection target(std::move(source));

    ASSERT_EQ(target.size(), 1u);

    EXPECT_EQ(&target[0], address);
    EXPECT_NEAR(target.sum(), 500.0, 1e-6);

    EXPECT_TRUE(source.empty());
    EXPECT_DOUBLE_EQ(source.sum(), 0.0);

    source.add(Card(20000.0, 0.05));

    EXPECT_EQ(source.size(), 1u);
    EXPECT_NEAR(source.sum(), 1000.0, 1e-6);
}

TEST(BankProductCollectionTest, MoveAssignment) {
    BankProductCollection source;
    BankProductCollection target;

    source.add(Deposit(10000.0, 0.10, 1, false));
    target.add(Card(10000.0, 0.05));

    const BankProduct* address = &source[0];

    target = std::move(source);

    ASSERT_EQ(target.size(), 1u);

    EXPECT_EQ(&target[0], address);
    EXPECT_NE(dynamic_cast<Deposit*>(&target[0]), nullptr);
    EXPECT_NEAR(target.sum(), 1000.0, 1e-6);

    EXPECT_TRUE(source.empty());

    source.add(Card(20000.0, 0.05));

    EXPECT_EQ(source.size(), 1u);
    EXPECT_NEAR(source.sum(), 1000.0, 1e-6);
}

TEST(BankProductCollectionTest, SelfAssignment) {
    BankProductCollection collection;

    collection.add(Card(10000.0, 0.05));

    BankProductCollection& alias = collection;

    collection = alias;

    EXPECT_EQ(collection.size(), 1u);
    EXPECT_NEAR(collection.sum(), 500.0, 1e-6);

    collection = std::move(alias);

    EXPECT_EQ(collection.size(), 1u);
    EXPECT_NEAR(collection.sum(), 500.0, 1e-6);
}

TEST(BankProductCollectionTest, Swap) {
    BankProductCollection a;
    BankProductCollection b;

    a.add(Deposit(10000.0, 0.10, 1, false));

    b.add(Card(10000.0, 0.05));
    b.add(Card(20000.0, 0.05));

    swap(a, b);

    EXPECT_EQ(a.size(), 2u);
    EXPECT_EQ(b.size(), 1u);

    EXPECT_NEAR(a.sum(), 1500.0, 1e-6);
    EXPECT_NEAR(b.sum(), 1000.0, 1e-6);
}

TEST(BankProductCollectionTest, CapacityGrowth) {
    BankProductCollection collection;

    for (int i = 1; i <= 4; ++i) {
        collection.add(Card(i * 1000.0, 0.10));
    }

    const BankProduct* address = &collection[0];

    collection.add(collection[0]);

    ASSERT_EQ(collection.size(), 5u);

    EXPECT_EQ(&collection[0], address);
    EXPECT_NE(&collection[0], &collection[4]);
    EXPECT_EQ(collection[0], collection[4]);

    EXPECT_NEAR(collection.sum(), 1100.0, 1e-6);
}

TEST(BankProductCollectionTest, StressTest) {
    BankProductCollection collection;

    for (int i = 0; i < 1000; ++i) {
        collection.add(Card(i, 0.5));
    }

    ASSERT_EQ(collection.size(), 1000u);
    EXPECT_DOUBLE_EQ(collection.sum(), 249750.0);

    for (std::size_t i = 0; i < collection.size(); ++i) {
        EXPECT_DOUBLE_EQ(collection[i].metric(), i * 0.5);
    }

    collection.clear();

    EXPECT_TRUE(collection.empty());
    EXPECT_DOUBLE_EQ(collection.sum(), 0.0);
}
