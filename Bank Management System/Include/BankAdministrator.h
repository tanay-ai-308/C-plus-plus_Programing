
#ifndef BANK_BANKADMINISTRATOR_H
#define BANK_BANKADMINISTRATOR_H

#include "Bank.h"

class BankAdministrator
{
private:

    std::string m_AdminPassword;

public:

    explicit BankAdministrator(const std::string& password);

    bool UpdateInterestRate(
        const std::string& password,
        double newRate
    );
};

#endif
