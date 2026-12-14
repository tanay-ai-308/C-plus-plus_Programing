
#ifndef BANK_CURRENTACCOUNT_H
#define BANK_CURRENTACCOUNT_H

#include "BankAccount.h"

class CurrentAccount : public BankAccount
{
private:

    static constexpr int64_t MINIMUM_BALANCE = 500000;

    static constexpr int64_t OVERDRAFT_LIMIT = 1000000;

public:

    CurrentAccount(
        uint64_t accountNumber,
        const std::string& accountHolderName,
        int64_t initialBalance
    );

    ~CurrentAccount() override;

    TransactionStatus Withdraw(int64_t amount) override;

    void CalculateInterest(double years) const override;
};

#endif
