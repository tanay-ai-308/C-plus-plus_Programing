
#include "BankAdministrator.h"

#include <stdexcept>

BankAdministrator::BankAdministrator(
    const std::string& password
)
    : m_AdminPassword(password)
{
    if (password.empty())
    {
        throw std::invalid_argument("Admin password cannot be empty");
    }
}

bool BankAdministrator::UpdateInterestRate(
    const std::string& password,
    double newRate
)
{
    if (password != m_AdminPassword)
    {
        return false;
    }

    return Bank::SetAnnualInterestRate(newRate);
}
