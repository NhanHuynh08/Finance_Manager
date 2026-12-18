#include "../include/TransactionManager.h"
#include "../include/WalletManager.h"
// 1:INCOME 0 EXPENSE

void Month_Transaction::saveBinary(ofstream& Out) const { 
    BinaryIO::write(Out, id); 
    BinaryIO::write(Out, begin); 
    BinaryIO::write(Out, end); 
    BinaryIO::write(Out, wallet_id); 
    BinaryIO::write(Out, category_id); 
    BinaryIO::write(Out, amount); 
    BinaryIO::write(Out, note); 
    BinaryIO::write(Out, type); 
    BinaryIO::write(Out, nextday); 
} 

bool Month_Transaction::loadBinary(ifstream& In){ // auto go into Wallet
    return (
        BinaryIO::read(In, id) && 
        BinaryIO::read(In, begin) && 
        BinaryIO::read(In, end) && 
        BinaryIO::read(In, wallet_id) && 
        BinaryIO::read(In, category_id) && 
        BinaryIO::read(In, amount) && 
        BinaryIO::read(In, note) && 
        BinaryIO::read(In, type) && 
        BinaryIO::read(In, nextday)
    ); 
}

bool Month_Transaction::check_recurring(){  
    bool avaiable = Date::compared(nextday, end) < 1;
    if (!avaiable && end.year != 1) return false;  
    Date today = Date::get_current_date(); 
    avaiable = Date::compared(nextday, today) < 1; 
    return avaiable; 
}

void Transaction::saveBinary(ofstream& Out) const { 
    BinaryIO::write(Out, id); 
    BinaryIO::write(Out, wallet_id); 
    BinaryIO::write(Out, category_id); 
    BinaryIO::write(Out, wallet_name);
    BinaryIO::write(Out, category_name);
    BinaryIO::write(Out, amount); 
    BinaryIO::write(Out, date); // will write about save class of Date in utils.h
    BinaryIO::write(Out, note); 
    BinaryIO::write(Out, type); 
} 

bool Transaction::loadBinary(ifstream& In){ // auto go into Wallet
    return (
        BinaryIO::read(In, id) && 
        BinaryIO::read(In, wallet_id) && 
        BinaryIO::read(In, category_id) && 
        BinaryIO::read(In, wallet_name) &&
        BinaryIO::read(In, category_name) &&
        BinaryIO::read(In, amount) && 
        BinaryIO::read(In, date) && 
        BinaryIO::read(In, note) && 
        BinaryIO::read(In, type)
    ); 
}

bool TransactionManager::loadTransactionManager(){  // picking information from data/Wallet.bin 
    // loading with parameter filePath, and DynamicArray<Wallet> WalletData
    ifstream Load(filePath, ios::binary); 
    if (!Load) return false; 
    return (
        BinaryIO::read(Load, recurringCount) &&
        BinaryIO::read(Load, inCount) &&
        BinaryIO::read(Load, exCount) &&
        BinaryIO::read(Load, TransactionData) && 
        BinaryIO::read(Load, RecurringData)
    ); 
}

bool TransactionManager::saveTransactionManager(){ // saving information to data/Wallet.bon (we will truncate <overwrite>)
    // saving with parameter filePath, and DynamicArray<Wallet> WalletData
    ofstream Save(filePath, ios::binary); 
    if (!Save) return false; 
    BinaryIO::write(Save, recurringCount); 
    BinaryIO::write(Save, inCount);
    BinaryIO::write(Save, exCount);
    BinaryIO::write(Save, TransactionData); 
    BinaryIO::write(Save, RecurringData); 
    return true;
}

TransactionManager::TransactionManager() { // load data to WalletManager each call (run app)
    loadTransactionManager(); 
}

void TransactionManager::cleanRecurring(){
    bool remove = false; 
    for (int i = 0; i < RecurringData.size(); ++i){ 
        if (
            CM.findIndex(RecurringData[i].category_id, RecurringData[i].type) == -1 || 
            WM.getBalance(RecurringData[i].wallet_id) == -1 || 
            (RecurringData[i].end.year != 1 && Date::compared(RecurringData[i].nextday, RecurringData[i].end) == 1)
        ){ 
            RecurringData.removeAt(i); 
            --i; // remove so size - 1 therefore we need to --i for when ++i go to need elements
            remove = true; 
        }
    }
    if (remove) saveTransactionManager(); 
}

int TransactionManager::check_Recurring(){ 
    cleanRecurring(); // đã lỡ xóa đi cái loại category_id hoặc wallet_id trước đó 
    // check whether it could add or not 
    for (int i = 0; i < RecurringData.size(); ++i){ 
        Month_Transaction& month_transaction = RecurringData[i]; 
        if (month_transaction.type == 0) continue;
        while (month_transaction.check_recurring()){ 
            // có thể false bằng nhiêu cách, thiếu tiền trong các giao dịch expense trước income 
            if (addTransaction(
                month_transaction.wallet_id, month_transaction.category_id, month_transaction.amount, 
                month_transaction.nextday, month_transaction.note, month_transaction.type
            )) month_transaction.nextday.One_more_month(month_transaction.begin.day); 
            else break; 
        }
    }
    for (int i = 0; i < RecurringData.size(); ++i){  
        Month_Transaction& month_transaction = RecurringData[i]; 
        if (month_transaction.type == 1) continue; 
        while (month_transaction.check_recurring()){ 
            // có thể false bằng nhiêu cách, thiếu tiền trong các giao dịch expense trước income 
            if (addTransaction(
                month_transaction.wallet_id, month_transaction.category_id, month_transaction.amount, 
                month_transaction.nextday, month_transaction.note, month_transaction.type
            )) month_transaction.nextday.One_more_month(month_transaction.begin.day); 
            else break; 
        }
    }
    int res{0}; 
    for (int i = 0; i < RecurringData.size(); ++i){ 
        Month_Transaction& month_transaction = RecurringData[i];
        if (month_transaction.type == 0 && month_transaction.check_recurring()){ 
            res++;
        }
    }
    cleanRecurring(); 
    saveTransactionManager(); 
    return res; 
}

