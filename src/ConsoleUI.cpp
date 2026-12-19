#include "../include/ConsoleUI.h"
#include "../include/utils.h"
#include <iostream>
#include <iomanip>
#include <sstream>   // NEW: ghép chuỗi ngày
#include <cstdlib>   // NEW: system("cls")
#include <thread>
#include <chrono>
#include <algorithm> // cho std::max
 
using namespace std;

// ===================== NEW: HÀM PHỤ LÀM ĐẸP =====================
static const std::string GREEN = "\033[32m";
static const std::string RED   = "\033[31m";
static const std::string CYAN  = "\033[36m";
static const std::string BOLD  = "\033[1m";
static const std::string RESET = "\033[0m";
static const std::string YELLOW = "\033[33m";
static const std::string MAGENTA = "\033[35m";
static const std::string GRAY = "\033[90m";
static const std::string WHITE = "\033[97m";
// ==================== HÀM BỐ CỤC =========================
std::string center(const std::string& s, int width) {
    int len = s.length();
    if (width <= len) {
        return s.substr(0, width - 3) + "...";
    }
    int left_padding = (width - len) / 2 - 1;
    int right_padding = width - len - left_padding;
    return std::string(left_padding, ' ') + s + std::string(right_padding, ' ');
}

 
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
 
static std::string cut(const std::string& s, int w) {
    return (int)s.size() > w ? s.substr(0, w - 2) + ".." : s;
}

static void printSep(const int w[], int n) {
    for (int i = 0; i < n; i++)
        std::cout << '+' << std::string(w[i] + 2, '-');
    std::cout << "+\n";
}
// 1200000 -> "1,200,000"
static std::string formatMoney(long long n) {
    std::string s = std::to_string(n < 0 ? -n : n);
    for (int i = (int)s.size() - 3; i > 0; i -= 3) s.insert(i, ",");
    return (n < 0 ? "-" : "") + s;
}
// =================================================================
 
void ConsoleUI::inputDate(Date& date) {
    while (true) {
        if (!(std::cin >> date.day >> date.month >> date.year)) {
            std::cin.clear();
            std::cin.ignore(1000, '\n');
            std::cout << RED << "Invalid date! Try again!\n" << RESET;
            continue;
        }
        if (date.isValidDate())
            break; 
        else 
            std::cout << RED << "Invalid date! Try again!\n" << RESET;
    }
}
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
    std::cout << CYAN << BOLD << std::string(left, '=') << t << std::string(right, '=') << RESET << '\n';
}

void ConsoleUI::printWalletList(DynamicArray<Wallet>& wallet_list) {
    // data processing
    long long totalBalance{};
    for (int i=0; i<wallet_list.size(); i++) {
        totalBalance += wallet_list[i].balance;
    }

    // độ rộng cột: wBal tự tính theo chuỗi tiền dài nhất
    const int wNo = 4, wName = 25;
    int wBal = 36; // độ rộng tối thiểu
    wBal = std::max(wBal, (int)std::string("Balance (VND)").size());
    for (int i=0; i<wallet_list.size(); i++) {
        wBal = std::max(wBal, (int)formatMoney(wallet_list[i].balance).size());
    }
    wBal = std::max(wBal, (int)formatMoney(totalBalance).size());

    const int widths[] = {wNo, wName, wBal};
    const int wTitle[1] = {wNo + wName + wBal + 6};
    const std::string title = "WALLET LIST";

    printSep(wTitle, 1);
    std::cout << "| " << YELLOW << BOLD << center(title, wTitle[0]) << RESET << " |\n";
    printSep(widths, 3);
    std::cout << "| " << std::left  << std::setw(wNo)   << "No"
              << " | " << std::setw(wName) << "Wallet"
              << " | " << std::right << std::setw(wBal) << "Balance (VND)" << " |\n";
    printSep(widths, 3);
    for (int i=0; i<wallet_list.size(); i++) {
        std::cout << "| " << std::left << std::setw(wNo) << i+1
                  << " | " << std::left  << std::setw(wName) << cut(wallet_list[i].name, wName)
                  << " | " << std::right << std::setw(wBal)  << formatMoney(wallet_list[i].balance) << " |\n";
    }
    printSep(widths, 3);
    // setw đặt sát giá trị cần căn; mã màu in ngoài setw
    std::cout << "| " << BOLD << std::left << std::setw(wNo + wName + 3) << "Total balance:" << RESET
              << " | " << GREEN << BOLD << std::right << std::setw(wBal) << formatMoney(totalBalance) << RESET
              << " |\n";
    std::cout << std::left; // trả căn lề về mặc định
    printSep(wTitle, 1);
}

