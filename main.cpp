
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <iomanip> // For organizing number formatting

using namespace std;

// 1. Class definition representing the Account
class Account {
private:
    int accountNumber;
    char name[50];
    double balance;

public:
    // Function to create a new account
    void createAccount() {
        cout << "Enter Account Number: ";
        cin >> accountNumber;
        cout << "Enter Account Holder Name: ";
        cin.ignore(); // To ignore the newline character left in the buffer
        cin.getline(name, 50);
        cout << "Enter Initial Balance: ";
        cin >> balance;
        cout << "\nAccount Created Successfully!" << endl;
    }

    // Function to display account details
    void showAccount() const {
        cout << "Account No. : " << accountNumber << endl;
        cout << "Account Holder Name: " << name << endl;
        cout << "Balance amount : " << fixed << setprecision(2) << balance << endl;
    }

    // Function to deposit amount
    void deposit(double amount) {
        balance += amount;
        cout << "Amount Deposited Successfully!" << endl;
        cout << "New Balance: " << fixed << setprecision(2) << balance << endl;
    }

    // Function to withdraw amount
    void withdraw(double amount) {
        if (balance >= amount) {
            balance -= amount;
            cout << "Amount Withdrawn Successfully!" << endl;
            cout << "Remaining Balance: " << fixed << setprecision(2) << balance << endl;
        } else {
            cout << "Insufficient Balance!" << endl;
        }
    }

    // Function to return account number (needed for search operations)
    int getAccountNumber() const {
        return accountNumber;
    }
    
    // Function to return the current balance
    double getBalance() const {
        return balance;
    }
}; // End of Class


// -------------------------------------------------
// Helper functions to save and read accounts from file
// -------------------------------------------------

// Function to write a new account to the file
void writeAccountToFile(const Account& acc) {
    ofstream outFile;
    // Open file in "append" (to add at the end) and "binary" mode
    outFile.open("accounts.dat", ios::binary | ios::app);
    outFile.write(reinterpret_cast<const char *>(&acc), sizeof(Account));
    outFile.close();
}

// Function to display all accounts from the file
void displayAllAccounts() {
    ifstream inFile;
    inFile.open("accounts.dat", ios::binary);
    if (!inFile) {
        cout << "No accounts found! File might be empty." << endl;
        return;
    }
    Account acc;
    cout << "\n\n\t\tALL ACCOUNT HOLDER LIST\n\n";
    cout << "====================================================\n";
    // Read accounts one by one until end of file
    while (inFile.read(reinterpret_cast<char *>(&acc), sizeof(Account))) {
        acc.showAccount();
        cout << "====================================================\n";
    }
    inFile.close();
}

// Function to search for an account and modify it (Deposit or Withdraw)
void modifyAccount(int accNum, string transactionType) {
    bool found = false;
    Account acc;
    fstream file; // Using fstream to allow both read and write operations
    file.open("accounts.dat", ios::binary | ios::in | ios::out);
    if (!file) {
        cout << "File could not be opened!" << endl;
        return;
    }

    // Search for the account
    while (file.read(reinterpret_cast<char *>(&acc), sizeof(Account))) {
        if (acc.getAccountNumber() == accNum) {
            found = true;
            acc.showAccount(); // Display account details first
            
            double amount;
            if (transactionType == "DEPOSIT") {
                cout << "\nEnter The Amount To Deposit: ";
                cin >> amount;
                acc.deposit(amount);
            } else if (transactionType == "WITHDRAW") {
                cout << "\nEnter The Amount To Withdraw: ";
                cin >> amount;
                acc.withdraw(amount);
            }

            // Crucial Step: Move the pointer back to overwrite the updated record
            int pos = (-1) * static_cast<int>(sizeof(Account));
            file.seekp(pos, ios::cur); // Move pointer back to the start of this record
            file.write(reinterpret_cast<const char *>(&acc), sizeof(Account)); // Write the updated account
            cout << "\nRecord Updated Successfully!" << endl;
            break; // Exit loop since account is found and updated
        }
    }
    file.close();
    if (!found) {
        cout << "Account Not Found!" << endl;
    }
}

// Function to query balance
void queryBalance(int accNum) {
    bool found = false;
    Account acc;
    ifstream inFile;
    inFile.open("accounts.dat", ios::binary);
    if (!inFile) {
        cout << "File could not be opened!" << endl;
        return;
    }
    while (inFile.read(reinterpret_cast<char *>(&acc), sizeof(Account))) {
        if (acc.getAccountNumber() == accNum) {
            found = true;
            cout << "\nYour Current Balance Is: " << fixed << setprecision(2) << acc.getBalance() << endl;
            break;
        }
    }
    inFile.close();
    if (!found) {
        cout << "Account Not Found!" << endl;
    }
}


// -------------------------------------------------
// Main Program (Main Menu)
// -------------------------------------------------
int main() {
    int choice;
    int accNum;
    Account newAcc;

    do {
        cout << "\n\n\t\tBANK MANAGEMENT SYSTEM";
        cout << "\n\n\t\t::MAIN MENU::";
        cout << "\n\t1. NEW ACCOUNT";
        cout << "\n\t2. DEPOSIT AMOUNT";
        cout << "\n\t3. WITHDRAW AMOUNT";
        cout << "\n\t4. BALANCE ENQUIRY";
        cout << "\n\t5. ALL ACCOUNT HOLDER LIST";
        cout << "\n\t6. EXIT";
        cout << "\n\n\tSelect Your Option (1-6): ";
        cin >> choice;

        switch (choice) {
        case 1:
            // Create new account and write to file
            newAcc.createAccount();
            writeAccountToFile(newAcc);
            break;
        case 2:
            // Deposit
            cout << "\nEnter Account Number: ";
            cin >> accNum;
            modifyAccount(accNum, "DEPOSIT");
            break;
        case 3:
            // Withdraw
            cout << "\nEnter Account Number: ";
            cin >> accNum;
            modifyAccount(accNum, "WITHDRAW");
            break;
        case 4:
            // Balance Enquiry
            cout << "\nEnter Account Number: ";
            cin >> accNum;
            queryBalance(accNum);
            break;
        case 5:
            // Display all accounts
            displayAllAccounts();
            break;
        case 6:
            cout << "\nThank you for using Bank Management System!" << endl;
            break;
        default:
            cout << "\nInvalid Choice! Please select between 1-6." << endl;
        }
    } while (choice != 6);

    return 0;
}