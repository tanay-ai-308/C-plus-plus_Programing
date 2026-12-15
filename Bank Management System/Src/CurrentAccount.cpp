
#include "CurrentAccount.h"

#include <iostream>
#include <stdexcept>
#include <limits>

CurrentAccount::CurrentAccount(
    uint64_t accountNumber,
    const std::string& accountHolderName,
    int64_t initialBalance
)
    : BankAccount(
        accountNumber,
        accountHolderName,
        initialBalance
      )
{
    if (initialBalance < MINIMUM_BALANCE)
    {
        throw std::invalid_argument(
            "Initial balance must be at least Rs. 5000"
        );
    }
}

CurrentAccount::~CurrentAccount() = default;

TransactionStatus CurrentAccount::Withdraw(int64_t amount)
{
    if (amount <= 0)
    {
        return TransactionStatus::TRANSACTION_INVALID_AMOUNT;
    }

    const int64_t currentBalance = GetBalance();

    // Calculate the lowest permitted balance.
    const int64_t lowestBalance = -OVERDRAFT_LIMIT;

    if (currentBalance < lowestBalance ||
        amount > currentBalance - lowestBalance)
    {
        return TransactionStatus::TRANSACTION_INSUFFICIENT_BALANCE;
    }

    SetBalance(currentBalance - amount);

    return TransactionStatus::TRANSACTION_SUCCESS;
}

void CurrentAccount::CalculateInterest(double years) const
{
    (void)years;

    std::cout << "\nCurrent accounts do not earn interest.\n";
}
