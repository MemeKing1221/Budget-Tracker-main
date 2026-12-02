#include <CUI.h>
using namespace std;

void CUI::displayWelcomeMessage() {
    cout << "\nPlease choose an option: \n";
    cout << "\n" << "1. Enter Filing Status" << "\n";
    cout << "\n" << "2. Enter Frequency of Pay" << "\n";
    cout << "\n" << "3. Enter Hours Worked" << "\n";
    cout << "\n" << "4. Enter Budgeting Preferences" << "\n";
    cout << "\n" << "5. Calculate Budget" << "\n";
    cout << "\n" << "6. View Tax Information" << "\n";
    cout << "\n" << "7. Exit the program." << "\n" << "\n";
}

void CUI::getBudgetingPreferences(int &one, int &two, int &three) {
    cout << "\nPlease select an option: \n";
    cout << "\n" << "1. Use the 50/30/20 rule for budgeting ";
    cout << "\n" << "2. Try an aggressive needs-based budgeting approach (e.g., 70/20/10) ";
    cout << "\n" << "3. Try an aggressive savings-based budgeting approach (e.g., 40/10/50) ";
    cout << "\n" << "4. Enter custom percentages " << "\n" << "\n";
    int choice;
    cin >> choice;
    switch (choice){
        case 1:
            one = 50;
            two = 30;
            three = 20;
            break;
        case 2:
            one = 70;
            two = 20;
            three = 10;
            break;
        case 3:
            one = 40;
            two = 10;
            three = 50;
            break;
        case 4:
            cout << "\n" << "Please enter the percentage of your income allocated to needs (e.g., rent, groceries): ";
            cin >> one;
            cout << "\n" << "Please enter the percentage of your income allocated to wants (e.g., entertainment, dining out): ";
            cin >> two;
            cout << "\n" << "Please enter the percentage of your income allocated to savings: ";
            cin >> three;
            while (one + two + three != 100) {
                cout << "\n" << "The total percentage must equal 100%. Please re-enter your percentages." << "\n";
                cout << "\n" << "Please enter the percentage of your income allocated to needs (e.g., rent, groceries): ";
                cin >> one;
                cout << "\n" << "Please enter the percentage of your income allocated to wants (e.g., entertainment, dining out): ";
                cin >> two;
                cout << "\n" << "Please enter the percentage of your income allocated to savings: ";
                cin >> three;
             }
            break;
        default:
            cout << "Invalid choice. Please restart the program and select a valid option." << endl;
            exit(1);  
    }
}

void CUI::filingStatus(FilingStatus &status) {
    cout << "\nPlease select your filing status: Single, Married Filing Jointly, Married Filing Separately, Head of Household (1-4): ";
    int choice;
    cin >> choice;
    switch (choice){
        case 1:
            status = FilingStatus::Single;
            break;
        case 2:
            status = FilingStatus::MarriedFilingJointly;
            break;
        case 3:
            status = FilingStatus::MarriedFilingSeparately;
            break;
        case 4:
            status = FilingStatus::HeadOfHousehold;
            break;
        default:
            cout << "Invalid choice. Defaulting to Single." << endl << endl;
            status = FilingStatus::Single;
            exit(1);  
    }
}

void CUI::frequency(Frequency &frequency, int& totalWeeks) {
    cout << "\nAre you calculating for weekly, bi-weekly, or monthly? (Enter 1 for weekly, 2 for bi-weekly, 3 for monthly): ";
    int freqChoice;
    cin >> freqChoice;
    switch (freqChoice) {
        case 1:
            frequency = Frequency::Weekly;
            totalWeeks = 1;
            break;
        case 2:
            frequency = Frequency::BiWeekly;
            totalWeeks = 2;
            break;
        case 3:
            frequency = Frequency::Monthly;
            totalWeeks = 4;
            break;
        default:
            cout << "Invalid choice. Defaulting to Weekly." << endl;
            frequency = Frequency::Weekly;
            break;
    }

}

void CUI::getHours(double &hours, Frequency &frequency, double &rate, int& totalWeeks) {
    hours = 0.0;
    cout << "\n" << "Please enter your hourly rate: ";
    cin >> rate; 
    cout << "Are your hours worked per week consistent? (y/n): ";
    char consistent;
    cin >> consistent;
    if (consistent == 'n' || consistent == 'N') {
        double weeklyHours;
        for (int i = 1; i <= totalWeeks; i++) {
            cout << "Enter hours worked for week " << i << ": ";
            cin >> weeklyHours;
            hours += weeklyHours;
        }
    }
    else if (consistent == 'y' || consistent == 'Y') {
        cout << "Please enter your hours worked per week: ";
        cin >> hours;
        hours *= totalWeeks; // Total hours for the period 
    }
    else {
        cout << "Invalid input. Please restart the program and select a valid option." << endl;
        return;
    }

    
    cout << "Is " << hours << " hours for the selected period correct? (y/n): " << endl;
    char confirm;
    cin >> confirm;
    if (confirm == 'n' || confirm == 'N') {
        cout << "Please enter the correct hours." << endl;
        cin >> hours;
    }
}