//Huynh Nghia Nhan
#pragma once
#include "CategoryManager.h"
#include "utils.h"
#include <string>
#include "WalletManager.h"
//type 0: expense
//type 1: income

class Month_Transaction{
public: // should be public for simplify 
    string id; 
    Date begin;
    Date end;   // if end.year == 1 --> infinity
    string wallet_id; 
    string category_id; 
    double amount;  
    string note; 
    int type; 

    Date nextday; // the day it will be next for month_transaction

    void saveBinary(ofstream& Out) const; 
    bool loadBinary(ifstream& In); 
    bool check_recurring(); 
};

class Transaction {
public:
    string id;
    string wallet_id;
    string category_id;
    double amount;
    Date date;
    string note;
    int type;
    void saveBinary(ofstream& Out) const ; 
    bool loadBinary(ifstream& In); 
};
class TransactionManager {
private:
    int recurringCount = 1; 
    string filePath = "data/Transaction.bin";
    int inCount = 1;
    int exCount = 1;
    bool accessDate();
    bool saveDate();
    DynamicArray<Transaction> TransactionData; // history of transactions 
    DynamicArray<Month_Transaction> RecurringData; // reminder note for monthly basis transaction
    // save or load TransactionDate and then RecurringData
    //bool accessData();
    bool loadTransactionManager(); 
    bool saveTransactionManager(); 
    void cleanRecurring(); 
public:
    TransactionManager(); 
    // Add a new transaction (update wallet, write log of transaction)
    ~TransactionManager(); 
    // check whether it could add or not (after loading all dynamic array and before UI.display)
    void check_Recurring(); 
    
    bool addTransaction(const string& wallet_id, const string& category_id, const double& amount, const Date& date, const string& note, const int type);

    // Query all transactions (store results in variable transactions)
    bool getAllTransaction(DynamicArray<Transaction>& transactions, const int type);

    //Recurring transactions

    bool addMonth_Transaction(const Date& begin, const Date& end, const string& wallet_id, const string& category_id, const double& amount, const string& note, const int& type); 
    
    // delete 
    bool deleteMonth_Transaction(const string& id); 

    // query all recurring transactions 
    bool getAllRecurringTransaction(DynamicArray<Month_Transaction>& recurring_transactions); 
};
inline TransactionManager TM;