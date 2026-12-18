#include "../include/ConsoleUI.h"
#include "../include/utils.h"
#include <iostream>
#include <iomanip>
#include <sstream>   // NEW: ghép chuỗi ngày
#include <cstdlib>   // NEW: system("cls")
#include <thread>
#include <chrono>
 
// ===================== NEW: HÀM PHỤ LÀM ĐẸP =====================
static const std::string GREEN = "\033[32m";
static const std::string RED   = "\033[31m";
static const std::string CYAN  = "\033[36m";
static const std::string BOLD  = "\033[1m";
static const std::string RESET = "\033[0m";
 
void ConsoleUI::clearScreen() {
    #ifdef _WIN32
    system("cls");
    #else
    system("clear");
    #endif
}
 
void ConsoleUI::returnToDashboard() {
    std::cerr << "Returning to dashboard in ";
    for (int i=3; i>0; --i) {
        std::cerr << i << " ";
        std::this_thread::sleep_for(std::chrono::seconds(1));
    }
    return;
}
 
void ConsoleUI::exitApp() {
    std::cerr << "Program exited successfully, have a nice day!" << '\n';
    exit(0);
}
 
// 1200000 -> "1,200,000"
static std::string formatMoney(long long n) {
    std::string s = std::to_string(n < 0 ? -n : n);
    for (int i = (int)s.size() - 3; i > 0; i -= 3) s.insert(i, ",");
    return (n < 0 ? "-" : "") + s;
}
 
static std::string cut(const std::string& s, int w) {
    return (int)s.size() > w ? s.substr(0, w - 2) + ".." : s;
}
static void printSepTemp(DynamicArray<int>& w) {
    for (int i=0; i<w.size(); i++) {
        std::cout << "+" << std::string(w[i] + 2, '-');
    }
    std::cout << "+\n";
}
static void printSep(int w1, int w2, int w3) {
    std::cout << '+' << std::string(w1 + 2, '-')
              << '+' << std::string(w2 + 2, '-')
              << '+' << std::string(w3 + 2, '-');
    std::cout << "+\n";
}
// =================================================================
 
//private:
void ConsoleUI::printTitle(std::string& title) {
    UI.clearScreen(); // NEW
    // NEW: căn giữa tiêu đề + tô màu
    int pad = ((int)width - (int)title.size()) / 2;
    if (pad < 0) pad = 0;
    std::cout << CYAN << std::string(width, '=') << '\n';
    std::cout << std::string(pad, ' ') << BOLD << title << RESET << CYAN << '\n';
    std::cout << std::string(width, '=') << RESET << '\n';
    return;
}
 
static void printBanner(const std::string& text, int w) {
    std::string t = " " + text + " ";
    int left  = (w - (int)t.size()) / 2;
    int right = w - (int)t.size() - left;
    if (left < 0) left = 0;
    if (right < 0) right = 0;
    std::cout << CYAN << std::string(left, '=') << t << std::string(right, '=') << RESET << '\n';
}
 
