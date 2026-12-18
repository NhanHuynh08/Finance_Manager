// Nguyen Ngoc Quynh Thi
#pragma once
#include "utils.h"
#include "TransactionManager.h"
#include <string>

class Statistics {
public:

    int dateToInt(const Date& d);

    bool inputValidateDate(Date &start, Date &end);

    void calculateTotalTransactionWallet(DynamicArray<Transaction> & List, Wallet &selectedWallet, Date start_Date, Date end_Date, long long &total);

    void calculateTotalTransaction(DynamicArray<Transaction> &List, Date startDate, Date endDate, long long &total);

    void printYearlySummary(DynamicArray<int>& years, DynamicArray<Transaction>& incomeList, DynamicArray<Transaction>& expenseList, long long& grandIncome, long long& grandExpense);

    void calculateCategoryAmount(DynamicArray<int>& years, DynamicArray<Transaction>& transactionList,  DynamicArray<Category> &categoryList, long long &total);

    void sortingCategoryList(DynamicArray<Category> &categoryList);


};

inline Statistics ST;

