
#include "Bank.h"

#include <iostream>
#include <stdexcept>

double Bank::m_AnnualInterestRate = 0.0;

Bank::Bank(
    unsigned int bankID,
    const std::string& bankName,
    double annualInterestRate
)
    : m_BankID(bankID),
      m_BankName(bankName)
{
    if (bankID == 0 || bankName.empty())
    {
        throw std::invalid_argument("Invalid bank details");
    }

    if (!SetAnnualInterestRate(annualInterestRate))
    {
        throw std::invalid_argument("Invalid annual interest rate");
    }
}

Bank::~Bank() = default;

double Bank::GetAnnualInterestRate()
{
    return m_AnnualInterestRate;
}

bool Bank::SetAnnualInterestRate(double rate)
{
    if (rate < 0.0 || rate > 100.0)
    {
        return false;
    }

    m_AnnualInterestRate = rate;

    return true;
}

void Bank::AddBranch(const Branch& branch)
{
    if (IsBranchExists(branch.GetBranchID()))
    {
        throw std::invalid_argument("Branch ID already exists!");
    }

    m_Branches.push_back(branch);
}

void Bank::DisplayBankDetails() const
{
    std::cout << "\nBank ID: " << m_BankID;
    std::cout << "\nBank Name: " << m_BankName;
    std::cout << "\nAnnual Interest Rate: "
              << m_AnnualInterestRate << "%";

    std::cout << "\nTotal Branches: "
              << m_Branches.size() << '\n';
}

void Bank::DisplayAllBranches() const
{
    for (const Branch& branch : m_Branches)
    {
        branch.DisplayBranchDetails();
    }
}

bool Bank::IsBranchExists(unsigned int branchID) const
{
    for (const Branch& branch : m_Branches)
    {
        if (branch.GetBranchID() == branchID)
        {
            return true;
        }
    }

    return false;
}