void ConsoleUI::printWalletList(DynamicArray<Wallet>& wallet_list) {
    // NEW: in dạng bảng
    const int wNo = 4, wName = 20, wBal = 36;
    std::cout << "Wallet list: " << '\n';
    printSep(wNo, wName, wBal);
    std::cout << "| " << std::left  << std::setw(wNo)   << "No"
              << " | " << std::setw(wName) << "Wallet"
              << " | " << std::right << std::setw(wBal) << "Balance (VND)" << " |\n";
    printSep(wNo, wName, wBal);
    for (int i=0; i<wallet_list.size(); i++) {
        std::cout << "| " << std::right << std::setw(wNo) << i+1
                  << " | " << std::left  << std::setw(wName) << cut(wallet_list[i].name, wName)
                  << " | " << std::right << std::setw(wBal)  << formatMoney(wallet_list[i].balance) << " |\n";
    }
    printSep(wNo, wName, wBal);
    std::cout << std::left; // trả căn lề về mặc định
    return;
}
void ConsoleUI::printCategoryList(DynamicArray<Category>& category_list) {
    const int wNo = 4, wName = 20, wAmt = 36;
    std::cout << "Category list:" << '\n';
    printSep(wNo, wName, wAmt);
    std::cout << "| " << std::left  << std::setw(wNo)   << "No"
         << " | " << std::setw(wName) << "Category"
         << " | " << std::right << std::setw(wAmt) << "Amount (VND)" << " |\n";
    printSep(wNo, wName, wAmt);
    for (int i=0; i<category_list.size(); i++) {
        std::cout << "| " << std::right << std::setw(wNo) << i+1
                  << " | " << std::left  << std::setw(wName) << cut(category_list[i].name, wName)
                  << " | " << std::right << std::setw(wAmt)  << formatMoney((long long)category_list[i].amount) << " |\n";
    }
    printSep(wNo, wName, wAmt);
    std::cout << std::left;
    return;
}
int ConsoleUI::userChoice(DynamicArray<std::string>& choices) {
    std::cout << '\n'; // NEW
    for (int i=0; i<choices.size(); i++) {
       std::cout << "  [" << i+1 << "] " << choices[i] << '\n';
    }
    std::cout << "  [0] EXIT" << '\n';
    std::cout << std::string(width, '=') << '\n';
    std::cout << "Type your choice here: ";
    int user_choice{};
    while (true) {
        if (std::cin >> user_choice && user_choice <= choices.size() && user_choice >= 0) {
            break;
        }
        else {
            std::cin.clear();             
            std::cin.ignore(1000, '\n');   
            std::cout << RED << "Invalid choice, please retry: " << RESET;
        }
    }
    return user_choice;
}
// transaction features
void ConsoleUI::addTransaction(int type) {
    UI.clearScreen();
    DynamicArray<Wallet> wallet_list; int choice{};
    WM.getAllWallet(wallet_list);
    DynamicArray<Category> category_list;
    CM.getAllCategories(category_list, type);
 
    // Checking validation
    std::string title = (type==1) ? "ADD INCOME" : "ADD EXPENSE"; 
    printTitle(title);                                           
    printWalletList(wallet_list);
 
    if (wallet_list.size() == 0){
        std::cout << RED << "Warning: No wallet exist, can't add transaction!" << RESET << "\n";
        UI.returnToDashboard();
        return;
    }
 
    std::cout << std::string(width, '-') << '\n';
    std::cout << "Select a wallet (or 0 to cancel): "; 
    while (true) {
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(1000, '\n');
            std::cout << RED << "Invalid input, please retry: " << RESET;
            continue;
        }
        if (choice<=wallet_list.size() && choice>0) {
            break;
        }
 
        if (choice == 0){
            UI.addRecurringTransaction(type);
        }
        else {
            std::cin.clear();            // NEW
            std::cin.ignore(1000, '\n'); // NEW
            std::cout << RED << "Invalid input, please retry: " << RESET;
        }
    }
    std::string wallet_id = wallet_list[choice-1].id;
    std::cout << '\n'; // NEW
    printCategoryList(category_list);
    std::cout << std::string(width, '-') << '\n';
    std::cout << "Select a category: "; 
    while (true) {
        if (std::cin >> choice && choice<=category_list.size() && choice>0) {
            break;
        }
        else {
            std::cin.clear();          
            std::cin.ignore(1000, '\n'); 
            std::cout << RED << "Invalid input, please retry: " << RESET;
        }
    }
    std::string category_id = category_list[choice-1].id;
    long long amount{}; std::string note{}; 
    std::cout << std::string(width, '-') << '\n'; // NEW
    std::cout << "Amount: ";
    while (!(std::cin >> amount) || amount <= 0) { // NEW: chặn nhập sai số tiền
        std::cin.clear();
        std::cin.ignore(1000, '\n');
        std::cout << RED << "Invalid amount, please retry: " << RESET;
    }
 
    Date date;
    Date current_date=Date::get_current_date();
    while (true){
        std::cout << "Date (dd mm yyyy): "; 
        if(!(std::cin >> date.day >> date.month >> date.year)){
            std::cin.clear();
            std::cin.ignore(1000,'\n');
            std::cout << RED << "Invalid date! Try again!" << RESET << '\n';
        }
        else if (!date.isValidDate()){
            std::cout << RED << "Invalid date! Try again!" << RESET << '\n';
        }
        else if(Date::compared(date,current_date)==1){
            std::cout << RED << "Date cannot is in future! Try again!" << RESET << '\n';
        }
        else {
            break;
        }
    }
 
    std::cout << "Transaction note: "; 
    std::cin.ignore(100, '\n');
    std::getline(std::cin, note);
    if (TM.addTransaction(wallet_id, category_id, amount, date, note, type)) {
        std::cout << GREEN << "Added transaction successfully!" << RESET << '\n';
    }
    else {
        std::cout << RED << "Transaction failed, please retry." << RESET << '\n';
    }
    UI.returnToDashboard();
    return;
}
 
void ConsoleUI::transactionHistory(int type) {
    UI.clearScreen();
    DynamicArray<Transaction> transaction_list;
    TM.getAllTransaction(transaction_list, type);
 
    // NEW: in dạng bảng
    std::string title = (type==1) ? "INCOME HISTORY" : "EXPENSE HISTORY";
    printTitle(title);
    const int wDate = 10, wAmt = 14, wNote = 30;
    printSep(wDate, wAmt, wNote);
    std::cout << "| " << std::left << std::setw(wDate) << "Date"
              << " | " << std::right << std::setw(wAmt) << "Amount"
              << " | " << std::left << std::setw(wNote) << "Note" << " |\n";
    printSep(wDate, wAmt, wNote);
    for (int i=0; i<transaction_list.size(); i++) {
        Date& d = transaction_list[i].date;
        std::ostringstream ds; 
        ds << std::setfill('0') << std::setw(2) << d.day << '/'
           << std::setw(2) << d.month << '/' << d.year;
        std::cout << "| " << std::left << std::setw(wDate) << ds.str()
                  << " | " << std::right << std::setw(wAmt) << formatMoney(transaction_list[i].amount)
                  << " | " << std::left << std::setw(wNote) << cut(transaction_list[i].note, wNote) << " |\n";
    }
    printSep(wDate, wAmt, wNote);
    if (transaction_list.size() == 0) std::cout << "(No transactions yet)\n";
    std::cerr << "Press any key to return to dashboard ";
    char c;
    std::cin >> c;
    std::cin.ignore();
    return;
}
 
// convert Date to int for comparision
int dateToInt(const Date& d) {
        return d.year * 10000 + d.month * 100 + d.day;
    };
 
// Recurring transaction features
void ConsoleUI::printRecurringTransaction(int type, DynamicArray<Month_Transaction> monthly_transaction_list){
    std::string transaction_type = (type==1) ? "income" : "expense";
    std::cout << "Monthly " << transaction_type << " list: " << '\n';
    const int wNo = 4, wDate = 10, wAmt = 26, wNote = 30;
 
    DynamicArray<int> sep; sep.push_back(wNo); sep.push_back(wDate); sep.push_back(wAmt); sep.push_back(wNote);
    printSepTemp(sep);
    std::cout << "| "  << std::left << std::setw(wNo) << "No"
              << " | " << std::left << std::setw(wDate) << "Date"
              << " | " << std::right << std::setw(wAmt) << "Amount"
              << " | " << std::left << std::setw(wNote) << "Note" << " |\n";
    printSepTemp(sep);
    for (int i=0; i<monthly_transaction_list.size(); i++) {
        Date& d = monthly_transaction_list[i].nextday;
        std::ostringstream ds; // ghép ngày thành dd/mm/yyyy
        ds << std::setfill('0') << std::setw(2) << d.day << '/'
           << std::setw(2) << d.month << '/' << d.year;
        std::cout << "| " << std::left << std::setw(wNo) << i+1
                  << " | " << std::left << std::setw(wDate) << ds.str()
                  << " | " << std::right << std::setw(wAmt) << formatMoney(monthly_transaction_list[i].amount)
                  << " | " << std::left << std::setw(wNote) << cut(monthly_transaction_list[i].note, wNote) << " |\n";
    }
    printSepTemp(sep);
    return;
}
 
