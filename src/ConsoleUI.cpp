#include "include/ConsoleUI.h"
#include <iostream>
#include <iomanip>
//private:
void ConsoleUI::printTitle(std::string& title) {
    std::cout << string(width, '=') << '\n';
    std::cout << title << '\n';
    std::cout << string(width, '=') << '\n';
    return;
}
void ConsoleUI::printWalletList(DynamicArray<Wallet>& wallet_list) {
    std::cout << "Wallet list: " << '\n';
    cout << std::fixed << setprecision(0);
    for (int i=0; i<wallet_list.size(); i++) {
        std::cout << "   " << i+1 << ". " << wallet_list[i].name << ": " << wallet_list[i].balance << " VND" << '\n';
    }
    return;
}
void ConsoleUI::printCategoryList(DynamicArray<Category>& category_list) {
    using namespace std;
    cout << "Category list:" << '\n';
    for (int i=0; i<category_list.size(); i++) {
        std::cout << "   " << i+1 << ". " << category_list[i].name << ": " << category_list[i].amount << '\n';
    }
    return;
}
int ConsoleUI::userChoice(DynamicArray<std::string>& choices) {
    for (int i=0; i<choices.size(); i++) {
        cout << "[" << i+1 << "] " << choices[i] << '\n';
    }
    cout << "[0] EXIT" << '\n';
    std::cout << std::string(width, '=') << '\n';
    std::cout << "Type your choice here: ";
    int user_choice{};
    while (true) {
        std::cin >> user_choice;
        if (user_choice <= choices.size() && user_choice >= 0) {
            break;
        }
        else {
            std::cout << "Invalid choice, please retry: ";
        }
    }
    return user_choice;
}
// transaction features
void ConsoleUI::addTransaction(int type) {
    //get and process data
    DynamicArray<Wallet> wallet_list; int choice{};
    WM.getAllWallet(wallet_list);
    DynamicArray<Category> category_list;
    CM.getAllCategories(category_list, type);
    DynamicArray<string> choices;
    choices.push_back("Return to transaction menu");
    choices.push_back("Return to dashboard");
    //screen
    printWalletList(wallet_list);
    std::cout << std::string(width, '-') << '\n';
    std::cout << "Select a wallet: "; 
    while (true) {
        if (std::cin >> choice && choice<=wallet_list.size() && choice>0) {
            break;
        }
        else std::cout << "Invalid input, please retry: ";
    }
    std::string wallet_id = wallet_list[choice-1].id;
    printCategoryList(category_list);
    std::cout << std::string(width, '-') << '\n';
    std::cout << "Select a category: "; 
    while (true) {
        if (std::cin >> choice && choice<=wallet_list.size() && choice>0) {
            break;
        }
        else std::cout << "Invalid input, please retry: ";
    }
    std::string category_id = category_list[choice-1].id;
    double amount{}; Date date; std::string note{}; 
    std::cout << "Amount: "; std::cin >> amount;
    std::cout << "Date (dd mm yyyy): "; std::cin >> date.day >> date.month >> date.year;
    std::cout << "Transaction note: "; 
    cin.ignore(100, '\n');
    getline(cin, note);
    if (TM.addTransaction(wallet_id, category_id, amount, date, note, type)) {
        std::cout << "Added transaction successfully!" << '\n';
    }
    else {
        std::cout << "Transaction failed, please retry." << '\n';
    }
    int navigation = userChoice(choices);
    switch (navigation) {
        case 1:
            UI.transactionManagementMenu(type);
            break;
        case 2:
            UI.displayDashBoard();
            break;
    }
    return;
}
void ConsoleUI::transactionHistory(int type) {
    DynamicArray<Transaction> transaction_list;
    TM.getAllTransaction(transaction_list, type);
    DynamicArray<string> choices;
    choices.push_back("Return to transaction menu");
    choices.push_back("Return to dashboard");

    for (int i=0; i<transaction_list.size(); i++) {
        transaction_list[i].date.displayDate(); 
        std::cout << ": " << transaction_list[i].amount << '\n'
                  << "Note: " << transaction_list[i].note << '\n';
    }
    int navigation = userChoice(choices);
    switch (navigation) {
        case 1:
            UI.transactionManagementMenu(type);
            break;
        case 2:
            UI.displayDashBoard();
            break;
    }
    return;
}
// Wallet features
void ConsoleUI::newWallet() {
    DynamicArray<std::string> choices;
    choices.push_back("Return to wallet menu");
    choices.push_back("Return to dashboard");
    using namespace std;
    std::string wallet_name{};
    double balance{};
    cout << "Enter new wallet name: ";
    cin.ignore(100, '\n');
    getline(cin, wallet_name);
    cout << "Enter wallet balance: ";
    cin >> balance;
    if (WM.addWallet(wallet_name, balance)) cout << "Wallet added successfully!" << '\n';
    else cout << "Error: please try again!" << '\n'; 
    int navigation = userChoice(choices);
    switch (navigation) {
        case 1:
            UI.walletManagementMenu();
            break;
        case 2:
            UI.displayDashBoard();
            break;
    }
    return;
}
void ConsoleUI::deleteWallet(DynamicArray<Wallet>& wallet_list) {
    DynamicArray<std::string> choices;
    choices.push_back("Return to wallet menu");
    choices.push_back("Return to dashboard");
    using namespace std;
    int choice{};
    cout << "Enter wallet index to delete: ";
    while (true) {
        cin >> choice;
        if (choice <= wallet_list.size() && choice > 0) {
            WM.deleteWallet(wallet_list[choice-1].id);
            break;
        }
        else {
            cout << "Invalid index, please retry: ";
        }
    }
    int navigation = userChoice(choices);
    switch (navigation) {
        case 1:
            UI.walletManagementMenu();
            break;
        case 2:
            UI.displayDashBoard();
            break;
    }
    return;
}
void ConsoleUI::renameWallet(DynamicArray<Wallet>& wallet_list) {
    DynamicArray<std::string> choices;
    choices.push_back("Return to wallet menu");
    choices.push_back("Return to dashboard");
    using namespace std;
    int choice{};
    cout << "Enter wallet index to rename: ";
    while (true) {
        cin >> choice;
        if (choice <= wallet_list.size() && choice > 0) {
            string new_name;
            cin.ignore(100, '\n');
            cout << "Rename " << wallet_list[choice-1].name << " to: ";
            getline(cin, new_name);
            cout << '\n' << new_name <<'\n';
            WM.renameWallet(wallet_list[choice-1].id, new_name);
            break;
        }
        else {
            cout << "Invalid index, please retry: ";
        }
    }
    int navigation = userChoice(choices);
    switch (navigation) {
        case 1:
            UI.walletManagementMenu();
            break;
        case 2:
            UI.displayDashBoard();
            break;
    }
    return;
}
// Category features
void ConsoleUI::newCategory(int type) {
    DynamicArray<std::string> choices;
    choices.push_back("Return to category menu");
    choices.push_back("Return to dashboard");
    using namespace std;
    std::string category_name{};
    std::string category_type = (type==1) ? "income source" : "expense category";
    cout << "Enter new " << category_type << " name: ";
    cin.ignore(100, '\n');
    getline(cin, category_name);
    CM.addCategory(category_name, type);
    int navigation = userChoice(choices);
    switch (navigation) {
        case 1:
            UI.categoryManagementMenu(type-1);
            break;
        case 2:
            UI.displayDashBoard();
            break;
    }
    return;
}
void ConsoleUI::deleteCategory(DynamicArray<Category>& category_list, int type) {
    DynamicArray<std::string> choices;
    choices.push_back("Return to category menu");
    choices.push_back("Return to dashboard");
    using namespace std;
    int choice{};
    std::string category_type = (type==1) ? "income source" : "expense category";
    cout << "Enter " << category_type << " index to delete: ";
    while (true) {
        cin >> choice;
        if (choice <= category_list.size() && choice > 0) {
            CM.deleteCategory(category_list[choice-1].id, type);
            break;
        }
        else {
            cout << "Invalid index, please retry: ";
        }
    }
    int navigation = userChoice(choices);
    switch (navigation) {
        case 1:
            UI.categoryManagementMenu(type);
            break;
        case 2:
            UI.displayDashBoard();
            break;
    }
    return;
}
void ConsoleUI::renameCategory(DynamicArray<Category>& category_list, int type) {
    DynamicArray<std::string> choices;
    choices.push_back("Return to category menu");
    choices.push_back("Return to dashboard");
    using namespace std;
    int choice{};
    std::string category_type = (type==1) ? "income source" : "expense category";
    cout << "Enter " << category_type << " index to rename: ";
    while (true) {
        cin >> choice;
        if (choice <= category_list.size() && choice > 0) {
            std::string new_name;
            cout << "Enter " << category_list[choice-1].name << " new name: ";
            cin.ignore(100, '\n');
            getline(cin, new_name);
            if (CM.renameCategory(category_list[choice-1].id, new_name, type))
                cout << "Renamed successfully!" << '\n';
            else cout << "Rename unsuccessfully." << '\n';
            break;
        }
        else {
            cout << "Invalid index, please retry: ";
        }
    }
    int navigation = userChoice(choices);
    switch (navigation) {
        case 1:
            UI.categoryManagementMenu(type);
            break;
        case 2:
            UI.displayDashBoard();
            break;
    }
    return;
}
// public:
void ConsoleUI::displayDashBoard() {
    std::string title = "DASHBOARD";
    DynamicArray<Wallet> wallet_list; int total_balance{};
    WM.getAllWallet(wallet_list);
    for (int i=0; i<wallet_list.size(); i++) {
        total_balance+=wallet_list[i].balance;
    }
    DynamicArray<string> choices;
    choices.push_back("Wallet Management");
    choices.push_back("Transaction Management");
    choices.push_back("Expense Category Management");
    choices.push_back("Income Source Management");

    printTitle(title);
    std::cout << "Total balance: " << total_balance << '\n';
    printWalletList(wallet_list);
    std::cout << std::string(width, '-') << '\n';
    int navigation = userChoice(choices);
    int type{};
    switch (navigation) {
        case 1:
            UI.walletManagementMenu();
            break;
        case 2:
            std::cout << "[1] Expense management" << '\n'
                      << "[2] Income management" << '\n'
                      << "Type your choice here: ";
            while (true) {
                std::cin >> type;
                if (type == 1 || type == 2) break;
                std::cout << "Invalid choice, please retry: "; 
            }
            UI.transactionManagementMenu(type-1);
            break;
        case 3:
            UI.categoryManagementMenu(0);
            break;
        case 4:
            UI.categoryManagementMenu(1);
            break;
    }
    return;
}

