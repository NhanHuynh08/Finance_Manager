//Tran Tra Khoi Nguyen
#pragma once
#include "TransactionManager.h"
#include "Statistics.h"
#include "utils.h"
#include <string>

const int width = 100;
class ConsoleUI {
private:
    void clearScreen();
    void returnToDashboard();
    void exitApp();

    void printTitle(std::string& title);
    void printWalletList(DynamicArray<Wallet>& wallet_list);
    void printCategoryList(DynamicArray<Category>& category_list);
    void printRecurringTransaction(int type, const DynamicArray<Month_Transaction>& monthly_transaction_list);

    void inputDate(Date& date);

    int userChoice(DynamicArray<std::string>& choices);

public:
    ConsoleUI() {}
    bool displayDashBoard(); // 1-wallet, 2-trans, 3-category0, 4-category1

    // Wallet -> Category -> Transaction information -> Transaction.cpp
    void transactionManagementMenu(int type); //1-new trans, 2-trans his, 3-dashboard

    // Edit wallet name, delete wallet, add new wallet
    void walletManagementMenu(); //1-new wallet, 2-delete wallet, 3-rename wallet, 4-dashboard

    // Edit category name, delete category, add new category
    void categoryManagementMenu(int type); //1-new category, 2-delete category, 3-rename category, 4-dashboard

    void statisticsMenu();
    // Transaction features
    void addTransaction(int type); //1 - transaction menu, 2 - dashboard
    void transactionHistory(int type); //1 - transaction menu, 2 - dashboard
    void addRecurringTransaction(int type);
    void deleteRecurringTransaction(int type);

    // Wallet features
    void newWallet(); // 1 - wallet menu, 2 - dashboard
    void deleteWallet(DynamicArray<Wallet>& wallet_list); // 1 - wallet menu, 2 - dashboard
    void renameWallet(DynamicArray<Wallet>& wallet_list); // 1 - wallet menu, 2 - dashboard
    // Category features
    void newCategory(int type); // 1 - category menu, 2 - dashboard
    void deleteCategory(DynamicArray<Category>& category_list, int type); // 1 - category menu, 2 - dashboard
    void renameCategory(DynamicArray<Category>& category_list, int type); // 1 - category menu, 2 - dashboard
    
    void timeBasedStatistics();
    void walletBasedStatistics();
    void annualOverview();

    void annualIncomeBreakdown();
    void annualExpenseBreakdown();
};
inline ConsoleUI UI;