void ConsoleUI::addRecurringTransaction(int type) {
    UI.clearScreen();
    DynamicArray<Wallet> wallet_list; int choice{};
    WM.getAllWallet(wallet_list);
 
    if (wallet_list.size() == 0){
        std::cout << RED << "Warning: No wallet exist, can't add transaction!" << RESET << "\n";
        UI.returnToDashboard();
        return;
    }
 
    DynamicArray<Month_Transaction> monthly_transaction_list;
    TM.getAllRecurringTransaction(monthly_transaction_list, type);
 
    std::string transaction_type = (type==1) ? "income" : "expense";
    DynamicArray<Category> category_list;
    CM.getAllCategories(category_list, type);
    std::string title = (type==1) ? "ADD MONTHLY INCOME " : "ADD MONTHLY EXPENSE"; 
    printTitle(title);       
    printRecurringTransaction(type, monthly_transaction_list);
 
    if (category_list.size() == 0){
        std::cout << RED << "Warning: The category_list is empty!" << RESET << "\n";
        UI.returnToDashboard();
        return;
    }                                    
    Date begin; Date end;
 
    while (true){
        while (true){
            std::cout << "Enter start date (dd mm yyyy): ";
            if (!(std::cin >> begin.day >> begin.month >> begin.year)) {
                std::cin.clear();
                std::cin.ignore(1000, '\n');
                std::cout << RED << "Invalid date! Try again!" << RESET << "\n";
                continue;
            }
            if (begin.isValidDate()){
                break;
            }
            else {
                std::cout << RED << "Invalid date! Try again!" << "\n";
            }
        }
 
        while (true){
            std::cout << "Enter end date (dd mm yyyy): ";
            if (!(std::cin >> end.day >> end.month >> end.year)) {
                std::cin.clear();
                std::cin.ignore(1000, '\n');
                std::cout << RED << "Invalid date! Try again!" << RESET << "\n";
                continue;
            }
            if (end.isValidDate()){
                break;
            }
            else {
                std::cout << "Invalid date! Try again!\n";
            }
        }
 
        if (dateToInt(begin) <= dateToInt(end)) break;
        else {
            std::cout << RED << "Invalid date range! Try again\n" << RESET;
        }
    }
 
    printWalletList(wallet_list);
    std::cout << std::string(width, '-') << '\n';
    std::cout << "Select a wallet (or 0 to cancel): "; 
    while (true) {
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(1000, '\n');
            std::cout << RED << "Invalid input, please retry: " << RESET;
            continue;
        }
        if (choice<=wallet_list.size() && choice>0) {
            break;
        }
        if (choice == 0){
            UI.addRecurringTransaction(type);
        }
        else {
            std::cin.clear();            
            std::cin.ignore(1000, '\n'); 
            std::cout << RED << "Invalid input, please retry: " << RESET;
        }
    }
    std::string wallet_id = wallet_list[choice-1].id;
    std::cout << '\n'; // NEW
    printCategoryList(category_list);
    std::cout << std::string(width, '-') << '\n';
    std::cout << "Select a category: "; 
    while (true) {
        if (std::cin >> choice && choice<=category_list.size() && choice>0) {
            break;
        }
        else {
            std::cin.clear();          
            std::cin.ignore(1000, '\n'); 
            std::cout << RED << "Invalid input, please retry: " << RESET;
        }
    }
    std::string category_id = category_list[choice-1].id;
    long long amount{}; Date date; std::string note{}; 
    std::cout << std::string(width, '-') << '\n'; // NEW
    std::cout << "Amount: ";
    while (!(std::cin >> amount) || amount <= 0) { // NEW: chặn nhập sai số tiền
        std::cin.clear();
        std::cin.ignore(1000, '\n');
        std::cout << RED << "Invalid amount, please retry: " << RESET;
    }
    std::cout << "Monthly " << transaction_type << " note: "; 
    std::cin.ignore(100, '\n');
    std::getline(std::cin, note);
    if (TM.addMonth_Transaction(begin, end, wallet_id, category_id, amount, note, type)) {
        std::cout << GREEN << "Added monthly " << transaction_type << " successfully!" << RESET << '\n';
    }
    else {
        std::cout << RED << "Failed to add monthly " << transaction_type << ", please try again." << RESET << '\n';
    }
    //UI.returnToDashboard();
    UI.displayDashBoard();
    return;
}
void ConsoleUI::deleteRecurringTransaction(int type) {
    UI.clearScreen();
    DynamicArray<Month_Transaction> monthly_transaction_list; int choice{};
    TM.getAllRecurringTransaction(monthly_transaction_list, type);
 
    std::string transaction_type = (type==1) ? "income" : "expense";
    std::string title = (type==1) ? "DELETE MONTHLY INCOME" : "DELETE MONTHLY EXPENSE"; 
    printTitle(title);                                           
    if (monthly_transaction_list.size() == 0) {
        std::cout << RED << "Warning: There is no monthly " + transaction_type << RESET << '\n';
        UI.returnToDashboard();
        return;
        
    }
    printRecurringTransaction(type, monthly_transaction_list);
    std::cout << std::string(width, '-') << '\n';
    std::cout << "Enter monthly " << transaction_type << " index to delete (or 0 to cancel): " << "\n";
    while (true) {
        std::cin >> choice;
        if (choice == 0){
            UI.transactionManagementMenu(type);
        }
        if (choice <= monthly_transaction_list.size() && choice > 0) {
            TM.deleteMonth_Transaction(monthly_transaction_list[choice-1].id);
            std::cout << GREEN << "Deleted successfully!" << RESET << '\n'; // NEW
            break;
        }
        else {
            std::cout << RED << "Invalid index, please retry: " << RESET;
        }
    }
    UI.returnToDashboard();
    return;
}
// Wallet features
void ConsoleUI::newWallet() {
    std::string wallet_name{};
    std::cout << "Enter new wallet name (or 0 to cancel): ";
    std::cin.ignore(100, '\n');
    std::getline(std::cin, wallet_name);
    if (wallet_name == "0") {
        UI.walletManagementMenu();
        return;
    }
    if (WM.addWallet(wallet_name)) std::cout << GREEN << "Wallet added successfully!" << RESET << '\n';
    else std::cout << RED << "Error: please try again!" << RESET << '\n'; 
    UI.returnToDashboard();
    return;
}
void ConsoleUI::deleteWallet(DynamicArray<Wallet>& wallet_list) {
    int choice{};
 
    if (wallet_list.size() == 0){
        std::cout << RED << "Warning: The wallet list is empty!" << RESET << "\n";
        UI.returnToDashboard();
        return;
    }
    std::cout << "Enter the wallet index to delete (or 0 to cancel): ";
    while (true) {
        // input
        std::cin >> choice;
        if (choice == 0){
            UI.walletManagementMenu();
            return;
        }
        // valid input
        if (choice <= wallet_list.size() && choice > 0) {
            string chosenId = wallet_list[choice-1].id;
            int result = WM.deleteWallet(chosenId);
            if (result == -1) {
                std::cout << "You must transfer all remaining funds to another wallet before deleting " << wallet_list[choice-1].name << ".\n"
                     << "Enter the destination wallet number (or 0 to cancel): ";
                int to{};
                while (true) {
                    // input destination
                    std::cin >> to;
                    // cancel
                    if (to == 0) {
                        std::cout << "Wallet deletion cancelled.\n";
                        returnToDashboard();
                        return;
                    }
                    // valid input
                    if (to > 0 && to <= wallet_list.size() && to != choice) {
                        string destinationId = wallet_list[to-1].id;
                        // insuccess transfer
                        if (!TM.transferBalance(chosenId, destinationId, Date::get_current_date())) {
                            std::cout << RED << "Transfer failed, wallet not deleted.\n"
                                << "Please try again" << RESET << '\n';
                            // return to dashboard on press
                            std::cerr << "Press any key to return to dashboard ";
                            char c;
                            std::cin >> c;
                            std::cin.ignore();
                            return;
                        }
                        // success transfer
                        result = WM.deleteWallet(chosenId);
                        break;
                    }
                    // invalid input
                    else {
                        std::cout << RED << "Invalid index, please retry (or 0 to cancel): " << RESET;
                    }
                }
            }  
            // recurring exist for this wallet
            if (result > 0) {
                string confirmMessage;
                std::cout << "There are " << result << " recurring transactions attached to " << wallet_list[choice-1].name
                     << ", do you still want to delete this wallet? (YES/...): ";
                std::cin.ignore(1000,'\n');
                std::getline(std::cin, confirmMessage);

                if (confirmMessage == "YES")
                    result = WM.deleteWallet(wallet_list[choice-1].id, true);
            }
            // success
            if (result == 0) 
                std::cout << GREEN << "Wallet deleted!" << RESET << '\n';
            // failed
            else 
                std::cout << RED << "Cannot delete this wallet!" << RESET << '\n';
            break;
        }
        // invalid input
        else {
            std::cout << RED << "Invalid index, please retry: " << RESET;
        }
    }
    UI.returnToDashboard();
    return;
}
void ConsoleUI::renameWallet(DynamicArray<Wallet>& wallet_list) {
    int choice{};
 
    if (wallet_list.size() == 0){
        std::cout << RED << "Warning: The wallet list is empty!" << RESET << "\n";
        UI.returnToDashboard();
        return;
    }

    std::cout << "Enter wallet index to rename: ";
    while (true) {
        std::cin >> choice;
        if (choice <= wallet_list.size() && choice > 0) {
            string new_name;
            std::cin.ignore(100, '\n');
            std::cout << "Rename " << wallet_list[choice-1].name << " to: ";
            std::getline(std::cin, new_name);
            WM.renameWallet(wallet_list[choice-1].id, new_name);
            std::cout << GREEN << "Renamed to: " << new_name << RESET << '\n'; // NEW (thay cho dòng debug cũ)
            break;
        }
        else {
            std::cout << RED << "Invalid index, please retry: " << RESET;
        }
    }
    UI.returnToDashboard();
    return;
}
// Category features
void ConsoleUI::newCategory(int type) {
    std::string category_name{};
    std::string category_type = (type==1) ? "income source" : "expense category";
    std::cout << "Enter new " << category_type << " name: ";
    std::cin.ignore(100, '\n');
    std::getline(std::cin, category_name);
    CM.addCategory(category_name, type);
    std::cout << GREEN << "Added successfully!" << RESET << '\n'; // NEW
    UI.returnToDashboard();
    return;
}
 
