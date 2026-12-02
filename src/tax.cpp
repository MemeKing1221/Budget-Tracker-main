#pragma once
#include <iostream>
#include <algorithm>
#include "../include/tax.h"
using namespace std;

void Tax::displayTaxInfo() {
    cout << "\nGross Income: $" << grossIncome << "\n";
    cout << "Annual Income subject to federal tax: $" << fedTaxableIncome << "\n";
    cout << "Federal Tax Rate: " << FedTax * 100 << "%" << "\n";
    cout << "Federal Tax Amount: $" << fedTaxAmount << "\n";
    cout << "Social Security Tax Rate: " << SSTax * 100 << "%" << "\n";
    cout << "Social Security Tax Amount: $" << ssTaxAmount << "\n";
    cout << "Medicare Tax Rate: " << MedTax * 100 << "%" << "\n";
    cout << "Medicare Tax Amount: $" << medTaxAmount << "\n";
}

/*void Tax::calculateTax() {
    ssTaxAmount = grossIncome * SSTax;
    medTaxAmount = grossIncome * MedTax;
    double annualSDIncome = annualGrossIncome - 14600.0;
    if (annualSDIncome < 0) {
        annualSDIncome = 0;
    }
    double annualFedTax = 0.0;
    for (int i = 0; i < 7; i++) {
        if (annualSDIncome < taxableIncome[i]) {
            break;
        }
        double chunkStart = taxableIncome[i];
        double chunkEnd;
        if (i < 6 && annualSDIncome > taxableIncome[i + 1]) {
            chunkEnd = taxableIncome[i + 1];
        }
        else {
            chunkEnd = annualSDIncome;
        }
        double chunkIncome = chunkEnd - chunkStart;
        annualFedTax += chunkIncome * taxRates[i];
    }
    fedTaxAmount = annualFedTax / 26;
    double totalTax = ssTaxAmount + medTaxAmount + fedTaxAmount;
    tax = 1 - (totalTax / grossIncome);
}*/
    
void Tax::calculateTax(Frequency frequency, FilingStatus status) {
    // Determine the pay periods per year based on the frequency
    int periodsPerYear = static_cast<int>(frequency);
    switch (frequency) {
        case Frequency::Weekly:
            periodsPerYear = 52; // Weekly
            break;
        case Frequency::BiWeekly:
            periodsPerYear = 26; // Bi-weekly
            break;
        case Frequency::Monthly:
            periodsPerYear = 12; // Monthly
            break;
        default:
            cout << "Invalid frequency. Please enter 52 for weekly, 26 for bi-weekly, or 12 for monthly." << endl;
            return;
    }

    const TaxSchedule& schedule = taxSchedules[static_cast<int>(status) - 1];

    // Calculate payroll taxes for this pay period
    ssTaxAmount = grossIncome * SSTax;
    medTaxAmount = grossIncome * MedTax;

    // Calculate annual gross income and apply standard deduction
    annualGrossIncome = grossIncome * periodsPerYear;
    double annualSDIncome = max(0.0, annualGrossIncome - schedule.standardDeduction);
    fedTaxableIncome = annualSDIncome;

    if (annualSDIncome < 0) {
        annualSDIncome = 0;
    }

    double annualFedTax = 0.0;

    // Iterate through each tax bracket
    for (int i = 0; i < 7; i++) {

        // Determine the upper limit of this bracket
        double bracketUpperLimit = schedule.brackets[i].upperLimit;
        double taxableAmount = std::min(annualSDIncome, bracketUpperLimit) - schedule.brackets[i].lowerLimit;

        if (taxableAmount > 0) {
            annualFedTax += taxableAmount * schedule.brackets[i].rate;
        }
    }

    fedTaxAmount = annualFedTax / periodsPerYear;
    double totalTax = ssTaxAmount + medTaxAmount + fedTaxAmount;
    tax = (grossIncome > 0) ? 1.0 - (totalTax / grossIncome) : 0.0;

}


void Tax::calculateNet(){
        income = grossIncome - (ssTaxAmount + medTaxAmount + fedTaxAmount);
    }

double Tax::getIncome() {
        return income;
    }

double Tax::getGrossIncome() {
        return grossIncome;
    }

void Tax::setIncome(double income) {
        this->income = income;
    }

void Tax::setGrossIncome(double grossIncome) {
        this->grossIncome = grossIncome;
}

void Tax::setState(State state) {
        this->state = state;
}
