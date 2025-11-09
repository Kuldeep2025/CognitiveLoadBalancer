#ifndef UTILS_H
#define UTILS_H

#include <string>
#include <vector>
#include <ctime>

using namespace std;

// Utility namespace with helper functions
namespace Utils {
    // Date and time utilities
    string formatTime(time_t timestamp);
    string formatDate(time_t timestamp);
    time_t stringToTime(const string& dateStr);
    int daysBetween(time_t start, time_t end);
    time_t addDays(time_t date, int days);
    
    // String utilities
    string toUpper(string str);
    string toLower(string str);
    string trim(string str);
    vector<string> split(const string& str, char delimiter);
    
    // Validation utilities
    bool isValidDate(const string& dateStr);
    bool isValidPriority(int priority);
    bool isValidWeight(double weight);
    bool isValidPercentage(double percentage);
    
    // Display utilities
    void printHeader(const string& title);
    void printSeparator(char ch = '-', int length = 60);
    void printSuccess(const string& message);
    void printWarning(const string& message);
    void printError(const string& message);
    void printInfo(const string& message);
    
    // Color codes for terminal output
    const string RESET = "\033[0m";
    const string RED = "\033[31m";
    const string GREEN = "\033[32m";
    const string YELLOW = "\033[33m";
    const string BLUE = "\033[34m";
    const string MAGENTA = "\033[35m";
    const string CYAN = "\033[36m";
    const string WHITE = "\033[37m";
    const string BOLD = "\033[1m";
    
    // Progress bar
    void displayProgressBar(double percentage, int width = 40);
    
    // Menu utilities
    int getMenuChoice(int minChoice, int maxChoice);
    string getStringInput(const string& prompt);
    int getIntInput(const string& prompt, int min, int max);
    double getDoubleInput(const string& prompt, double min, double max);
    bool getYesNoInput(const string& prompt);
    
    // Load status visualization
    string getLoadStatusBar(double percentage);
    string getLoadStatusColor(double percentage);
    string getLoadStatusEmoji(double percentage);
    
    // File utilities (for future persistence)
    bool fileExists(const string& filename);
    vector<string> readLines(const string& filename);
    bool writeLines(const string& filename, const vector<string>& lines);
}

#endif
