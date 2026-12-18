#include "../include/Statistics.h"
#include "../include/utils.h"
#include "../include/ConsoleUI.h"
#include <iomanip>
#include <cstdlib>
#include <thread>
#include <chrono>

int Statistics::dateToInt(const Date &d)
{
    return d.year * 10000 + d.month * 100 + d.day;
};

bool Statistics::inputValidateDate(Date &startDate, Date& endDate)
{
    while (true)
    {
        std::cout << "Enter start date (dd mm yyyy): ";
        std::cin >> startDate.day >> startDate.month >> startDate.year;
        if (endDate.isValidDate())
        {
            break;
        }
        else
        {
            std::cout << "Invalid date! Try again!\n";
        }
    }

    while (true)
    {
        std::cout << "Enter end date (dd mm yyyy): ";
        std::cin >> endDate.day >> endDate.month >> endDate.year;
        if (endDate.isValidDate())
        {
            break;
        }
        else
        {
            std::cout << "Invalid date! Try again!\n";
        }
    }

    if (dateToInt(startDate) <= dateToInt(endDate))
        return true;

    return false;
}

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

void Statistics::printYearlySummary(DynamicArray<int> &years, DynamicArray<Transaction> &incomeList, DynamicArray<Transaction> &expenseList, long long &grandIncome, long long &grandExpense)
{
    for (int i = 0; i < years.size(); i++)
    {
        long long yearIncome = 0;
        long long yearExpense = 0;

        for (int k = 0; k < incomeList.size(); k++)
        {
            if (incomeList[k].date.year == years[i])
            {
                yearIncome += incomeList[k].amount;
            }
        }
        for (int k = 0; k < expenseList.size(); k++)
        {
            if (expenseList[k].date.year == years[i])
            {
                yearExpense += expenseList[k].amount;
            }
        }

        grandIncome += yearIncome;
        grandExpense += yearExpense;

        std::cout << std::left << std::setw(8) << years[i]
                  << std::right << std::setw(18) << UI.formatMoney(yearIncome)
                  << std::setw(18) << UI.formatMoney(yearExpense)
                  << std::setw(20) << UI.formatMoney(yearIncome - yearExpense) << '\n';
    }
    return;
}

void Statistics::calculateCategoryAmount(DynamicArray<int> &years, DynamicArray<Transaction> &transactionList, DynamicArray<Category> &categoryList, long long &total)
{
    for (int i = 0; i < transactionList.size(); i++)
    {
        bool selected = false;
        for (int j = 0; j < years.size(); j++)
        {
            if (transactionList[i].date.year == years[j])
                selected = true;
        }
        if (!selected)
            continue;

        total += transactionList[i].amount;
        for (int j = 0; j < categoryList.size(); j++)
        {
            if (categoryList[j].id == transactionList[i].category_id)
            {
                categoryList[j].amount += transactionList[i].amount;
            }
        }
    }
    return;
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