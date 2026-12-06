#include "bank_product.hpp"
#include "bank_product_collection.hpp"
#include "deposit.hpp"
#include "credit.hpp"
#include "card.hpp"

#include <iostream>
#include <iomanip>
#include <sstream>

int main() {
    std::cout << std::fixed
              << std::setprecision(2)
              << std::boolalpha;

    BankProductCollection collection;

    collection.add(Deposit(100000.0, 0.10, 3, true));
    collection.add(Credit(500000.0, 0.12, 5, true));
    collection.add(Card(50000.0, 0.05));

    std::cout << "=== Bank products ===\n";

    for (std::size_t i = 0; i < collection.size(); ++i) {
        const BankProduct& product = collection[i];

        std::cout << product << '\n';

        std::cout << "Metric: "
                  << static_cast<double>(product) << '\n';

        if (const auto* deposit =
                dynamic_cast<const Deposit*>(&product)) {
            std::cout << "Cumulative: "
                      << deposit->isCumulative() << '\n';

        } else if (const auto* credit =
                       dynamic_cast<const Credit*>(&product)) {
            std::cout << "Annuity: "
                      << credit->isAnnuity() << '\n';

        } else if (const auto* card =
                       dynamic_cast<const Card*>(&product)) {
            std::cout << "Cashback: "
                      << card->hasCashback() << '\n';
        }

        std::cout << '\n';
    }

    std::cout << "Metric sum: "
              << collection.sum() << "\n\n";

    return 0;
}
