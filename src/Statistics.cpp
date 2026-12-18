#include "../include/Statistics.h"
#include "../include/utils.h"
#include <iomanip>
#include <cstdlib>
#include <thread>
#include <chrono>

int Statistics::dateToInt(const Date &d)
{
    return d.year * 10000 + d.month * 100 + d.day;
};

void Statistics::calculateTotalTransactionWallet(DynamicArray<Transaction> &List, Wallet &selectedWallet, Date start_Date, Date end_Date, long long &total)
{
    int start = dateToInt(start_Date);
    int end = dateToInt(end_Date);

    for (int i = 0; i < List.size(); i++)
    {
        Transaction &ts = List[i];
        int transactionDate = dateToInt(ts.date);
        if (ts.wallet_id == selectedWallet.id &&
            transactionDate >= start &&
            transactionDate <= end)
        {
            total += ts.amount;
        }
    }
    return;
}

void Statistics::calculateTotalTransaction(DynamicArray<Transaction> &List, Date startDate, Date endDate, long long &total){
    int start = dateToInt(startDate);
    int end = dateToInt(endDate);
    for (int i = 0; i < List.size(); i++) {
        int transactionDate = dateToInt(List[i].date);
        if (transactionDate >= start && transactionDate <= end) {
            total += List[i].amount;
        }
    }
    return;
}

void Statistics::calculateYearlySummary(int year, const DynamicArray<Transaction> &incomeList, const DynamicArray<Transaction> &expenseList, long long &yearIncome, long long &yearExpense) {
    yearIncome = 0;
    yearExpense = 0;

    for (int k = 0; k < incomeList.size(); k++) {
        if (incomeList[k].date.year == year) {
            yearIncome += incomeList[k].amount;
        }
    }
    for (int k = 0; k < expenseList.size(); k++) {
        if (expenseList[k].date.year == year) {
            yearExpense += expenseList[k].amount;
        }
    }
    return;
}

void Statistics::calculateCategoryAmount(DynamicArray<int> &years, DynamicArray<Transaction> &transactionList, DynamicArray<Category> &categoryList, long long &total)
{
    total = 0;
    for (int c = 0; c < categoryList.size(); c++)
    {
        categoryList[c].amount = 0;
    }

    for (int t = 0; t < transactionList.size(); t++)
    {
        Transaction &ts = transactionList[t];

        bool inSelectedYear = false;
        for (int y = 0; y < years.size(); y++)
        {
            if (ts.date.year == years[y])
            {
                inSelectedYear = true;
                break;
            }
        }
        if (!inSelectedYear)
            continue;

        for (int c = 0; c < categoryList.size(); c++)
        {
            if (categoryList[c].id == ts.category_id)
            {
                categoryList[c].amount += ts.amount;
                total += ts.amount;
                break;
            }
        }
    }
}
void Statistics::sortingCategoryList(DynamicArray<Category> &categoryList)
{
    for (int i = 0; i < categoryList.size() - 1; i++)
    {
        for (int j = 0; j < categoryList.size() - 1 - i; j++)
        {
            if (categoryList[j].amount < categoryList[j + 1].amount)
            {
                Category temp = categoryList[j];
                categoryList[j] = categoryList[j + 1];
                categoryList[j + 1] = temp;
            }
        }
    }
}