void ConsoleUI::deleteCategory(DynamicArray<Category>& category_list, int type) {
    int choice{};
 
    if (category_list.size() == 0){
        std::cout << RED << "Warning: The category list is empty!" << RESET << "\n";
        UI.returnToDashboard();
        return;
    }
 
    std::string category_type = (type==1) ? "income source" : "expense category";
    std::cout << "Enter " << category_type << " index to delete (or 0 to cancel): ";
    while (true) {
        // input
        std::cin >> choice;
        if (choice == 0) {
            UI.categoryManagementMenu(type);
        }
        // valid input
        if (choice <= category_list.size() && choice > 0) {
            std::string chosenId = category_list[choice-1].id;
            std::string chosenName = category_list[choice-1].name;
            int result = CM.deleteCategory(chosenId, type);
            if (result > 0) {
                std::cerr << "There are " << result << " monthly transactions attached to " << chosenName << ".\n"
                          << "Do you still want to delete this wallet? (YES/...): ";
                std::string confirmMessage{};
                std::cin.ignore(1000, '\n'); 
                std::getline(std::cin, confirmMessage);
                if (confirmMessage == "YES") {
                    result = CM.deleteCategory(chosenId, type, true);
                }
                else {
                    std::cout << "Cancelled. Wallet kept." << '\n';
                    break;
                }
            }
            if (result == 0)
                std::cout << GREEN << "Category deleted successfully!" << RESET << '\n';
            else 
                std::cout << RED << "Error: Cannot delete category, please try again later!" << RESET << '\n';
            break;
        }
        // invalid input
        else {
            std::cout << RED << "Invalid index, please retry: " << RESET;
        }
    }
    UI.returnToDashboard();
    return;
}
 
