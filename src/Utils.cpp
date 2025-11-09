#include "../include/Utils.h"
#include <iostream>
#include <sstream>
#include <algorithm>
#include <iomanip>
#include <limits>

using namespace std;

namespace Utils {

string formatTime(time_t timestamp) {
    char buffer[80];
    struct tm* timeinfo = localtime(&timestamp);
    strftime(buffer, sizeof(buffer), "%I:%M %p", timeinfo);
    return string(buffer);
}

string formatDate(time_t timestamp) {
    char buffer[80];
    struct tm* timeinfo = localtime(&timestamp);
    strftime(buffer, sizeof(buffer), "%Y-%m-%d", timeinfo);
    return string(buffer);
}

time_t stringToTime(const string& dateStr) {
    struct tm tm = {};
    istringstream ss(dateStr);
    ss >> get_time(&tm, "%Y-%m-%d");
    return mktime(&tm);
}

int daysBetween(time_t start, time_t end) {
    double seconds = difftime(end, start);
    return static_cast<int>(seconds / (60 * 60 * 24));
}

time_t addDays(time_t date, int days) {
    return date + (days * 24 * 60 * 60);
}

string toUpper(string str) {
    transform(str.begin(), str.end(), str.begin(), ::toupper);
    return str;
}

string toLower(string str) {
    transform(str.begin(), str.end(), str.begin(), ::tolower);
    return str;
}

string trim(string str) {
    size_t start = str.find_first_not_of(" \t\n\r");
    size_t end = str.find_last_not_of(" \t\n\r");
    
    if (start == string::npos) return "";
    return str.substr(start, end - start + 1);
}

vector<string> split(const string& str, char delimiter) {
    vector<string> tokens;
    stringstream ss(str);
    string token;
    
    while (getline(ss, token, delimiter)) {
        tokens.push_back(trim(token));
    }
    
    return tokens;
}

bool isValidDate(const string& dateStr) {
    if (dateStr.length() != 10) return false;
    if (dateStr[4] != '-' || dateStr[7] != '-') return false;
    
    // Basic validation - can be enhanced
    return true;
}

bool isValidPriority(int priority) {
    return priority >= 1 && priority <= 5;
}

bool isValidWeight(double weight) {
    return weight >= 1.0 && weight <= 10.0;
}

bool isValidPercentage(double percentage) {
    return percentage >= 0.0 && percentage <= 100.0;
}

void printHeader(const string& title) {
    int width = 60;
    int padding = (width - title.length()) / 2;
    
    cout << "\n" << string(width, '=') << "\n";
    cout << string(padding, ' ') << title << "\n";
    cout << string(width, '=') << "\n\n";
}

void printSeparator(char ch, int length) {
    cout << string(length, ch) << "\n";
}

void printSuccess(const string& message) {
    cout << GREEN << "✅ " << message << RESET << "\n";
}

void printWarning(const string& message) {
    cout << YELLOW << "⚠️  " << message << RESET << "\n";
}

void printError(const string& message) {
    cout << RED << "❌ " << message << RESET << "\n";
}

void printInfo(const string& message) {
    cout << CYAN << "ℹ️  " << message << RESET << "\n";
}

void displayProgressBar(double percentage, int width) {
    int filled = static_cast<int>((percentage / 100.0) * width);
    
    cout << "[";
    for (int i = 0; i < width; i++) {
        if (i < filled) cout << "█";
        else cout << "░";
    }
    cout << "] " << fixed << setprecision(1) << percentage << "%";
}

int getMenuChoice(int minChoice, int maxChoice) {
    int choice;
    while (true) {
        cout << "\nEnter choice (" << minChoice << "-" << maxChoice << "): ";
        if (cin >> choice) {
            if (choice >= minChoice && choice <= maxChoice) {
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                return choice;
            }
        }
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        printError("Invalid input. Please try again.");
    }
}

string getStringInput(const string& prompt) {
    string input;
    cout << prompt;
    getline(cin, input);
    return trim(input);
}

int getIntInput(const string& prompt, int min, int max) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value) {
            if (value >= min && value <= max) {
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                return value;
            }
        }
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        printError("Invalid input. Please enter a number between " + 
                   to_string(min) + " and " + to_string(max));
    }
}

double getDoubleInput(const string& prompt, double min, double max) {
    double value;
    while (true) {
        cout << prompt;
        if (cin >> value) {
            if (value >= min && value <= max) {
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                return value;
            }
        }
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input. Please enter a number between " 
             << min << " and " << max << "\n";
    }
}

bool getYesNoInput(const string& prompt) {
    string input;
    while (true) {
        cout << prompt << " (y/n): ";
        getline(cin, input);
        input = toLower(trim(input));
        
        if (input == "y" || input == "yes") return true;
        if (input == "n" || input == "no") return false;
        
        printError("Please enter 'y' or 'n'");
    }
}

string getLoadStatusBar(double percentage) {
    int width = 30;
    int filled = static_cast<int>((percentage / 100.0) * width);
    
    string bar = "[";
    for (int i = 0; i < width; i++) {
        if (i < filled) bar += "█";
        else bar += "░";
    }
    bar += "]";
    
    return bar;
}

string getLoadStatusColor(double percentage) {
    if (percentage >= 95.0) return RED;
    if (percentage >= 85.0) return YELLOW;
    if (percentage >= 75.0) return MAGENTA;
    if (percentage >= 50.0) return GREEN;
    return CYAN;
}

string getLoadStatusEmoji(double percentage) {
    if (percentage >= 95.0) return "🔴";
    if (percentage >= 85.0) return "🟠";
    if (percentage >= 75.0) return "🟡";
    if (percentage >= 50.0) return "🟢";
    return "🔵";
}

bool fileExists(const string& filename) {
    // Simple implementation - can use <filesystem> in C++17
    return false;  // Placeholder
}

vector<string> readLines(const string& filename) {
    vector<string> lines;
    // Placeholder for file reading
    return lines;
}

bool writeLines(const string& filename, const vector<string>& lines) {
    // Placeholder for file writing
    return false;
}

} // namespace Utils
