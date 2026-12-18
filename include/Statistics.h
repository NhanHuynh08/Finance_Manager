// Nguyen Ngoc Quynh Thi
#pragma once
#include "utils.h"
#include "TransactionManager.h"
#include <string>

class Statistics {
public:

    int dateToInt(const Date& d);

    void calculateTotalTransactionWallet(DynamicArray<Transaction> & List, Wallet &selectedWallet, Date start_Date, Date end_Date, long long &total);

    void calculateTotalTransaction(DynamicArray<Transaction> &List, Date startDate, Date endDate, long long &total);

    void calculateYearlySummary(int year, const DynamicArray<Transaction>& incomeList, const DynamicArray<Transaction>& expenseList, long long& yearIncome, long long& yearExpense);

    void calculateCategoryAmount(DynamicArray<int>& years, DynamicArray<Transaction>& transactionList,  DynamicArray<Category> &categoryList, long long &total);

    void sortingCategoryList(DynamicArray<Category> &categoryList);


};

inline Statistics ST;