void ConsoleUI::printCategoryList(DynamicArray<Category>& category_list) {
    const int wNo = 4, wName = 20, wAmt = 36;
    const int width[] = {wNo, wName, wAmt};
    const int wTitle[1] = {wNo + wName + wAmt + 6};
    printSep(wTitle, 1);
    const std::string title = "CATEGORY LIST"; 
    std::cout << "| " << YELLOW << BOLD << center(title, wTitle[0]) << RESET << " |\n";
    printSep(width, 3);
    cout << "| " << std::left  << std::setw(wNo)   << "No"
         << " | " << std::setw(wName) << "Category"
         << " | " << std::right << std::setw(wAmt) << "Amount (VND)" << " |\n";
    printSep(width, 3);
    for (int i=0; i<category_list.size(); i++) {
        std::cout << "| " << std::left << std::setw(wNo) << i+1
                  << " | " << std::left  << std::setw(wName) << cut(category_list[i].name, wName)
                  << " | " << std::right << std::setw(wAmt)  << formatMoney((long long)category_list[i].amount) << " |\n";
    }
    printSep(width, 3);
    std::cout << std::left;
    return;
}
int ConsoleUI::userChoice(DynamicArray<std::string>& choices) {
    std::cout << '\n' << BOLD << "MENU" << RESET << '\n';
    std::cout << '\n'; // NEW
    for (int i=0; i<choices.size(); i++) {
       std::cout << "  [" << i+1 << "] " << choices[i] << '\n';
    }
    std::cout << RED << "  [0] EXIT" << RESET << '\n';
    std::cout << std::string(width, '=') << '\n';
    std::cout << YELLOW << "> " << RESET << "Type your choice here: ";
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

    if (category_list.size() == 0){ 
        std::cout << RED << "Warning: No category exist, can't add transaction!" << RESET << "\n";
        UI.returnToDashboard();
        return;
    }
    std::cout << std::string(width, '-') << '\n';
    std::cout << "Select a wallet (or 0 to cancel): "; 
    while (true) {
        if (!(std::cin >> choice)) {          // gõ chữ -> báo lỗi, không bị hiểu thành 0
            std::cin.clear();
            std::cin.ignore(1000, '\n');
            std::cout << RED << "Invalid input, please retry: " << RESET;
            continue;
        }
        if (choice == 0) {                    // hủy: về menu rồi thoát hàm này
            UI.transactionManagementMenu(type);
            return;
        }
        if (choice > 0 && choice <= (int)wallet_list.size()) {
            if (type == 0 && WM.getBalance(wallet_list[choice-1].id) <= 0) {
                std::cout << RED << "Selected wallet has 0 balance! Choose another wallet (or 0 to cancel): " << RESET;
                continue;
            }
            break;
        }
        std::cout << RED << "Invalid input, please retry: " << RESET;
    }
    std::string wallet_id = wallet_list[choice-1].id;
    long long balance = WM.getBalance(wallet_id);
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
    std::cout << "Amount (or 0 to cancel): ";
    while (true) {
        if (!(std::cin >> amount) || amount < 0) {
            std::cin.clear();
            std::cin.ignore(1000, '\n');
            std::cout << RED << "Invalid amount, please retry (or 0 to cancel): " << RESET;
            continue;
        }
        std::cin.ignore(1000, '\n');
        if (amount == 0) {
            UI.transactionManagementMenu(type);
            return;
        }
        if (type == 0 && amount > balance) {  
            std::cout << RED << "Not enough balance (current: " << formatMoney(balance)
                      << "), please retry (or 0 to cancel): " << RESET;
            continue;
        }
        break;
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
            std::cout << RED << "Date cannot be in the future! Try again!" << RESET << '\n';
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
    UI.displayDashBoard();  
    return;
}
 
void ConsoleUI::transactionHistory(int type) {
    UI.clearScreen();
    DynamicArray<Transaction> transaction_list;
    TM.getAllTransaction(transaction_list, type);

    // NEW: in dạng bảng
    std::string title = (type==1) ? "INCOME HISTORY" : "EXPENSE HISTORY";
    printTitle(title);
    const int wDate = 10, wWallet = 16, wCat = 16, wAmt = 16, wNote = 22;
    const int width[] = {wDate, wWallet, wCat, wAmt, wNote};
    printSep(width, 5);
    std::cout << "| " << std::left  << std::setw(wDate)   << "Date"
              << " | " << std::left  << std::setw(wWallet) << "Wallet"
              << " | " << std::left  << std::setw(wCat)    << "Category"
              << " | " << std::right << std::setw(wAmt)    << "Amount"
              << " | " << std::left  << std::setw(wNote)   << "Note" << " |\n";

    printSep(width, 5);
    for (int i=0; i<transaction_list.size(); i++) {
        Date& d = transaction_list[i].date;
        std::ostringstream ds; 
        std::string wName = WM.getNameByID(transaction_list[i].wallet_id);
        if (wName.empty()) wName = transaction_list[i].wallet_name;
        std::string cName = CM.getNamebyID(transaction_list[i].category_id, type);
        if (cName.empty()) cName = transaction_list[i].category_name;
        ds << std::setfill('0') << std::setw(2) << d.day << '/'
           << std::setw(2) << d.month << '/' << d.year;
        std::cout << "| " << std::left  << std::setw(wDate)   << ds.str()
                  << " | " << std::left  << std::setw(wWallet) << cut(wName, wWallet)
                  << " | " << std::left  << std::setw(wCat)    << cut(cName, wCat)
                  << " | " << std::right << std::setw(wAmt)    << formatMoney(transaction_list[i].amount)
                  << " | " << std::left  << std::setw(wNote)   << cut(transaction_list[i].note, wNote) << " |\n";
    }
    printSep(width, 5);
    if (transaction_list.size() == 0) std::cout << "(No transactions yet)\n";
    std::cerr << "Press any key to return to dashboard ";
    std::cin.ignore();
    char c;
    std::cin >> c;
    std::cin.ignore();
    return;
}
 
// Recurring transaction features
void ConsoleUI::printRecurringTransaction(int type, const DynamicArray<Month_Transaction>& monthly_transaction_list){
    const int wNo = 3, wNext = 10, wEnd = 10, wWallet = 11, wCat = 11, wNote = 12, wStatus = 6;
    int wAmt = 12;
    for (int i = 0; i < monthly_transaction_list.size(); i++) {
        wAmt = std::max(wAmt, (int)formatMoney(monthly_transaction_list[i].amount).size());
    }
    const int colWidths[8] = {wNo, wNext, wEnd, wWallet, wCat, wAmt, wNote, wStatus};
    const int wTitle[1] = {wNo + wNext + wEnd + wWallet + wCat + wAmt + wNote + wStatus + 21};
    const std::string title = (type==1) ? "MONTHLY INCOME LIST" : "MONTHLY EXPENSE LIST";

    auto fmtDate = [](const Date& d) {
        std::ostringstream ds;
        ds << std::setfill('0') << std::setw(2) << d.day << '/'
           << std::setw(2) << d.month << '/' << std::setw(4) << d.year;
        return ds.str();
    };

    printSep(wTitle, 1);
    std::cout << "| " << YELLOW << BOLD << center(title, wTitle[0]) << RESET << " |\n";

    printSep(colWidths, 8);
    std::cout << "| "  << std::left  << std::setw(wNo)     << "No"
              << " | " << std::left  << std::setw(wNext)   << "Next Date"
              << " | " << std::left  << std::setw(wEnd)    << "End Date"
              << " | " << std::left  << std::setw(wWallet) << "Wallet"
              << " | " << std::left  << std::setw(wCat)    << "Category"
              << " | " << std::right << std::setw(wAmt)    << "Amount"
              << " | " << std::left  << std::setw(wNote)   << "Note"
              << " | " << std::left  << std::setw(wStatus) << "Status" << " |\n";
    printSep(colWidths, 8);

    Date today = Date::get_current_date();
    for (int i=0; i<monthly_transaction_list.size(); i++) {
        const Month_Transaction& mt = monthly_transaction_list[i];
        std::string nextStr = fmtDate(mt.nextday);
        std::string endStr  = (mt.end.year == 1) ? "Infinite" : fmtDate(mt.end);
        std::string wName   = WM.getNameByID(mt.wallet_id);
        std::string cName   = CM.getNamebyID(mt.category_id, type);
        bool isUnpaid = (type == 0) &&
                        (mt.end.year == 1 || Date::compared(mt.nextday, mt.end) <= 0) &&
                        (Date::compared(mt.nextday, today) <= 0);

        std::cout << "| "  << std::left  << std::setw(wNo)     << i+1
                  << " | " << std::left  << std::setw(wNext)   << nextStr
                  << " | " << std::left  << std::setw(wEnd)    << endStr
                  << " | " << std::left  << std::setw(wWallet) << cut(wName, wWallet)
                  << " | " << std::left  << std::setw(wCat)    << cut(cName, wCat)
                  << " | " << std::right << std::setw(wAmt)    << formatMoney(mt.amount)
                  << " | " << std::left  << std::setw(wNote)   << cut(mt.note, wNote)
                  << " | " << (isUnpaid ? (RED + BOLD) : GREEN)
                  << std::left << std::setw(wStatus) << (isUnpaid ? "UNPAID" : "Active")
                  << RESET << " |\n";
    }
    printSep(colWidths, 8);
    if (monthly_transaction_list.size() == 0) {
        std::cout << "(No monthly transactions yet)\n";
    }
    std::cout << std::left;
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
                std::cout << RED << "Invalid date! Try again!" << RESET << "\n";
            }
        }
        cin.clear(); 
        std::cin.ignore(1000, '\n');  
        while (true){
            std::cout << "Enter end date (dd mm yyyy, leave empty for no end date): ";
            string line;
            std::getline(std::cin, line); 
            auto space = line.find_first_not_of(" \t\r"); 
            if (space == std::string::npos){ 
                end = Date{1,1,1}; 
                break; 
            }
            std::stringstream end_date(line); 
            string inValid_characters{}; 
            if ((end_date >> end.day >> end.month >> end.year) && !(end_date >> inValid_characters) && end.isValidDate()){ 
                break; 
            }
            std::cout << RED << "Invalid date! Try again!" << RESET << "\n";
        }

        if (end.year == 1 || ST.dateToInt(begin) <= ST.dateToInt(end)) break;
        std::cout << RED << "Invalid date range! Try again" << RESET << "\n";
    }
 
    printWalletList(wallet_list);
    std::cout << std::string(width, '-') << '\n';
    std::cout << "Select a wallet (or 0 to cancel): "; 

    while (true) {
        if (!(std::cin >> choice)) {          // gõ chữ -> báo lỗi, không bị hiểu thành 0
            std::cin.clear();
            std::cin.ignore(1000, '\n');
            std::cout << RED << "Invalid input, please retry: " << RESET;
            continue;
        }
        if (choice == 0) {                    // hủy: về menu rồi thoát hàm này
            UI.transactionManagementMenu(type);
            return;
        }
        if (choice > 0 && choice <= (int)wallet_list.size()) break;
        std::cout << RED << "Invalid input, please retry: " << RESET;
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
    std::cout << "Monthly " << transaction_type << " note: "; 
    std::cin.ignore(100, '\n');
    std::getline(std::cin, note);
    if (TM.addMonth_Transaction(begin, end, wallet_id, category_id, amount, note, type)) {
        std::cout << GREEN << "Added monthly " << transaction_type << " successfully!" << RESET << '\n';
    }
    else {
        std::cout << RED << "Failed to add monthly " << transaction_type << ", please try again." << RESET << '\n';
    }
    UI.returnToDashboard();   // đếm ngược 3 2 1
    UI.displayDashBoard();    // mở lại dashboard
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
    std::cout << "Enter monthly " << transaction_type << " index to delete (or 0 to cancel): ";
    while (true) {
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(1000, '\n');
            std::cout << RED << "Invalid index, please retry: " << RESET;
            continue;
        }
        if (choice == 0){
            UI.transactionManagementMenu(type);
            return;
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
    UI.displayDashBoard();   
    return;
}
// Wallet features
void ConsoleUI::newWallet() {
    using namespace std;
    std::string wallet_name{};
    long long balance{};
    cin.ignore(100, '\n');
    while (true) {
        cout << "Enter new wallet name (or 0 to cancel): ";
        getline(cin, wallet_name);
        wallet_name = normalize(wallet_name);
        if (wallet_name == "0") {
            UI.walletManagementMenu();
            return;
        }
        if (wallet_name.empty())
            cout << RED << "Error: wallet name can't be empty! Try again." << RESET << '\n';
        else if (WM.isDuplicateName(wallet_name))
            cout << RED << "Error: this wallet name already exists! Try again." << RESET << '\n';
        else
            break;   // tên hợp lệ thì thoát vòng lặp
    }
    cout << "Enter wallet balance: ";
    while (!(cin >> balance) || balance < 0) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << RED << "Invalid amount, please retry: " << RESET;
    }
    if (WM.addWallet(wallet_name, balance)) cout << GREEN << "Wallet added successfully!" << RESET << '\n';
    else cout << RED << "Error: please try again!" << RESET << '\n';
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
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(1000, '\n');
            std::cout << RED << "Invalid index, please retry: " << RESET;
            continue;
        }
        if (choice == 0){
            UI.walletManagementMenu();
            return;
        }
        // valid input
        if (choice <= wallet_list.size() && choice > 0) {
            string chosenId = wallet_list[choice-1].id;

            // Check attached recurring transactions BEFORE transferring any funds
            TM.cleanRecurring();
            int remain_recurring = 0;
            for (int i = 0; i < TM.RecurringData.size(); ++i) {
                if (TM.RecurringData[i].wallet_id == chosenId) ++remain_recurring;
            }
            bool forceDelete = false;
            if (remain_recurring > 0) {
                string confirmMessage;
                std::cout << "There are " << remain_recurring << " recurring transactions attached to " << wallet_list[choice-1].name
                     << ", do you still want to delete this wallet? (YES/...): ";
                std::cin.ignore(1000, '\n');
                std::getline(std::cin, confirmMessage);
                if (confirmMessage != "YES") {
                    std::cout << RED << "Wallet deletion cancelled!" << RESET << '\n';
                    break;
                }
                forceDelete = true;
            }

            int result = WM.deleteWallet(chosenId, forceDelete);
            if (result == -1) {
                if (wallet_list.size() <= 1) {
                    std::cout << RED << "Cannot transfer funds: no other wallet exists. Wallet deletion cancelled!" << RESET << '\n';
                    break;
                }
                std::cout << "You must transfer all remaining funds to another wallet before deleting " << wallet_list[choice-1].name << ".\n"
                     << "Enter the destination wallet number (or 0 to cancel): ";
                int to{};
                while (true) {
                    // input destination
                    if (!(std::cin >> to)) {
                        std::cin.clear();
                        std::cin.ignore(1000, '\n');
                        std::cout << RED << "Invalid index, please retry (or 0 to cancel): " << RESET;
                        continue;
                    }
                    // cancel
                    if (to == 0) {
                        std::cout << RED << "Wallet deletion cancelled!" << RESET << '\n';
                        UI.returnToDashboard();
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
                            std::cin.ignore();
                            char c;
                            std::cin >> c;
                            std::cin.ignore();
                            return;
                        }
                        // success transfer
                        result = WM.deleteWallet(chosenId, forceDelete);
                        break;
                    }
                    // invalid input
                    else {
                        std::cout << RED << "Invalid index, please retry (or 0 to cancel): " << RESET;
                    }
                }
            }
            // success
            if (result == 0) 
                std::cout << GREEN << "Wallet deleted!" << RESET << '\n';
            // failed
            else 
                std::cout << RED << "Wallet deletion cancelled!" << RESET << '\n';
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
    std::cout << "Enter wallet index to rename (or 0 to cancel): ";
    while (true) {
        if (std::cin >> choice && choice >= 0 && choice <= wallet_list.size()) break;
        std::cin.clear();
        std::cin.ignore(1000, '\n');
        std::cout << RED << "Invalid index, please retry: " << RESET;
    }
    if (choice == 0) {
        UI.walletManagementMenu();
        return;
    }
    std::string new_name;
    std::cin.ignore(100, '\n');
    while (true) {
        std::cout << "Rename " << wallet_list[choice-1].name << " to (or 0 to cancel): ";
        std::getline(std::cin, new_name);
        new_name = normalize(new_name);
        if (new_name == "0") {
            UI.walletManagementMenu();
            return;
        }
        if (new_name.empty())
            std::cout << RED << "Error: wallet name can't be empty! Try again." << RESET << '\n';
        else if (WM.isDuplicateName(new_name))
            std::cout << RED << "Error: this wallet name already exists! Try again." << RESET << '\n';
        else
            break;
    }
    if (WM.renameWallet(wallet_list[choice-1].id, new_name))
        std::cout << GREEN << "Renamed to: " << new_name << RESET << '\n';
    else
        std::cout << RED << "Rename unsuccessfully." << RESET << '\n';
    UI.returnToDashboard();
    return;
}
// Category features
void ConsoleUI::newCategory(int type) {
    std::string category_name{};
    std::string category_type = (type==1) ? "income source" : "expense category";
    std::cin.ignore(100, '\n');
    while (true) {
        std::cout << "Enter new " << category_type << " name (or 0 to cancel): ";
        std::getline(std::cin, category_name);
        category_name = normalize(category_name);
        if (category_name == "0") {
            UI.categoryManagementMenu(type);
            return;
        }
        if (category_name.empty())
            std::cout << RED << "Error: name can't be empty! Try again." << RESET << '\n';
        else if (CM.isDuplicateName(category_name, type))
            std::cout << RED << "Error: this name already exists! Try again." << RESET << '\n';
        else
            break;
    }
    if (CM.addCategory(category_name, type))
        std::cout << GREEN << "Added successfully!" << RESET << '\n';
    else
        std::cout << RED << "Error: please try again!" << RESET << '\n';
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
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(1000, '\n');
            std::cout << RED << "Invalid index, please retry: " << RESET;
            continue;
        }
        if (choice == 0) {
            std::cout << "Cancelled.\n";
            UI.returnToDashboard();
            return;
        }
        // valid input
        if (choice <= category_list.size() && choice > 0) {
            std::string chosenId = category_list[choice-1].id;
            std::string chosenName = category_list[choice-1].name;
            int result = CM.deleteCategory(chosenId, type);
            if (result > 0) {
                std::cerr << "There are " << result << " monthly transactions attached to " << chosenName << ".\n"
                          << "Do you still want to delete this category? (YES/...): ";
                std::string confirmMessage{};
                std::cin.ignore(1000, '\n');
                std::getline(std::cin, confirmMessage);
                if (confirmMessage == "YES") {
                    result = CM.deleteCategory(chosenId, type, true);
                }
                else {
                    std::cout << "Cancelled. Category kept." << '\n';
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
    std::cout << "Enter " << category_type << " index to rename (or 0 to cancel): ";
    while (true) {
        if (std::cin >> choice && choice >= 0 && choice <= category_list.size()) break;
        std::cin.clear();
        std::cin.ignore(1000, '\n');
        std::cout << RED << "Invalid index, please retry: " << RESET;
    }
    if (choice == 0) {
        UI.categoryManagementMenu(type);
        return;
    }
    std::string new_name;
    std::cin.ignore(100, '\n');
    while (true) {
        std::cout << "Enter " << category_list[choice-1].name << " new name (or 0 to cancel): ";
        std::getline(std::cin, new_name);
        new_name = normalize(new_name);
        if (new_name == "0") {
            UI.categoryManagementMenu(type);
            return;
        }
        if (new_name.empty())
            std::cout << RED << "Error: name can't be empty! Try again." << RESET << '\n';
        else if (CM.isDuplicateName(new_name, type))
            std::cout << RED << "Error: this name already exists! Try again." << RESET << '\n';
        else
            break;
    }
    if (CM.renameCategory(category_list[choice-1].id, new_name, type))
        std::cout << GREEN << "Renamed successfully!" << RESET << '\n';
    else
        std::cout << RED << "Rename unsuccessfully." << RESET << '\n';
    UI.returnToDashboard();
    return;
}
// public:
bool ConsoleUI::displayDashBoard() {
    UI.clearScreen();
    std::string title = "DASHBOARD";
    DynamicArray<Wallet> wallet_list;
    int remaining_recurring = TM.check_Recurring();
    WM.getAllWallet(wallet_list);
    DynamicArray<string> choices;
    choices.push_back("Wallet Management");
    choices.push_back("Expense Management");
    choices.push_back("Income Management");
    choices.push_back("Statistics view");
 
    printTitle(title);
    printWalletList(wallet_list);
    if (remaining_recurring > 0) {
        std::cout << RED << BOLD << "You have " << remaining_recurring << " monthly expense unpaid." << RESET << '\n';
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
    DynamicArray<Wallet> wallet_list;
    WM.getAllWallet(wallet_list);

    DynamicArray<string> choices;
    choices.push_back("Add a new " + transaction_type);
    choices.push_back(transaction_type +  " history");
    choices.push_back("Add a new monthly " + transaction_type);
    choices.push_back("Delete a monthly " + transaction_type);
    choices.push_back("Manage " + transaction_type + ((type==1) ? " source" : " category"));
    choices.push_back("Return to dashboard");
    //screen
    printTitle(title);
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
    DynamicArray<Wallet> wallet_list;
    WM.getAllWallet(wallet_list);
    DynamicArray<string> choices;
    choices.push_back("Add a new wallet");
    choices.push_back("Delete a wallet");
    choices.push_back("Rename a wallet");
    choices.push_back("Return to dashboard");
    //screen
    printTitle(title);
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
    DynamicArray<Wallet> wallet_list;
    TM.getAllTransaction(income_list, 1); // type 1: Income
    TM.getAllTransaction(expense_list, 0); // type 0: Expense
    WM.getAllWallet(wallet_list);
    std::string title = "TIME-BASED STATISTICS";
    printTitle(title);
 
    Date startDate, endDate;
 
    while (true) {
        std::cout << "Enter start date (dd mm yyyy): ";
        UI.inputDate(startDate);
        std::cout << "Enter end date (dd mm yyyy): ";
        UI.inputDate(endDate);
        if (ST.dateToInt(startDate) <= ST.dateToInt(endDate)) 
            break;
        else
            std::cout << RED << "Invalid date range! Try again\n" << RESET;
    }

    long long totalIncome = 0;
    long long totalExpense = 0;
 
    // Calculate total income within the selected period
    for (int i = 0; i < wallet_list.size(); i++) {
        ST.calculateTotalTransactionWallet(income_list, wallet_list[i], startDate, endDate, totalIncome);
        ST.calculateTotalTransactionWallet(expense_list, wallet_list[i], startDate, endDate, totalExpense);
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
    std::cin.ignore();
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
        std::cout << RED << "Warning: No wallet available!" << RESET << "\n";
        UI.returnToDashboard();
        return;
    }

    printWalletList(walletList);
    std::cout << std::string(width, '-') << '\n';

    DynamicArray<int> selected;
    int choice{};

    while (true) {
        std::cout << "Select a wallet (0 to finish): ";
        if (!(std::cin >> choice)) {              
            std::cin.clear();
            std::cin.ignore(1000, '\n');
            std::cout << RED << "Invalid input, please retry.\n" << RESET;
            continue;
        }

        if (choice == 0) {
            if (selected.size() == 0) {              // chưa chọn ví nào -> hủy
                UI.statisticsMenu();
                return;
            }
            break;                                   // đã chọn >= 1 ví -> sang nhập ngày
        }

        if (choice < 0 || choice > walletList.size()) {
            std::cout << RED << "Invalid index, please retry.\n" << RESET;
            continue;
        }

        bool duplicated = false;
        for (int i = 0; i < selected.size(); i++) {
            if (selected[i] == choice) { duplicated = true; break; }
        }
        if (duplicated) {
            std::cout << RED << "Wallet already selected, please choose another.\n" << RESET;
            continue;
        }

        selected.push_back(choice);
        std::cout << GREEN << "Added: " << walletList[choice - 1].name << RESET << '\n';
    }

    Date startDate, endDate;

    while (true) {
        std::cout << "Enter start date (dd mm yyyy): ";
        UI.inputDate(startDate);
        std::cout << "Enter end date (dd mm yyyy): ";
        UI.inputDate(endDate);
        if (ST.dateToInt(startDate) <= ST.dateToInt(endDate))
            break;
        else
            std::cout << RED << "Invalid date range! Try again" << RESET << '\n';
    }

    DynamicArray<Transaction> incomeList;
    DynamicArray<Transaction> expenseList;
    TM.getAllTransaction(incomeList, 1);
    TM.getAllTransaction(expenseList, 0);

    const int wNo = 4, wName = 16, wAmt = 14;
    const int widths[] = {wNo, wName, wAmt, wAmt, wAmt};

    std::cout << '\n';
    printBanner("WALLET SUMMARY", width);
    std::cout << "Period: ";
    startDate.displayDate();
    std::cout << " - ";
    endDate.displayDate();
    std::cout << " (VND)\n";

    printSep(widths, 5);
    std::cout << "| " << std::left  << std::setw(wNo)   << "No"
              << " | " << std::setw(wName) << "Wallet"
              << " | " << std::right << std::setw(wAmt) << "Income"
              << " | " << std::setw(wAmt) << "Expense"
              << " | " << std::setw(wAmt) << "Net" << " |\n";
    printSep(widths, 5);

    long long totalIncome = 0;
    long long totalExpense = 0;

    for (int i = 0; i < selected.size(); i++) {
        Wallet& w = walletList[selected[i] - 1];

        long long inc = 0, exp = 0;                       // mỗi ví bắt đầu từ 0
        ST.calculateTotalTransactionWallet(incomeList, w, startDate, endDate, inc);
        ST.calculateTotalTransactionWallet(expenseList, w, startDate, endDate, exp);
        long long net = inc - exp;

        totalIncome += inc;
        totalExpense += exp;

        std::cout << "| " << std::left << std::setw(wNo) << i + 1
                  << " | " << std::left << std::setw(wName) << cut(w.name, wName)
                  << " | " << GREEN << std::right << std::setw(wAmt) << formatMoney(inc) << RESET
                  << " | " << RED   << std::right << std::setw(wAmt) << formatMoney(exp) << RESET
                  << " | " << (net >= 0 ? GREEN : RED)
                  << std::right << std::setw(wAmt) << formatMoney(net) << RESET << " |\n";
    }

    printSep(widths, 5);

    long long netBalance = totalIncome - totalExpense;

    std::cout << "| " << BOLD << std::left << std::setw(wNo + wName + 3) << "TOTAL" << RESET
              << " | " << GREEN << BOLD << std::right << std::setw(wAmt) << formatMoney(totalIncome) << RESET
              << " | " << RED   << BOLD << std::right << std::setw(wAmt) << formatMoney(totalExpense) << RESET
              << " | " << (netBalance >= 0 ? GREEN : RED) << BOLD
              << std::right << std::setw(wAmt) << formatMoney(netBalance) << RESET << " |\n";
    printSep(widths, 5);
    std::cout << std::left;   // trả căn lề về mặc định

    std::cerr << "Press any key to return to dashboard ";
    char c;
    std::cin.ignore();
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

    for (int i=0; i < years.size(); i++) {
        long long yearIncome{}, yearExpense{};
        ST.calculateYearlySummary(years[i], incomeList, expenseList, yearIncome, yearExpense);
        grandIncome += yearIncome;
        grandExpense += yearExpense;
        std::cout << std::left << std::setw(8) << years[i]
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
 
    ST.calculateCategoryAmount(years, transactionList, categoryList, total);
    ST.sortingCategoryList(categoryList);
 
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
 
    std::cout << RED << "Please note that deleted categories are not included in this statistic.\n\n" << RESET;

    std::cerr << "Press any key to return to dashboard ";
    char c;
    std::cin.ignore();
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
 
    ST.calculateCategoryAmount(years, transactionList, categoryList, total);
    ST.sortingCategoryList(categoryList);
 
 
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
    std::cout << RED << "Please note that deleted categories are not included in this statistic.\n\n" << RESET;
 
    std::cerr << "Press any key to return to dashboard ";
    char c;
    std::cin.ignore();
    std::cin >> c;
    std::cin.ignore();
    return;
}