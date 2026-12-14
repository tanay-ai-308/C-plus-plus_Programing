
#ifndef BANK_SAVINGACCOUNT_H
#define BANK_SAVINGACCOUNT_H

#include "BankAccount.h"

class SavingAccount : public BankAccount
{
private:

    static constexpr int64_t MINIMUM_BALANCE = 150000;

public:

    SavingAccount(
        uint64_t accountNumber,
        const std::string& accountHolderName,
        int64_t initialBalance
    );

    ~SavingAccount() override;

    TransactionStatus Withdraw(int64_t amount) override;

    void CalculateInterest(double years) const override;
};

#endif
