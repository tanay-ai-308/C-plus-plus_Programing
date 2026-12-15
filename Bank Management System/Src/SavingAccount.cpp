
#include "SavingAccount.h"
#include "Bank.h"

#include <iostream>
#include <iomanip>
#include <stdexcept>
#include <cmath>

SavingAccount::SavingAccount(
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
            "Initial balance must be at least Rs. 1500"
        );
    }
}

SavingAccount::~SavingAccount() = default;

TransactionStatus SavingAccount::Withdraw(int64_t amount)
{
    if (amount <= 0)
    {
        return TransactionStatus::TRANSACTION_INVALID_AMOUNT;
    }

    if (GetBalance() < MINIMUM_BALANCE ||
        amount > GetBalance() - MINIMUM_BALANCE)
    {
        return TransactionStatus::TRANSACTION_INSUFFICIENT_BALANCE;
    }

    return BankAccount::Withdraw(amount);
}

void SavingAccount::CalculateInterest(double years) const
{
    if (!std::isfinite(years) || years < 0.0)
    {
        throw std::invalid_argument("Invalid calculation period");
    }

    double interestPaise =
        static_cast<double>(GetBalance()) *
        Bank::GetAnnualInterestRate() *
        years / 100.0;

    interestPaise = std::round(interestPaise);

    std::cout << std::fixed << std::setprecision(2);

    std::cout << "\nSaving Account Interest";
    std::cout << "\nAccount Number: " << GetAccountNumber();

    std::cout << "\nInterest Rate: "
              << Bank::GetAnnualInterestRate() << "%";

    std::cout << "\nInterest Earned: Rs. "
              << interestPaise / 100.0 << '\n';

    // Balance is not modified.
}