void ConsoleUI::renameCategory(DynamicArray<Category>& category_list, int type) {
    int choice{};
 
    if (category_list.size() == 0){
        std::cout << RED << "Warning: The category list is empty!" << RESET << "\n";
        UI.returnToDashboard();
        return;
    }
 
    std::string category_type = (type==1) ? "income source" : "expense category";
    std::cout << "Enter " << category_type << " index to rename: ";
    while (true) {
        std::cin >> choice;
        if (choice <= category_list.size() && choice > 0) {
            std::string new_name;
            std::cout << "Enter " << category_list[choice-1].name << " new name: ";
            std::cin.ignore(100, '\n');
            std::getline(std::cin, new_name);
            if (CM.renameCategory(category_list[choice-1].id, new_name, type))
                std::cout << GREEN << "Renamed successfully!" << RESET << '\n';
            else 
                std::cout << RED << "Rename unsuccessfully." << RESET << '\n';
            break;
        }
        else {
            std::cout << RED << "Invalid index, please retry: " << RESET;
        }
    }
    UI.returnToDashboard();
    return;
}
// public:
bool ConsoleUI::displayDashBoard() {
    UI.clearScreen();
    std::string title = "DASHBOARD";
    DynamicArray<Wallet> wallet_list; long long total_balance{}; // FIX: int -> long long
    WM.getAllWallet(wallet_list);
    for (int i=0; i<wallet_list.size(); i++) {
        total_balance+=wallet_list[i].balance;
    }
    DynamicArray<string> choices;
    choices.push_back("Wallet Management");
    choices.push_back("Expense Management");
    choices.push_back("Income Management");
    choices.push_back("Statistics view");
 
    printTitle(title);
    std::cout << BOLD << "Total balance: " << GREEN << formatMoney(total_balance) << " VND" << RESET << "\n\n"; // NEW
    printWalletList(wallet_list);
    int remaining_recurring = TM.check_Recurring();
    if (remaining_recurring > 0) {
        std::cout << RED << BOLD << "You have " << remaining_recurring << " monthly expense unpaid." << '\n';
    }
    int navigation = userChoice(choices);
    int type{};
    switch (navigation) {
        case 1:
            UI.walletManagementMenu();
            break;
        case 2:
            type = 0; // Expense
            UI.transactionManagementMenu(type);
            break;
        case 3:
            type = 1; // Income
            UI.transactionManagementMenu(type);
            break;
        case 4:
            UI.statisticsMenu();
            break;
        case 0:
            UI.exitApp();
            break;
    }
    return true;
}
 
void ConsoleUI::transactionManagementMenu(int type) {
    UI.clearScreen();
    //get and process data
    std::string transaction_type = (type==1) ? "Income" : "Expense";
    std::string title = (type==1) ? "INCOME MANAGEMENT MENU" : "EXPENSE MANAGEMENT MENU";
    DynamicArray<Wallet> wallet_list; long long total_balance{}; // FIX: int -> long long
    WM.getAllWallet(wallet_list);
    for (int i=0; i<wallet_list.size(); i++) {
        total_balance+=wallet_list[i].balance;
    }
    DynamicArray<string> choices;
    choices.push_back("Add a new " + transaction_type);
    choices.push_back(transaction_type +  " history");
    choices.push_back("Add a new monthly " + transaction_type);
    choices.push_back("Delete a monthly " + transaction_type);
    choices.push_back("Manage " + transaction_type + ((type==1) ? " source" : " category"));
    choices.push_back("Return to dashboard");
    //screen
    printTitle(title);
    std::cout << BOLD << "Total balance: " << GREEN << formatMoney(total_balance) << " VND" << RESET << "\n\n"; // NEW
    printWalletList(wallet_list);
    int navigation = userChoice(choices);
    switch (navigation) {
        case 1:
            UI.addTransaction(type);
            break;
        case 2:
            UI.transactionHistory(type);
            break;
        case 3:
            UI.addRecurringTransaction(type);
            break;
        case 4:
            UI.deleteRecurringTransaction(type);
            break;
        case 5:
            UI.categoryManagementMenu(type);
            break;
        case 6:
            UI.displayDashBoard();
            break;
        case 0:
            UI.exitApp();
    }
    return;
}
void ConsoleUI::walletManagementMenu() {
    UI.clearScreen();
    //get and process data
    std::string title = "WALLET MANAGEMENT MENU";
    DynamicArray<Wallet> wallet_list; long long total_balance{};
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
    std::cout << BOLD << "Total balance: " << GREEN << formatMoney(total_balance) << " VND" << RESET << "\n\n"; // NEW
    printWalletList(wallet_list);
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
        case 0:
            UI.exitApp();
    }
    return;
}
void ConsoleUI::categoryManagementMenu(int type) {
    UI.clearScreen();
    //get and process data
    std::string title = (type==1) ? "INCOME SOURCE MANAGEMENT MENU" : "EXPENSE CATEGORY MANAGEMENT MENU";
    DynamicArray<Category> category_list;
    CM.getAllCategories(category_list, type);
    DynamicArray<string> choices;
    std::string category_type = (type==1) ? "income source" : "expense category"; // FIX: "expense source" -> "expense category"
    choices.push_back("Add a new " + category_type);
    choices.push_back("Delete an " + category_type);
    choices.push_back("Rename an " + category_type);
    choices.push_back("Return to dashboard");
    //screen
    printTitle(title);
    printCategoryList(category_list);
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
        case 0:
            UI.exitApp();
    }
    return;
}
// Statistics here 
// Nguyen Ngoc Quynh Thi
 
