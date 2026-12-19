# Finance_Manager
A console-based personal finance manager written in C++. Data is stored in binary files.
## Requirements
- OS: Windows (recommended; the code uses `system("cls")`). Linux/macOS also work (uses `clear`).
- Compiler: g++ with C++17 support (MinGW-w64), or MSVC via Visual Studio.
- Build tool: `make` (optional).
## Features
- Wallets: add, rename, delete; initial balance; no duplicate names.
- Categories (income sources / expense categories): add, rename, delete; no duplicate names.
- Add income/expense transactions (an expense larger than the wallet balance is rejected) and view history.
- Monthly recurring transactions: add, delete, reminder for unpaid items.
- Transfer money between wallets.
- Statistics: by wallet, by date range, annual overview, annual income/expense breakdown.
- Persistent storage using binary files (BinaryIO).
## Libraries
Only the C++ standard library is used. No third-party dependency is needed:
`<iostream>`, `<fstream>`, `<string>`, `<sstream>`, `<iomanip>`, `<algorithm>`, `<ctime>`, `<chrono>`, `<thread>`, `<cstdlib>`, `<cassert>`, `<type_traits>`.
The `DynamicArray` container is implemented by our team in `include/utils.h` (no `std::vector`).
## Team and Responsibilities 
| No. | Full Name | Student ID | GitHub Account |
|---|---|---|---|
| 1 | Trần Trà Khôi Nguyên | 26125052 | `Teaz08` |
| 2 | Hoàng Ngọc Thiện | 26125076 | `hoangngocthien291008` |
| 3 | Nguyễn Ngọc Quỳnh Thi | 26125075 | `Teahoccode` |
| 4 | Huỳnh Nghĩa Nhân | 26125024 | `NhanHuynh08` |

| Member | Main tasks |
|---|---|
| Huỳnh Nghĩa Nhân | Dynamic Array, add transaction, get transactions, `BinaryIO`, load/save database, income/expense-based statistics, handling `cin.fail()` in the UI to validate input data types, money formatting (1200 → 1,200) |
| Nguyễn Ngọc Quỳnh Thi | Category (add, delete, rename), statistics menu, the first three statistics, colors and tables in the UI, splitting the statistics layer |
| Hoàng Ngọc Thiện | Wallet (add, delete, rename, get balance), recurring transactions, some `Date` functions, load/save database |
| Trần Trà Khôi Nguyên | Interfaces, architecture, headers, classes, UI (dashboard, add, delete, rename, …), navigation mechanism, splitting the statistics layer |
# Quick Usage
1. Run the program and choose menu options by number.
2. Create wallets and categories before adding transactions.
3. Enter 0 at selection steps to cancel.