void ConsoleUI::transactionManagementMenu(int type) {
    //get and process data
    std::string transaction_type = (type==1) ? "Income" : "Expense";
    std::string title = (type==1) ? "INCOME MANAGEMENT MENU" : "EXPENSE MANAGEMENT MENU";
    DynamicArray<Wallet> wallet_list; int total_balance{};
    WM.getAllWallet(wallet_list);
    for (int i=0; i<wallet_list.size(); i++) {
        total_balance+=wallet_list[i].balance;
    }
    DynamicArray<string> choices;
    choices.push_back("Add a new " + transaction_type);
    choices.push_back(transaction_type +  " history");
    choices.push_back("Return to dashboard");
    //screen
    printTitle(title);
    std::cout << "Total balance: " << total_balance << '\n';
    printWalletList(wallet_list);
    std::cout << std::string(width, '-') << '\n';
    int navigation = userChoice(choices);
    switch (navigation) {
        case 1:
            UI.addTransaction(type);
            break;
        case 2:
            UI.transactionHistory(type);
            break;
        case 3:
            UI.displayDashBoard();
            break;
    }
    return;
}
void ConsoleUI::walletManagementMenu() {
    //get and process data
    std::string title = "WALLET MANAGEMENT MENU";
    DynamicArray<Wallet> wallet_list; int total_balance{};
    WM.getAllWallet(wallet_list);
    for (int i=0; i<wallet_list.size(); i++) {
        total_balance+=wallet_list[i].balance;
    }
    DynamicArray<string> choices;
    choices.push_back("Add a new wallet");
    choices.push_back("Delete a wallet");
    choices.push_back("Rename a wallet");
    choices.push_back("Return to dashboard");
    //screen
    printTitle(title);
    std::cout << "Total balance: " << total_balance << '\n';
    printWalletList(wallet_list);
    std::cout << std::string(width, '-') << '\n';
    int navigation = userChoice(choices);
    switch (navigation) {
        case 1:
            UI.newWallet();
            break;
        case 2:
            UI.deleteWallet(wallet_list);
            break;
        case 3:
            UI.renameWallet(wallet_list);
            break;
        case 4:
            UI.displayDashBoard();
            break;
    }
    return;
}
void ConsoleUI::categoryManagementMenu(int type) {
    //get and process data
    std::string title = (type==1) ? "INCOME SOURCE MANAGEMENT MENU" : "EXPENSE CATEGORY MANAGEMENT MENU";
    DynamicArray<Category> category_list;
    CM.getAllCategories(category_list, type);
    DynamicArray<string> choices;
    std::string category_type = (type==1) ? "income source" : "expense source";
    choices.push_back("Add a new " + category_type);
    choices.push_back("Delete a " + category_type);
    choices.push_back("Rename a " + category_type);
    choices.push_back("Return to dashboard");
    //screen
    printTitle(title);
    printCategoryList(category_list);
    std::cout << std::string(width, '-') << '\n';
    int navigation = userChoice(choices);
    switch (navigation) {
        case 1:
            UI.newCategory(type);
            break;
        case 2:
            UI.deleteCategory(category_list, type);
            break;
        case 3:
            UI.renameCategory(category_list, type);
            break;
        case 4:
            UI.displayDashBoard();
            break;
    }
    return;
}
// Statistics here 
// Nguyen Ngoc Quynh Thi

