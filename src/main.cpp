#include "../include/ConsoleUI.h"
#include <iostream>
using namespace std;
int main() {
    TM.check_Recurring(); 
    UI.displayDashBoard();
    std::cout << "Program exited successfully, have a nice day!" << '\n';
    return 0;
}