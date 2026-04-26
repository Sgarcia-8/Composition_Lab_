#include "bankAccount.h"
#include <vector>
#include <memory>

bankAccount::bankAccount() {
	accountNumber = new std::string("000");
	accountHolderName = "New Account";
	balance = 0.0;
}

bankAccount::bankAccount(std::string accNum, std::string name, double bal) {
	accountNumber = new std::string(accNum);
	accountHolderName = name;
	balance = bal;
}

bankAccount::~bankAccount() {delete accountNumber;}

//Rule of Three
bankAccount::bankAccount(const bankAccount& other) {
	accountNumber = new std::string(*other.accountNumber);
	accountHolderName = other.accountHolderName;
	balance = other.balance;
	transactionHistory = other.transactionHistory; 
}

bankAccount& bankAccount::operator=(const bankAccount& other) {
	if (this != &other) {
		delete accountNumber;
		accountNumber = new std::string(*other.accountNumber);
		accountHolderName = other.accountHolderName;
		balance = other.balance;
		transactionHistory = other.transactionHistory;
	}
	return *this;
}

//Register transactions in deposit
void bankAccount::deposit(double amount) {
	if (amount > 0) {
		balance += amount;
		transactionHistory.push_back({ "Deposit", amount, "2026-04-26" });
	}
}

//Register transactions in Withdraw
void bankAccount::withdraw(double amount) {
	if (amount > 0 && amount <= balance) {
		balance -= amount;
		transactionHistory.push_back({ "Withdrawal", amount, "2026-04-26" });
	}
	else {
		std::cout << "Insufficient funds." << std::endl;
	}
}

//Implementation of Pirnt History
void bankAccount::printHistory() const {
	std::cout << "\n--- History for: " << accountHolderName << " ---" << std::endl;
	if (transactionHistory.empty()) {
		std::cout << "No transactions recorded." << std::endl;
	}
	else {
		for (const auto& t : transactionHistory) {
			std::cout << "[" << t.timestamp << "] " << t.type << ": $" << t.amount << std::endl;
		}
	}
}
//Classes derivated (checking and savings)
CheckingAccount::CheckingAccount(std::string num, std::string name, double bal, double fee)
	: bankAccount(num, name, bal), transactionFee(fee) {
}

void CheckingAccount::withdraw(double amount) {
	std::cout << "Applying fee: $" << transactionFee << std::endl;
	bankAccount::withdraw(amount + transactionFee);
}

SavingsAccount::SavingsAccount(std::string num, std::string name, double bal, double rate)
	: bankAccount(num, name, bal), interestRate(rate) {
}

void SavingsAccount::calculateInterest() {
	double interest = balance * interestRate;
	balance += interest;
	transactionHistory.push_back({ "Interest Earned", interest, "2026-04-26" });
	std::cout << "Interest added: $" << interest << std::endl;
}
//@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
//Operators and Utilities

bankAccount& bankAccount::operator+=(double amount) {
	deposit(amount);
	return *this;
}

//*********Static Utilities
void bankAccount::printAccount(const bankAccount& account) {
	std::cout << "\n--- Account Details ---" << std::endl;
	std::cout << "Number: " << *account.accountNumber << std::endl;
	std::cout << "Holder: " << account.accountHolderName << std::endl;
	std::cout << "Balance: $" << account.balance << std::endl;
}

//*****MAIN FUNCTION
int main() {
	std::vector<std::unique_ptr<bankAccount>> myAccounts;

	myAccounts.push_back(std::make_unique<CheckingAccount>("CH101", "Sandra's Checking Account", 500.0, 1.50));
	myAccounts.push_back(std::make_unique<SavingsAccount>("SV202", "Sandra's Savings Account", 2000.0, 0.03));

	// Transactions
	myAccounts[0]->deposit(200);
	myAccounts[0]->withdraw(50);

	myAccounts[1]->deposit(500);
	// Calculating interests
	SavingsAccount* sa = dynamic_cast<SavingsAccount*>(myAccounts[1].get());
	if (sa) sa->calculateInterest();

	// show histories
	for (const auto& acc : myAccounts) {
		acc->printHistory();
	}

	return 0;
}