// convert Date to int for comparision
auto dateToInt = [](const Date& d) {
        return d.year * 10000 + d.month * 100 + d.day;
    };

void ConsoleUI::timeBasedStatistics() {

    std::string title = "TIME-BASED STATISTICS";

    printTitle(title);

    Date startDate, endDate;

    std::cout << "Enter start date (dd-mm-yyyy): ";
    char c;
    std::cin >> startDate.day >> c >> startDate.month >> c >> startDate.year;

    std::cout << "Enter end date (dd mm yyyy): ";
    std::cin >> endDate.day >> endDate.month >> endDate.year;

    if (dateToInt(startDate) > dateToInt(endDate)) {
        std::cout << "Invalid date range!\n";
        return;
    }

    int start = dateToInt(startDate);
    int end = dateToInt(endDate);

    // Retrieve all transactions
    DynamicArray<Transaction> income_list;
    DynamicArray<Transaction> expense_list;

    TM.getAllTransaction(income_list, 1); // type 1: Income
    TM.getAllTransaction(expense_list, 0); // type 0: Expense

    double totalIncome = 0;
    double totalExpense = 0;

    // Calculate total income within the selected period
    for (int i = 0; i < income_list.size(); i++) {

        int transactionDate = dateToInt(income_list[i].date);

        if (transactionDate >= start && transactionDate <= end) {
            totalIncome += income_list[i].amount;
        }
    }

    // Calculate total expense within the selected period
    for (int i = 0; i < expense_list.size(); i++) {

        int transactionDate = dateToInt(expense_list[i].date);

        if (transactionDate >= start && transactionDate <= end) {
            totalExpense += expense_list[i].amount;
        }
    }

    double netBalance = totalIncome - totalExpense;

    std::cout << std::fixed << std::setprecision(0);

    std::cout << "\n========== FINANCIAL SUMMARY ==========\n";

    std::cout << "Period: ";
    startDate.displayDate();
    std::cout << " - ";
    endDate.displayDate();

    std::cout << "\n---------------------------------------\n";

    std::cout << "Total Income : " << totalIncome << " VND\n";
    std::cout << "Total Expense: " << totalExpense << " VND\n";

    std::cout << "---------------------------------------\n";

    std::cout << "Net Balance  : " << netBalance << " VND\n";

    std::cout << "=======================================\n";

    return;
}

