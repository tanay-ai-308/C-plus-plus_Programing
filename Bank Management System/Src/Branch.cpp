
#include "Branch.h"

#include <iostream>
#include <stdexcept>

Branch::Branch(
    unsigned int branchID,
    const std::string& branchName,
    const std::string& branchAddress
)
    : m_BranchID(branchID),
      m_BranchName(branchName),
      m_BranchAddress(branchAddress)
{
    if (branchID == 0 || branchName.empty() || branchAddress.empty())
    {
        throw std::invalid_argument("Invalid branch details");
    }
}

unsigned int Branch::GetBranchID() const
{
    return m_BranchID;
}

const std::string& Branch::GetBranchName() const
{
    return m_BranchName;
}

const std::string& Branch::GetBranchAddress() const
{
    return m_BranchAddress;
}

void Branch::DisplayBranchDetails() const
{
    std::cout << "\nBranch ID: " << m_BranchID;
    std::cout << "\nBranch Name: " << m_BranchName;
    std::cout << "\nBranch Address: " << m_BranchAddress;
    std::cout << '\n';
}
