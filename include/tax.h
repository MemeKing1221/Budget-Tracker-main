#pragma once
#include <array>
#include <limits>
#include <vector>
#include <string>
#include <unordered_map>

enum class Frequency {
    Weekly = 52,
    BiWeekly = 26,
    Monthly = 12
};

enum class FilingStatus {
    Single = 1,
    MarriedFilingJointly = 2,
    MarriedFilingSeparately = 3,
    HeadOfHousehold = 4
};

struct TaxBracket {
    double lowerLimit;
    double upperLimit;
    double rate;
};

struct TaxSchedule {
    std::array<TaxBracket, 7> brackets;
    double standardDeduction;
};

enum class State {
    AL, AK, AZ, AR, CA, CO, CT, DE, FL, GA,
    HI, ID, IL, IN, IA, KS, KY, LA, ME, MD,
    MA, MI, MN, MS, MO, MT, NE, NV, NH, NJ,
    NM, NY, NC, ND, OH, OK, OR, PA, RI, SC,
    SD, TN, TX, UT, VT, VA, WA, WV, WI, WY
};

struct StateTaxSchedule {
    double standardDeduction;
    std::vector<TaxBracket> brackets;
};


class Tax {
    private:
    static constexpr double INF = std::numeric_limits<double>::infinity();

    /*static const std::unordered_map<std::string, State> stateLookup = {
        {"AL", State::AL}, {"AK", State::AK}, {"AZ", State::AZ}, {"AR", State::AR}, {"CA", State::CA},
        {"CO", State::CO}, {"CT", State::CT}, {"DE", State::DE}, {"FL", State::FL}, {"GA", State::GA},
        {"HI", State::HI}, {"ID", State::ID}, {"IL", State::IL}, {"IN", State::IN}, {"IA", State::IA},
        {"KS", State::KS}, {"KY", State::KY}, {"LA", State::LA}, {"ME", State::ME}, {"MD", State::MD},
        {"MA", State::MA}, {"MI", State::MI}, {"MN", State::MN}, {"MS", State::MS}, {"MO", State::MO},
        {"MT", State::MT}, {"NE", State::NE}, {"NV", State::NV}, {"NH", State::NH}, {"NJ", State::NJ},
        {"NM", State::NM}, {"NY", State::NY}, {"NC", State::NC}, {"ND", State::ND}, {"OH", State::OH},
        {"OK", State::OK}, {"OR", State::OR}, {"PA", State::PA}, {"RI", State::RI}, {"SC", State::SC},
        {"SD", State::SD}, {"TN", State::TN}, {"TX", State::TX}, {"UT", State::UT}, {"VT", State::VT},
        {"VA", State::VA}, {"WA", State::WA}, {"WV", State::WV}, {"WI", State::WI}, {"WY", State::WY}
    };*/

    static constexpr std::array<TaxSchedule, 4> taxSchedules = {{
    // 0: Single
    { {{
        { 0.0,      12400.0,  0.10 },
        { 12400.0,  50400.0,  0.12 },
        { 50400.0,  105700.0, 0.22 },
        { 105700.0, 201775.0, 0.24 },
        { 201775.0, 256225.0, 0.32 },
        { 256225.0, 640600.0, 0.35 },
        { 640600.0, INF,      0.37 }
    }}, 16100.0 },

    // 1: Married Filing Jointly
    { {{
        { 0.0,      24800.0,  0.10 },
        { 24800.0,  100800.0, 0.12 },
        { 100800.0, 211400.0, 0.22 },
        { 211400.0, 403550.0, 0.24 },
        { 403550.0, 512450.0, 0.32 },
        { 512450.0, 768700.0, 0.35 },
        { 768700.0, INF,      0.37 }
    }}, 32200.0 },

    // 2: Married Filing Separately
    { {{
        { 0.0,      12400.0,  0.10 },
        { 12400.0,  50400.0,  0.12 },
        { 50400.0,  105700.0, 0.22 },
        { 105700.0, 201775.0, 0.24 },
        { 201775.0, 256225.0, 0.32 },
        { 256225.0, 384350.0, 0.35 },
        { 384350.0, INF,      0.37 }
    }}, 16100.0 },

    // 3: Head of Household
    { {{
        { 0.0,      17700.0,  0.10 },
        { 17700.0,  67450.0,  0.12 },
        { 67450.0,  105700.0, 0.22 },
        { 105700.0, 201750.0, 0.24 },
        { 201750.0, 256200.0, 0.32 },
        { 256200.0, 640600.0, 0.35 },
        { 640600.0, INF,      0.37 }
    }}, 24150.0 }
}};
    public:
        Frequency frequency;
        State state;
        FilingStatus status;
        int standardDeduction = 16100;
        double income;
        double grossIncome;
        double annualGrossIncome;
        double fedTaxAmount;
        double fedTaxableIncome = 0;
        double ssTaxAmount;
        double medTaxAmount;
        float FedTax = .10;
        float SSTax = .062;
        float MedTax = .0145;
        float effectiveTaxRate = 0;
        float tax = 1 - (FedTax + SSTax + MedTax);
        float taxableIncome[7] = {0, 12401, 50401, 105701, 201776, 256226, 640601};
        float taxRates[7] = {0.10, 0.12, 0.22, 0.24, 0.32, 0.35, 0.37};
        void displayTaxInfo();
        void calculateTax(Frequency frequency, FilingStatus status = FilingStatus::Single);
        void calculateFedTax(double grossIncome);
        void calculateNet();
        double getIncome();
        double getGrossIncome();
        void setIncome(double income);
        void setGrossIncome(double grossIncome);
        void setState(State state);
};