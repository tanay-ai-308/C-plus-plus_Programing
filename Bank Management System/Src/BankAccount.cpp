
#include "BankAccount.h"

#include <iostream>
#include <stdexcept>
#include <limits>

BankAccount::BankAccount(
    uint64_t accountNumber,
    const std::string& accountHolderName,
    int64_t initialBalance
)
    : m_AccountNumber(accountNumber),
      m_AccountHolderName(accountHolderName),
      m_Balance(initialBalance)
{
    if (accountNumber == 0)
    {
        throw std::invalid_argument("Invalid account number");
    }

    if (accountHolderName.empty())
    {
        throw std::invalid_argument("Account holder name cannot be empty");
    }

    if (initialBalance < 0)
    {
        throw std::invalid_argument("Initial balance cannot be negative");
    }
}

BankAccount::~BankAccount() = default;

TransactionStatus BankAccount::Deposit(int64_t amount)
{
    if (amount <= 0)
    {
        return TransactionStatus::TRANSACTION_INVALID_AMOUNT;
    }

    if (amount > (std::numeric_limits<int64_t>::max)() - m_Balance)
    {
        return TransactionStatus::TRANSACTION_OVERFLOW;
    }

    m_Balance += amount;

    return TransactionStatus::TRANSACTION_SUCCESS;
}

TransactionStatus BankAccount::Withdraw(int64_t amount)
{
    if (amount <= 0)
    {
        return TransactionStatus::TRANSACTION_INVALID_AMOUNT;
    }

    if (amount > m_Balance)
    {
        return TransactionStatus::TRANSACTION_INSUFFICIENT_BALANCE;
    }

    m_Balance -= amount;

    return TransactionStatus::TRANSACTION_SUCCESS;
}

int64_t BankAccount::GetBalance() const
{
    return m_Balance;
}

uint64_t BankAccount::GetAccountNumber() const
{
    return m_AccountNumber;
}

const std::string& BankAccount::GetAccountHolderName() const
{
    return m_AccountHolderName;
}

void BankAccount::SetBalance(int64_t balance)
{
    m_Balance = balance;
}

void BankAccount::DisplayAccountDetails() const
{
    std::cout << "\nAccount Holder: " << m_AccountHolderName;
    std::cout << "\nAccount Number: " << m_AccountNumber;
    std::cout << "\nAccount Balance: "
              << m_Balance / 100 << "."
              << (m_Balance % 100 < 10 ? "0" : "")
              << m_Balance % 100 << " INR\n";
}
