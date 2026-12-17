#include "../include/ConsoleUI.h"
#include <iostream>
using namespace std;
int main() {
    TM.check_Recurring(); 
    while (true) {
        if (!UI.displayDashBoard()) {
            break;
        }
    }
    return 0;
}