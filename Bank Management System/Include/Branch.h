
#ifndef BANK_BRANCH_H
#define BANK_BRANCH_H

#include <string>

class Branch
{
private:

    unsigned int m_BranchID;
    std::string m_BranchName;
    std::string m_BranchAddress;

public:

    Branch(
        unsigned int branchID,
        const std::string& branchName,
        const std::string& branchAddress
    );

    unsigned int GetBranchID() const;

    const std::string& GetBranchName() const;

    const std::string& GetBranchAddress() const;

    void DisplayBranchDetails() const;
};

#endif