// Wallet-based Statistics
void ConsoleUI::walletBasedStatistics() {

    std::string title = "WALLET-BASED STATISTICS";
    printTitle(title);

    DynamicArray<Wallet> walletList;
    WM.getAllWallet(walletList);

    if (walletList.size() == 0) {
        std::cout << "No wallet available!\n";
        return;
    }

    printWalletList(walletList);

    int choice{};

    std::cout << "Select a wallet: ";

    while (true) {
        if (std::cin >> choice &&
            choice > 0 &&
            choice <= walletList.size()) {
            break;
        }

        std::cin.clear();
        std::cin.ignore(1000, '\n');

        std::cout << "Invalid choice, please retry: ";
    }

    Wallet selectedWallet = walletList[choice - 1];

    Date startDate, endDate;
    char c;

    std::cout << "Enter start date (dd-mm-yyyy): ";
    std::cin >> startDate.day >> c
             >> startDate.month >> c
             >> startDate.year;

    std::cout << "Enter end date (dd-mm-yyyy): ";
    std::cin >> endDate.day >> c
             >> endDate.month >> c
             >> endDate.year;

    int start = dateToInt(startDate);
    int end = dateToInt(endDate);

    if (start > end) {
        std::cout << "Invalid date range!\n";
        return;
    }


    DynamicArray<Transaction> incomeList;
    DynamicArray<Transaction> expenseList;

    TM.getAllTransaction(incomeList, 1);
    TM.getAllTransaction(expenseList, 0);

    double totalIncome = 0;

    for (int i = 0; i < incomeList.size(); i++) {

        Transaction& ts = incomeList[i];

        int transactionDate = dateToInt(ts.date);

        if (ts.wallet_id == selectedWallet.id &&
            transactionDate >= start &&
            transactionDate <= end) {

            totalIncome += ts.amount;
        }
    }

    // 6. Calculate total expense
    double totalExpense = 0;

    for (int i = 0; i < expenseList.size(); i++) {

        Transaction& ts = expenseList[i];

        int transactionDate = dateToInt(ts.date);

        if (ts.wallet_id == selectedWallet.id &&
            transactionDate >= start &&
            transactionDate <= end) {

            totalExpense += ts.amount;
        }
    }

    double netBalance = totalIncome - totalExpense;
    std::cout << std::fixed << std::setprecision(0);

    std::cout << "\n========== WALLET SUMMARY ==========\n";

    std::cout << "Wallet: " << selectedWallet.name << '\n';

    std::cout << "Period: ";
    startDate.displayDate();
    std::cout << " - ";
    endDate.displayDate();

    std::cout << "\n------------------------------------\n";

    std::cout << "Total Income : " << totalIncome << " VND\n";
    std::cout << "Total Expense: " << totalExpense << " VND\n";

    std::cout << "------------------------------------\n";

    std::cout << "Net Balance  : " << netBalance << " VND\n";

    std::cout << "====================================\n";

    return;
}

