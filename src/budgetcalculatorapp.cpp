#include <iostream>
#include <iomanip>
#include <string>
#include "BudCalc.h"
#include "tax.h"
#include "CUI.h"
using namespace std;



/*void getStateTaxInfo(Tax &taxCalculator) {
    std::string stateAbbreviation;
    std::cout << "Enter your state abbreviation (e.g., CA for California): ";
    std::cin >> stateAbbreviation;
    for (auto &c : stateAbbreviation) {
        c = toupper(c);
    }
    if (stateLookup.contains(stateAbbreviation)){
        State userState = stateLookup.at(stateAbbreviation);
        taxCalculator.setState(userState);
    }
    else {
        std::cout << "Invalid state abbreviation. Please restart the program and enter a valid state." << std::endl;
        exit(1);
    }
}*/

int main() {
    double rate = 0.0, hours = 0.0;
    int one = 0, two = 0, three = 0, choice = 0, shifts = 0, totalWeeks = 0;
    Frequency frequency;
    FilingStatus status;
    CUI cui;
    cout << fixed << setprecision(2);
    cout << "Welcome to the Gross Budget Calculator!" << endl;
    cout << "Let's get started!" << endl;
    while (choice != 7) {
        cui.displayWelcomeMessage();
        cin >> choice;
    switch(choice){
        case 1:
            cui.filingStatus(status);
            break;
        case 2:
            cui.frequency(frequency, totalWeeks);
            break;
        case 3:
            cui.getHours(hours, frequency, rate, totalWeeks);
            break;
        case 4:
            cui.getBudgetingPreferences(one, two, three);
            break;
        case 5: {
            BudgetCalculator budg(rate, hours, one, two, three, frequency, status);
            budg.calculateBudget(frequency, status);
            budg.displayBudget();
            break;
        }
        case 6: {
            Tax taxCalculator;
            taxCalculator.setGrossIncome(rate * hours);
            taxCalculator.calculateTax(frequency, status);
            taxCalculator.calculateNet();
            taxCalculator.displayTaxInfo();
            break;
        }
        case 7:
            cout << "Exiting the Budget Calculator. Goodbye!" << endl;
            exit(0);
        default:
            cout << "Invalid choice. Please select a valid option." << endl;
            break;
            
        }
    }
    /*switch (choice) {
        case 1: {
            cui.getFilingStatus(status);
            cui.getFrequency(frequency, totalWeeks);
            cui.getHours(hours, frequency, rate, totalWeeks);
            cui.getBudgetingPreferences(one, two, three);
            cout << "\nHow many shifts did you work 6+ hours? ";
            cin >> shifts;
            hours -= shifts * .5;
            cout << "\n" << "Before we proceed, let's confirm your inputs: ";
            BudgetCalculator budg(rate, hours, one, two, three, frequency, status);
            Tax taxCalculator;
            taxCalculator.setGrossIncome(rate * hours);
            budg.displayBudgetInfo();
            cout << "Do you want to proceed with these values? (y/n): ";
            char proceed;
            cin >> proceed;
            cout << "\n";
            if (proceed == 'y' || proceed == 'Y') {
                cout << "Calculating your budget...";
                budg.calculateBudget(frequency, status);
                budg.displayBudget();
                cout << "\n" << "Would you like to see your tax information? (y/n): ";
                cin >> proceed;
                cout << "\n";
                if (proceed == 'y' || proceed == 'Y') {
                    taxCalculator.calculateTax(frequency);
                    taxCalculator.calculateNet();
                    taxCalculator.displayTaxInfo();
                }
            }
            else {
                cout << "Would you like to re-enter your values? (y/n): ";
                cin >> proceed;
                cout << "\n";
                if (proceed == 'y' || proceed == 'Y') {
                    main();
                }
                else {
                    cout << "Exiting the Budget Calculator. Goodbye! ";
                    exit(0);
                }
            }
            break;
        }
        case 2: {
            cout << "\n" << "Please enter the amount of money you want to budget: ";
            cin >> rate;
            hours = 1;
            cui.getBudgetingPreferences(one, two, three);
            cout << "\n" << "Before we proceed, let's confirm your inputs: ";
            BudgetCalculator budg1(rate, hours, one, two, three, frequency, status);
            Tax taxCalculator;
            taxCalculator.setGrossIncome(rate * hours);
            budg1.displayCustomInfo();
            cout << "Do you want to proceed with these values? (y/n): ";
            char proceed;
            cin >> proceed;
            cout << "\n";
            if (proceed == 'y' || proceed == 'Y') {
                cout << "Calculating your budget...";
                budg1.calculateCustom();
                budg1.displayCustom();
            }
            else {
                cout << "Would you like to re-enter your values? (y/n): ";
                cin >> proceed;
                cout << "\n";
                if (proceed == 'y' || proceed == 'Y') {
                    main();
                }
                else {
                    cout << "Exiting the Budget Calculator. Goodbye! ";
                    exit(0);
                }
            }
            break;
        }
        case 3: {
            cout << "Exiting the Budget Calculator. Goodbye! ";
            exit(0);
        }
        default: {
            cout << "Invalid choice. Please restart the program and select a valid option." << endl;
            exit(1);
        }
    }*/
    return 0;
};