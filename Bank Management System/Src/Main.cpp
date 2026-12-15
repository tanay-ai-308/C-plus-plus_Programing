
#include <iostream>
#include <vector>
#include <memory>
#include <string>
#include <limits>
#include <cmath>

#include "Bank.h"
#include "BankAccount.h"
#include "SavingAccount.h"
#include "CurrentAccount.h"
#include "BankAdministrator.h"
#include "Money.h"

using namespace std;

int main()
{
    try
    {
        Bank Bank1(10001, "TJSB Bank", 3.50);

        // Demonstration credentials only.
        BankAdministrator Admin("admin123");

        vector<unique_ptr<BankAccount>> accounts;

        int choice = 0;

        do
        {
            cout << "\n====================================\n";
            cout << "       BANK MANAGEMENT SYSTEM       \n";
            cout << "====================================\n";

            cout << "1. Create Account\n";
            cout << "2. Create Branch\n";
            cout << "3. Deposit Money\n";
            cout << "4. Withdraw Money\n";
            cout << "5. Check Balance\n";
            cout << "6. Display Account Details\n";
            cout << "7. Calculate Interest\n";
            cout << "8. Display Bank Details\n";
            cout << "9. Update Interest Rate (Admin)\n";
            cout << "10.Exit\n";

            cout << "====================================\n";
            cout << "Enter your choice: ";

            if (!(cin >> choice))
            {
                cout << "Invalid input!\n";

                cin.clear();
                cin.ignore(
                    (numeric_limits<streamsize>::max)(),
                    '\n'
                );

                continue;
            }

            uint64_t accountNumber;
            int64_t amount;
            string moneyInput;

            BankAccount* selectedAccount = nullptr;

            switch (choice)
            {
                case 1:
                {
                    int accountType;
                    uint64_t newAccountNumber;
                    int64_t initialBalance;
                    string holderName;
                    string initialBalanceInput;

                    cout << "\n1. Saving Account\n";
                    cout << "2. Current Account\n";
                    cout << "Select account type: ";

                    cin >> accountType;

                    if (accountType != 1 && accountType != 2)
                    {
                        cout << "Invalid account type.\n";
                        break;
                    }

                    cout << "Enter account number: ";
                    if (!(cin >> newAccountNumber))
                    {
                        cout << "Invalid account number.\n";
                        cin.clear();
                        cin.ignore(
                            (numeric_limits<streamsize>::max)(), '\n'
                        );
                        break;
                    }

                    cout << "Enter account holder name: ";
                    getline(cin >> ws, holderName);

                    cout << "Enter initial balance (Rs.): ";
                    cin >> initialBalanceInput;

                    Money::ParseStatus status =
                        Money::ParseRupeesToPaise(
                            initialBalanceInput,
                            initialBalance
                        );

                    if (status != Money::ParseStatus::MONEY_PARSE_SUCCESS)
                    {
                        cout << "Invalid balance input.\n";
                        break;
                    }

                    // Check duplicate account numbers.
                    bool duplicate = false;

                    for (const auto& account : accounts)
                    {
                        if (account->GetAccountNumber() == newAccountNumber)
                        {
                            duplicate = true;
                            break;
                        }
                    }

                    if (duplicate)
                    {
                        cout << "Account number already exists.\n";
                        break;
                    }

                    if (accountType == 1)
                    {
                        accounts.push_back(
                            make_unique<SavingAccount>(
                                newAccountNumber,
                                holderName,
                                initialBalance
                            )
                        );
                    }
                    else
                    {
                        accounts.push_back(
                            make_unique<CurrentAccount>(
                                newAccountNumber,
                                holderName,
                                initialBalance
                            )
                        );
                    }

                    cout << "Account created successfully!\n";
                    break;
                }
                case 2:
                {
                    unsigned int Id;
                    std::string BranchName;
                    std::string BranchAddress;

                    cout << "Enter Branch Id = ";
                    cin >>Id;
                    cout<<endl;
                    
                    cout << "Enter Branch Id = ";
                    cin >>BranchName;
                    cout<<endl;

                    cout << "Enter Branch Id = ";
                    cin >>BranchAddress;
                    cout<<endl;
                    try
                    {
                        Branch NewBranch(Id, BranchName, BranchAddress);

                        Bank1.AddBranch(NewBranch);

                        std::cout << "Branch created successfully!\n";
                    }
                    catch (const std::invalid_argument& error)
                    {
                        std::cout << "Error: " << error.what() << '\n';
                    }
                    break;
                }
                case 3:
                case 4:
                case 5:
                case 6:
                case 7:
                {
                    cout << "Enter account number: ";

                    if (!(cin >> accountNumber))
                    {
                        cout << "Invalid account number.\n";
                        cin.clear();
                        cin.ignore(
                            (numeric_limits<streamsize>::max)(), '\n'
                        );
                        break;
                    }

                    for (const auto& account : accounts)
                    {
                        if (account->GetAccountNumber() == accountNumber)
                        {
                            selectedAccount = account.get();
                            break;
                        }
                    }

                    if (selectedAccount == nullptr)
                    {
                        cout << "Account not found.\n";
                        break;
                    }

                    switch (choice)
                    {
                        case 2:
                        case 3:
                        {
                            cout << "Enter amount (Rs.): ";
                            cin >> moneyInput;

                            Money::ParseStatus status =
                                Money::ParseRupeesToPaise(
                                    moneyInput,
                                    amount
                                );

                            if (status != Money::ParseStatus::MONEY_PARSE_SUCCESS)
                            {
                                cout << "Invalid money format.\n";
                                break;
                            }

                            TransactionStatus result;

                            if (choice == 2)
                            {
                                result = selectedAccount->Deposit(amount);
                            }
                            else
                            {
                                result = selectedAccount->Withdraw(amount);
                            }

                            if (result == TransactionStatus::TRANSACTION_SUCCESS)
                            {
                                cout << "Transaction successful!\n";
                            }
                            else if (result == TransactionStatus::TRANSACTION_INVALID_AMOUNT)
                            {
                                cout << "Invalid transaction amount.\n";
                            }
                            else if (result == TransactionStatus::TRANSACTION_OVERFLOW)
                            {
                                cout << "Transaction exceeds maximum balance.\n";
                            }
                            else
                            {
                                cout << "Insufficient balance or overdraft limit exceeded.\n";
                            }

                            break;
                        }

                        case 4:
                        {
                            int64_t balance = selectedAccount->GetBalance();

                            cout << "Balance: Rs. "
                                 << balance / 100 << "."
                                 << (balance % 100 < 10 ? "0" : "")
                                 << balance % 100 << '\n';

                            break;
                        }

                        case 5:
                        {
                            selectedAccount->DisplayAccountDetails();
                            break;
                        }

                        case 6:
                        {
                            double years;

                            cout << "Enter period in years: ";

                            if (!(cin >> years) ||
                                !isfinite(years) || years < 0.0)
                            {
                                cout << "Invalid period.\n";
                                cin.clear();
                                cin.ignore(
                                    (numeric_limits<streamsize>::max)(), '\n'
                                );
                                break;
                            }

                            selectedAccount->CalculateInterest(years);
                            break;
                        }
                    }

                    break;
                }

                case 8:
                {
                    Bank1.DisplayBankDetails();
                    break;
                }

                case 9:
                {
                    string password;
                    double newRate;

                    cout << "Enter administrator password: ";
                    cin >> password;

                    cout << "Enter new annual interest rate: ";

                    if (!(cin >> newRate))
                    {
                        cout << "Invalid rate.\n";
                        cin.clear();
                        cin.ignore(
                            (numeric_limits<streamsize>::max)(), '\n'
                        );
                        break;
                    }

                    if (Admin.UpdateInterestRate(password, newRate))
                    {
                        cout << "Interest rate updated successfully.\n";
                    }
                    else
                    {
                        cout << "Authorization failed or invalid rate.\n";
                    }

                    break;
                }

                case 10:
                {
                    cout << "Thank you for using our banking system!\n";
                    break;
                }

                default:
                {
                    cout << "Invalid choice!\n";
                    break;
                }
            }

        } while (choice != 10);
    }
    catch (const exception& error)
    {
        cerr << "\nError: " << error.what() << '\n';
        return 1;
    }

    return 0;
}