void ConsoleUI::statisticsMenu(){
    UI.clearScreen();
    std::string title = "STATISTICS MENU";
    DynamicArray<string> choices;
    choices.push_back("View time-based statistics over a certain period");
    choices.push_back("View wallet-based statistics over a certain period");
    choices.push_back("View annual income/expense overview"); 
    choices.push_back("Annual income breakdown");
    choices.push_back("Annual expense breakdown");
    choices.push_back("Return to dashboard");               
    printTitle(title);
 
    int navigation = userChoice(choices);
    switch (navigation) {
        case 1:
            UI.timeBasedStatistics();
            break;
        case 2:
            UI.walletBasedStatistics();
            break;
        case 3:
            UI.annualOverview();
            break;
        case 4:
            UI.annualIncomeBreakdown();
            break;
        case 5:
            UI.annualExpenseBreakdown();
            break;
        case 6:
            UI.displayDashBoard();
            break;
        case 0:
            UI.exitApp();
    }
    return;
} 
 
void ConsoleUI::timeBasedStatistics() {
    UI.clearScreen();
    DynamicArray<Transaction> income_list;
    DynamicArray<Transaction> expense_list;
 
    TM.getAllTransaction(income_list, 1); // type 1: Income
    TM.getAllTransaction(expense_list, 0); // type 0: Expense
    std::string title = "TIME-BASED STATISTICS";
    printTitle(title);
 
    Date startDate, endDate;
 
    while (true){
        while (true){
            std::cout << "Enter start date (dd mm yyyy): ";
            if (!(std::cin >> startDate.day >> startDate.month >> startDate.year)) {
                std::cin.clear();
                std::cin.ignore(1000, '\n');
                std::cout << RED << "Invalid date! Try again!" << RESET << "\n";
                continue;
            }
            if (endDate.isValidDate()){
                break;
            }
            else {
                std::cout << "Invalid date! Try again!" << "\n";
            }
        }
 
        while (true){
            std::cout << "Enter end date (dd mm yyyy): ";
            if (!(std::cin >> endDate.day >> endDate.month >> endDate.year)) {
                std::cin.clear();
                std::cin.ignore(1000, '\n');
                std::cout << RED << "Invalid date! Try again!" << RESET << "\n";
                continue;
            }
            if (endDate.isValidDate()){
                break;
            }
            else {
                std::cout << "Invalid date! Try again!\n";
            }
        }
 
        if (dateToInt(startDate) <= dateToInt(endDate)) break;
        else {
            std::cout << RED << "Invalid date range! Try again\n" << RESET;
        }
    }
 
    int start = dateToInt(startDate);
    int end = dateToInt(endDate);
 
    long long totalIncome = 0;
    long long totalExpense = 0;
 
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
 
    long long netBalance = totalIncome - totalExpense;
    std::cout << '\n';
    printBanner("FINANCIAL SUMMARY", width);     // dòng trên
 
    std::cout << "Period: ";
    startDate.displayDate();
    std::cout << " - ";
    endDate.displayDate();
    std::cout << '\n' << std::string(width, '-') << '\n';
 
    const int labelW = 15;                       // độ dài "Total Income : "
    const int numW   = (int)width - labelW - 4;  // 4 = độ dài " VND"
 
    std::cout << "Total Income : " << GREEN << std::setw(numW) << formatMoney(totalIncome) << " VND" << RESET << '\n';
    std::cout << "Total Expense: " << RED   << std::setw(numW) << formatMoney(totalExpense) << " VND" << RESET << '\n';
 
    std::cout << std::string(width, '-') << '\n';
 
    std::cout << "Net Balance  : " << (netBalance >= 0 ? GREEN : RED)
              << std::setw(numW) << formatMoney(netBalance) << " VND" << RESET << '\n';
 
    std::cout << CYAN << std::string(width, '=') << RESET << '\n';  
 
    std::cerr << "Press any key to return to dashboard ";
    char c;
    std::cin >> c;
    std::cin.ignore();
    return;
}
 