TransactionManager::~TransactionManager(){  
    saveTransactionManager(); 
}

bool TransactionManager::transferBalance(const string& from_id, const string& to_id, const Date& date){
    long long balance = WM.getBalance(from_id);
    // Validation
    if (from_id == to_id) return false; // identical
    if (balance == -1) return false; // wallet not exist
    if (balance == 0) return false; // no money

    // Define transactions elements
    std::string name1 = WM.getNameByID(from_id), name2 = WM.getNameByID(to_id);
    if (name1.empty()) return false; // wallet not exist
    if (name2.empty()) return false; // wallet not exist
    std::string categoryId = "INTERNAL_TRANSFER";
    std::string note = "Transfer from " + name1 + " to " + name2;

    // Create transactions
    addTransaction(from_id, categoryId, balance, date, note, 0); // expense for from_id
    addTransaction(to_id, categoryId, balance, date, note, 1); // income for to_id

    saveTransactionManager();
    return true;
}

bool TransactionManager::addTransaction(const string& wallet_id, const string& category_id, const long long& amount,
                                        const Date& date, const string& note, const int type) {
    long long lastBalanceW=WM.getBalance(wallet_id);
    long long lastBalanceC=CM.getCategoryBalance(category_id,type);
    // Validation
    if (amount <= 0) return false;
    if (lastBalanceW == -1) return false; 
    if (category_id != "INTERNAL_TRANSFER" && CM.findIndex(category_id, type) == -1) return false; // exceptional bank transfer code
    if (type == 0 && lastBalanceW - amount < 0) return false;

    Transaction ts;
    ts.wallet_id=wallet_id;
    ts.category_id=category_id;
    ts.amount=amount;
    ts.date=date;
    ts.note=note;
    ts.type=type;
    long long totalW = (type==1) ? lastBalanceW+amount:lastBalanceW-amount;
    long long totalC = lastBalanceC+amount;
    bool success = WM.updateBalance(wallet_id,totalW);
    if (category_id != "INTERNAL_TRANSFER")
        success &= CM.updateCategory(category_id,totalC,type);
    if (!success) {
        WM.updateBalance(wallet_id,lastBalanceW);
        CM.updateCategory(category_id,lastBalanceC,type);
        return false;
    }
    if(type==1) {
        ts.id="IN" + to_string(inCount);
        inCount++;
    }
    else {
        ts.id="EX" + to_string(exCount);
        exCount++;
    }
    ts.wallet_name = WM.getNameByID(wallet_id); 
    ts.category_name = CM.getNamebyID(category_id, type); 
    TransactionData.push_back(ts);
    saveTransactionManager();
    return true;
} 

// Type : 1:INCOME 0:EXPENSE     
bool TransactionManager::getAllTransaction(DynamicArray<Transaction>& Transactions, int type){
    Transactions.clear();
    for (int i = 0; i < TransactionData.size(); ++i){
        if(TransactionData[i].type == type && TransactionData[i].category_id != "INTERNAL_TRANSFER"){
            Transactions.push_back(TransactionData[i]);
        }
    }
    return true;
}

bool TransactionManager::addMonth_Transaction(const Date& begin, const Date& end, const string& wallet_id, const string& category_id, const long long& amount, const string& note, const int& type){
    if (
        amount <= 0 || 
        (type != 0 && type != 1) || 
        !begin.isValidDate() || 
        (end.year != 1 && (!end.isValidDate() || Date::compared(begin,end) > 0)) ||  
        WM.getBalance(wallet_id) == -1 || 
        CM.findIndex(category_id, type) == -1
    ) return false; 
    Month_Transaction new_recurrent; 
    // return false will need to discuss 
    string num_id = to_string(recurringCount++); 
    while (num_id.length() < 3) num_id = '0' + num_id; 
    new_recurrent.id = "REC" + num_id; 
    new_recurrent.begin = begin; 
    new_recurrent.end = end;
    new_recurrent.wallet_id = wallet_id; 
    new_recurrent.category_id = category_id; 
    new_recurrent.amount = amount; 
    new_recurrent.note = note; 
    new_recurrent.type = type; 
    new_recurrent.nextday = begin; 
    RecurringData.push_back(new_recurrent); 
    check_Recurring();
    saveTransactionManager(); 
    return true; 
}

bool TransactionManager::deleteMonth_Transaction(const string& id){
    for (int i = 0; i < RecurringData.size(); ++i){ 
        if (RecurringData[i].id == id){ 
            RecurringData.removeAt(i); 
            saveTransactionManager(); 
            return true; 
        }
    }
    return false; 
}

bool TransactionManager::getAllRecurringTransaction(DynamicArray<Month_Transaction>& recurring_transactions, int type){ 
    recurring_transactions.clear(); 
    cleanRecurring(); 
    for (int i = 0; i < RecurringData.size(); ++i){ 
        if (RecurringData[i].type == type)
            recurring_transactions.push_back(RecurringData[i]); 
    }
    return true; 
}