// Annual Income/Expense Overview
void ConsoleUI::annualOverview() {

    std::string title = "ANNUAL INCOME/EXPENSE OVERVIEW";
    printTitle(title);

    int n{};
    std::cout << "How many years do you want to view? ";
    while (!(std::cin >> n) || n <= 0) {
        std::cin.clear();
        std::cin.ignore(1000, '\n');
        std::cout << "Invalid number, please try again: ";
    }

    DynamicArray<int> years;
    for (int i = 0; i < n; i++) {
        int y{};
        std::cout << "Enter year " << i + 1 << ": ";
        while (true) {
            if (std::cin >> y && y > 0) {
                bool duplicated = false;
                for (int j = 0; j < years.size(); j++) {
                    if (years[j] == y) { duplicated = true; break; }
                }
                if (!duplicated) break;
                std::cout << "Year already selected, please enter another: ";
                continue;
            }
            std::cin.clear();
            std::cin.ignore(1000, '\n');
            std::cout << "Invalid year, please retry: ";
        }
        years.push_back(y);
    }


    DynamicArray<Transaction> incomeList;
    DynamicArray<Transaction> expenseList;
    TM.getAllTransaction(incomeList, 1);  
    TM.getAllTransaction(expenseList, 0); 

    double grandIncome = 0;
    double grandExpense = 0;


    std::cout << std::fixed << std::setprecision(0);
    std::cout << "\n" << std::string(64, '=') << '\n';
    std::cout << std::left  << std::setw(8)  << "Year"
              << std::right << std::setw(18) << "Total Income"
              << std::setw(18) << "Total Expense"
              << std::setw(20) << "Net Balance" << '\n';
    std::cout << std::string(64, '-') << '\n';

    for (int i = 0; i < years.size(); i++) {
        double yearIncome = 0;
        double yearExpense = 0;

        for (int k = 0; k < incomeList.size(); k++) {
            if (incomeList[k].date.year == years[i]) {
                yearIncome += incomeList[k].amount;
            }
        }
        for (int k = 0; k < expenseList.size(); k++) {
            if (expenseList[k].date.year == years[i]) {
                yearExpense += expenseList[k].amount;
            }
        }

        grandIncome  += yearIncome;
        grandExpense += yearExpense;

        std::cout << std::left  << std::setw(8)  << years[i]
                  << std::right << std::setw(18) << yearIncome
                  << std::setw(18) << yearExpense
                  << std::setw(20) << (yearIncome - yearExpense) << '\n';
    }


    if (years.size() > 1) {
        std::cout << std::string(64, '-') << '\n';
        std::cout << std::left  << std::setw(8)  << "TOTAL"
                  << std::right << std::setw(18) << grandIncome
                  << std::setw(18) << grandExpense
                  << std::setw(20) << (grandIncome - grandExpense) << '\n';
    }
    std::cout << std::string(64, '=') << '\n';
    std::cout << "(All amounts in VND)\n";

    return;
}

