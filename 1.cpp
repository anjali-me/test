// #include <iostream>
// #include <fstream>
// #include <vector>
// #include <string>
// // #include <nlohmann/json.hpp>
// // using json = nlohmann::json;
// // #include "json.hpp" 
// #include "nlohmann/json.hpp"
// #include <cstdlib>


// using namespace std;
#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include "json.hpp"  // or "nlohmann/json.hpp"

using json = nlohmann::json;
using namespace std;


// Function to convert string number in given base to decimal integer (long long for large numbers)
long long convertToDecimal(const string& valueStr, int base) {
    return strtoll(valueStr.c_str(), nullptr, base);
}

// Given roots, returns vector of coefficients for monic polynomial
vector<double> polynomialFromRoots(const vector<double>& roots) {
    int n = roots.size();
    vector<double> coef(n + 1, 0.0);
    coef[0] = 1.0; // monic polynomial

    for (int i = 0; i < n; ++i) {
        for (int j = i + 1; j >= 1; --j) {
            coef[j] -= roots[i] * coef[j - 1];
        }
    }
    return coef;
}

int main() {
    // Open and parse JSON file
    ifstream file("data.json");
    if (!file.is_open()) {
        cerr << "Could not open the JSON file!" << endl;
        return 1;
    }

    json j;
    file >> j;

    // Extract number of roots 'n' from keys
    int n = j["keys"]["n"];

    vector<double> roots;

    // Iterate over JSON elements to collect roots (skip "keys")
    for (auto& element : j.items()) {
        if (element.key() == "keys") continue;

        int base = stoi(element.value()["base"].get<string>());
        string valueStr = element.value()["value"];

        // Convert value string in given base to decimal long long
        long long decimalValue = convertToDecimal(valueStr, base);

        roots.push_back(static_cast<double>(decimalValue));
    }

    if (roots.size() != n) {
        cerr << "Warning: Number of roots found (" << roots.size() << ") does not match n (" << n << ")." << endl;
    }

    // Calculate polynomial coefficients
    auto coef = polynomialFromRoots(roots);

    // Print coefficients
    cout << "The polynomial coefficients are:\n";
    for (auto c : coef)
        cout << c << " ";
    cout << endl;

    return 0;
}
