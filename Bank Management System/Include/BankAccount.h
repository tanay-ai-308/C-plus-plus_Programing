
#ifndef BANK_BANKACCOUNT_H
#define BANK_BANKACCOUNT_H

#include <cstdint>
#include <string>

enum class TransactionStatus
{
    TRANSACTION_SUCCESS,
    TRANSACTION_INVALID_AMOUNT,
    TRANSACTION_INSUFFICIENT_BALANCE,
    TRANSACTION_OVERFLOW
};

class BankAccount
{
private:

    uint64_t m_AccountNumber;
    std::string m_AccountHolderName;
    int64_t m_Balance;

protected:

    void SetBalance(int64_t balance);

public:

    BankAccount(
        uint64_t accountNumber,
        const std::string& accountHolderName,
        int64_t initialBalance
    );

    virtual ~BankAccount();

    TransactionStatus Deposit(int64_t amount);

    virtual TransactionStatus Withdraw(int64_t amount);

    int64_t GetBalance() const;

    uint64_t GetAccountNumber() const;

    const std::string& GetAccountHolderName() const;

    virtual void DisplayAccountDetails() const;

    virtual void CalculateInterest(double years) const = 0;
};

#endif