// Wallet-based Statistics
void ConsoleUI::walletBasedStatistics() {
    UI.clearScreen();
 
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
 
        std::cout << RED << "Invalid choice, please retry: " << RESET;
    }
 
    Wallet selectedWallet = walletList[choice - 1];
 
    Date startDate, endDate;
 
    while (true){
        while (true){
            std::cout << "Enter start date (dd mm yyyy): ";
            if (!(std::cin >> startDate.day >> startDate.month >> startDate.year)) {
                std::cin.clear();
                std::cin.ignore(1000, '\n');
                std::cout << RED << "Invalid date! Try again!" << RESET << "\n";
                continue;
            }
            if (endDate.isValidDate()){
                break;
            }
            else {
                std::cout << "Invalid date! Try again!\n";
            }
        }
 
        while (true){
            std::cout << "Enter end date (dd mm yyyy): ";
            if (!(std::cin >> endDate.day >> endDate.month >> endDate.year)) {
                std::cin.clear();
                std::cin.ignore(1000, '\n');
                std::cout << RED << "Invalid date! Try again!" << RESET << "\n";
                continue;
            }
            if (endDate.isValidDate()){
                break;
            }
            else {
                std::cout << "Invalid date! Try again!\n";
            }
        }
 
        if (dateToInt(startDate) <= dateToInt(endDate)) break;
        else {
            std::cout << RED << "Invalid date range! Try again\n" << RESET;
        }
    }
    int start = dateToInt(startDate);
    int end = dateToInt(endDate);
 
 
    DynamicArray<Transaction> incomeList;
    DynamicArray<Transaction> expenseList;
 
    TM.getAllTransaction(incomeList, 1);
    TM.getAllTransaction(expenseList, 0);
 
    long long totalIncome = 0;
 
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
    long long totalExpense = 0;
 
    for (int i = 0; i < expenseList.size(); i++) {
 
        Transaction& ts = expenseList[i];
 
        int transactionDate = dateToInt(ts.date);
 
        if (ts.wallet_id == selectedWallet.id &&
            transactionDate >= start &&
            transactionDate <= end) {
 
            totalExpense += ts.amount;
        }
    }
 
    long long netBalance = totalIncome - totalExpense;
 
    const int labelW = 15;                       // độ dài "Total Income : "
    const int numW   = (int)width - labelW - 4;  // 4 = độ dài " VND"
 
    std::cout << '\n';
    
    printBanner("WALLET SUMMARY", width);
 
    std::cout << "Wallet: " << selectedWallet.name << '\n';
 
    std::cout << "Period: ";
    startDate.displayDate();
    std::cout << " - ";
    endDate.displayDate();
    std::cout << '\n' << std::string(width, '-') << '\n';
 
    std::cout << "Total Income : " << GREEN << std::setw(numW) << formatMoney(totalIncome) << " VND" << RESET << '\n';
    std::cout << "Total Expense: " << RED   << std::setw(numW) << formatMoney(totalExpense) << " VND" << RESET << '\n';
 
    std::cout << std::string(width, '-') << '\n';
 
    std::cout << "Net Balance  : " << (netBalance >= 0 ? GREEN : RED)
              << std::setw(numW) << formatMoney(netBalance) << " VND" << RESET << '\n';
 
    std::cout << CYAN << std::string(width, '=') << RESET << '\n';
 
    std::cerr << "Press any key to return to dashboard ";
    char c;
    std::cin >> c;
    std::cin.ignore();
    return;
}
 
// Annual Income/Expense Overview
void ConsoleUI::annualOverview() {
    UI.clearScreen();
    std::string title = "ANNUAL INCOME/EXPENSE OVERVIEW";
    printTitle(title);
 
    int n{};
    std::cout << "How many years do you want to view? ";
    while (!(std::cin >> n) || n <= 0) {
        std::cin.clear();
        std::cin.ignore(1000, '\n');
        std::cout << RED << "Invalid number, please try again: " << RESET;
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
                std::cout << RED << "Year already selected, please enter another: " << RESET;
                continue;
            }
            std::cin.clear();
            std::cin.ignore(1000, '\n');
            std::cout << RED << "Invalid year, please retry: " << RESET;
        }
        years.push_back(y);
    }
 
 
    DynamicArray<Transaction> incomeList;
    DynamicArray<Transaction> expenseList;
    TM.getAllTransaction(incomeList, 1);  
    TM.getAllTransaction(expenseList, 0); 
 
    long long grandIncome = 0;
    long long grandExpense = 0;
 
 
    std::cout << "\n" << CYAN << std::string(64, '=') << RESET << '\n';
    std::cout << BOLD << std::left  << std::setw(8)  << "Year"
              << std::right << std::setw(18) << "Total Income"
              << std::setw(18) << "Total Expense"
              << std::setw(20) << "Net Balance" << RESET << '\n';
    std::cout << std::string(64, '-') << '\n';
 
    for (int i = 0; i < years.size(); i++) {
        long long yearIncome = 0;
        long long yearExpense = 0;
 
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
                  << std::right << std::setw(18) << formatMoney(yearIncome)
                  << std::setw(18) << formatMoney(yearExpense)
                  << std::setw(20) << formatMoney(yearIncome - yearExpense) << '\n';
    }
 
    if (years.size() > 1) {
        std::cout << std::string(64, '-') << '\n';
        std::cout << BOLD << std::left  << std::setw(8)  << "TOTAL"
                  << std::right << std::setw(18) << formatMoney(grandIncome)
                  << std::setw(18) << formatMoney(grandExpense)
                  << std::setw(20) << formatMoney(grandIncome - grandExpense) << RESET << '\n';
    }
    std::cout << CYAN << std::string(64, '=') << RESET << '\n';
    std::cout << "(All amounts in VND)\n";
 
    std::cerr << "Press any key to return to dashboard ";
    char c;
    std::cin >> c;
    std::cin.ignore();
    return;
}
//HuynhNhan
void ConsoleUI::annualIncomeBreakdown() {
    UI.clearScreen();
 
    std::string title = "ANNUAL INCOME BREAKDOWN";
    printTitle(title);
 
    int n{};
    std::cout << "How many years do you want to view? ";
    while (!(std::cin >> n) || n <= 0) {
        std::cin.clear();
        std::cin.ignore(1000, '\n');
        std::cout << RED << "Invalid number, please try again: " << RESET;
    }
 
    DynamicArray<int> years;
    for (int i = 0; i < n; i++) {
        int y{};
        std::cout << "Enter year " << i + 1 << ": ";
        while (true) {
            if (std::cin >> y && y >= 1500 && y <= 3000) {
                bool duplicated = false;
                for (int j = 0; j < years.size(); j++) {
                    if (years[j] == y) { duplicated = true; break; }
                }
                if (!duplicated) break;
                std::cout << RED << "Year already selected, please enter another: " << RESET;
                continue;
            }
            std::cin.clear();
            std::cin.ignore(1000, '\n');
            std::cout << RED << "Invalid year (1500 - 3000), please retry: " << RESET;
        }
        years.push_back(y);
    }
 
    DynamicArray<Transaction> transactionList;
    DynamicArray<Category> categoryList;
    TM.getAllTransaction(transactionList, 1);
    CM.getAllCategories(categoryList, 1);
 
    // total amount of each category in the selected years
    long long total = 0;
    for (int i = 0; i < categoryList.size(); i++) {
        categoryList[i].amount = 0;
    }
    for (int i = 0; i < transactionList.size(); i++) {
        bool selected = false;
        for (int j = 0; j < years.size(); j++) {
            if (transactionList[i].date.year == years[j]) selected = true;
        }
        if (!selected) continue;
 
        total += transactionList[i].amount;
        for (int j = 0; j < categoryList.size(); j++) {
            if (categoryList[j].id == transactionList[i].category_id) {
                categoryList[j].amount += transactionList[i].amount;
            }
        }
    }
 
    // sort tu lon den be theo amount
    for (int i = 0; i < categoryList.size() - 1; i++) {
        for (int j = 0; j < categoryList.size() - 1 - i; j++) {
            if (categoryList[j].amount < categoryList[j + 1].amount) {
                Category temp = categoryList[j];
                categoryList[j] = categoryList[j + 1];
                categoryList[j + 1] = temp;
            }
        }
    }
 
    std::cout << "\n" << CYAN << std::string(64, '=') << RESET << '\n';
    std::cout << BOLD << std::left << std::setw(40) << "Income Source"
              << std::right << std::setw(24) << "Amount" << RESET << '\n';
    std::cout << std::string(64, '-') << '\n';
 
    for (int i = 0; i < categoryList.size(); i++) {
        std::cout << std::left << std::setw(40) << cut(categoryList[i].name, 38)
                  << std::right << std::setw(24) << formatMoney(categoryList[i].amount) << '\n';
    }
 
    std::cout << std::string(64, '-') << '\n';
    std::cout << BOLD << std::left << std::setw(40) << "Total Income" << GREEN
              << std::right << std::setw(24) << formatMoney(total) << RESET << '\n';
    std::cout << CYAN << std::string(64, '=') << RESET << '\n';
    std::cout << "(All amounts in VND)\n";
 
    std::cerr << "Press any key to return to dashboard ";
    char c;
    std::cin >> c;
    std::cin.ignore();
    return;
}
 
