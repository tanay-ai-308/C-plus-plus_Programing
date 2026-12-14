
#ifndef BANK_BANK_H
#define BANK_BANK_H

#include <string>
#include <vector>

#include "Branch.h"

class BankAdministrator;

class Bank
{
private:

    unsigned int m_BankID;

    std::string m_BankName;

    std::vector<Branch> m_Branches;

    static double m_AnnualInterestRate;

    static bool SetAnnualInterestRate(double rate);

    friend class BankAdministrator;

public:

    Bank(
        unsigned int bankID,
        const std::string& bankName,
        double annualInterestRate
    );

    ~Bank();

    static double GetAnnualInterestRate();

    void AddBranch(const Branch& branch);

    void DisplayBankDetails() const;

    bool IsBranchExists(unsigned int branchID) const;
    
    void DisplayAllBranches() const;
};

#endif
