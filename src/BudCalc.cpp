#pragma once
#include <iostream>
#include "BudCalc.h"
#include "tax.h"
using namespace std;

void BudgetCalculator::displayBudgetInfo() {
    cout << "\nRate: $" << rate << "\n";
    cout << "Hours: " << hours << "\n";
    cout << "Needs: " << one << "%" << "\n";
    cout << "Wants: " << two << "%" << "\n";
    cout << "Savings: " << three << "%" << "\n";
}

void BudgetCalculator::displayCustomInfo() {
    cout << "\nCustom Rate: $" << rate << "\n";
    cout << "Needs: " << one << "%" << "\n";
    cout << "Wants: " << two << "%" << "\n";
    cout << "Savings: " << three << "%" << "\n";
}



void BudgetCalculator::displayBudget() {
    cout << "\nNet Income: $" << taxCalculator.getIncome() << "\n";
    cout << "Needs: " << one << "% or $" << needs << "\n";
    cout << "Wants: " << two << "% or $" << wants << "\n";
    cout << "Savings: " << three << "% or $" << savings << "\n";
}

    void BudgetCalculator::displayCustom(){
        cout << "\nIncome: $" << taxCalculator.getIncome() << "\n";
        cout << "Needs: " << one << "% or $" << needs << "\n";
        cout << "Wants: " << two << "% or $" << wants << "\n";
        cout << "Savings: " << three << "% or $" << savings << "\n";
    }


    void BudgetCalculator::calculateBudget(Frequency frequency, FilingStatus status) {
        taxCalculator.calculateTax(frequency, status);
        taxCalculator.calculateNet();
        needs = (taxCalculator.getIncome() * one) / 100;
        wants = (taxCalculator.getIncome() * two) / 100;
        savings = (taxCalculator.getIncome() * three) / 100;
    }

    void BudgetCalculator::calculateCustom(){
        taxCalculator.setIncome(rate);
        needs = (taxCalculator.getIncome() * one) / 100;
        wants = (taxCalculator.getIncome() * two) / 100;
        savings = (taxCalculator.getIncome() * three) / 100;
    }

    

    