void ConsoleUI::annualExpenseBreakdown() {
    UI.clearScreen();
 
    std::string title = "ANNUAL EXPENSE BREAKDOWN";
    printTitle(title);
 
    int n{};
    std::cout << "How many years do you want to view? ";
    while (!(std::cin >> n) || n <= 0) {
        std::cin.clear();
        std::cin.ignore(1000, '\n');
        std::cout << RED << "Invalid number, please try again: " << RESET;
    }
 
    DynamicArray<int> years;
    for (int i = 0; i < n; i++) {
        int y{};
        std::cout << "Enter year " << i + 1 << ": ";
        while (true) {
            if (std::cin >> y && y >= 1500 && y <= 3000) {
                bool duplicated = false;
                for (int j = 0; j < years.size(); j++) {
                    if (years[j] == y) { duplicated = true; break; }
                }
                if (!duplicated) break;
                std::cout << RED << "Year already selected, please enter another: " << RESET;
                continue;
            }
            std::cin.clear();
            std::cin.ignore(1000, '\n');
            std::cout << RED << "Invalid year (1500 - 3000), please retry: " << RESET;
        }
        years.push_back(y);
    }
 
    DynamicArray<Transaction> transactionList;
    DynamicArray<Category> categoryList;
    TM.getAllTransaction(transactionList, 0);
    CM.getAllCategories(categoryList, 0);
 
    // total amount of each category in the selected years
    long long total = 0;
    for (int i = 0; i < categoryList.size(); i++) {
        categoryList[i].amount = 0;
    }
    for (int i = 0; i < transactionList.size(); i++) {
        bool selected = false;
        for (int j = 0; j < years.size(); j++) {
            if (transactionList[i].date.year == years[j]) selected = true;
        }
        if (!selected) continue;
 
        total += transactionList[i].amount;
        for (int j = 0; j < categoryList.size(); j++) {
            if (categoryList[j].id == transactionList[i].category_id) {
                categoryList[j].amount += transactionList[i].amount;
            }
        }
    }
 
    // sort tu lon den be theo amount
    for (int i = 0; i < categoryList.size() - 1; i++) {
        for (int j = 0; j < categoryList.size() - 1 - i; j++) {
            if (categoryList[j].amount < categoryList[j + 1].amount) {
                Category temp = categoryList[j];
                categoryList[j] = categoryList[j + 1];
                categoryList[j + 1] = temp;
            }
        }
    }
 
    std::cout << "\n" << CYAN << std::string(64, '=') << RESET << '\n';
    std::cout << BOLD << std::left << std::setw(40) << "Expense Category"
              << std::right << std::setw(24) << "Amount" << RESET << '\n';
    std::cout << std::string(64, '-') << '\n';
 
    for (int i = 0; i < categoryList.size(); i++) {
        std::cout << std::left << std::setw(40) << cut(categoryList[i].name, 38)
                  << std::right << std::setw(24) << formatMoney(categoryList[i].amount) << '\n';
    }

    std::cout << std::string(64, '-') << '\n';
    std::cout << BOLD << std::left << std::setw(40) << "Total Expense" << RED
              << std::right << std::setw(24) << formatMoney(total) << RESET << '\n';
    std::cout << CYAN << std::string(64, '=') << RESET << '\n';
    std::cout << "(All amounts in VND)\n";
 
    std::cerr << "Press any key to return to dashboard ";
    char c;
    std::cin >> c;
    std::cin.ignore();
    return;
}