#pragma once
#include <iostream>
#include "tax.h"

class CUI {
    public:
        void displayWelcomeMessage();
        void getBudgetingPreferences(int &one, int &two, int &three);
        void getHours(double &hours, Frequency &frequency, double &rate, int& totalWeeks);
        void filingStatus(FilingStatus &status);
        void frequency(Frequency &frequency, int& totalWeeks);
};