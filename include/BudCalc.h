#pragma once
#include "tax.h"

class BudgetCalculator {
    public:
        Tax taxCalculator;
        double rate;
        double hours;
        int one;
        int two;
        int three;
        Frequency frequency;
        FilingStatus status;
        double needs;
        double wants;
        double savings;
        BudgetCalculator(double rate, double hours, int one, int two, int three, Frequency frequency, FilingStatus status) {
        this->rate = rate;
        this->hours = hours;
        this->one = one;
        this->two = two;
        this->three = three;
        this->frequency = frequency;
        this->status = status;
        taxCalculator.setGrossIncome(rate * hours);
        }
        void displayBudgetInfo();
        void displayCustomInfo();
        void displayBudget();
        void displayCustom();
        void calculateBudget(Frequency frequency, FilingStatus status);
        void calculateCustom();
        void calculateNet();



};
