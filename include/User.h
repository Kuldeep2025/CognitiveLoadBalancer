#ifndef USER_H
#define USER_H

#include <string>
#include <vector>
#include <ctime>
#include "CognitiveLoad.h"

using namespace std;

// Structure for overload history entry
struct OverloadEvent {
    time_t timestamp;
    double loadPercentage;
    int commitmentCount;
    string notes;
};

// Structure for recovery period
struct RecoveryPeriod {
    time_t startTime;
    time_t endTime;
    double loadBefore;
    double loadAfter;
    string recoveryActivity;
};

// Class representing a user profile
class User {
private:
    string userID;
    string name;
    double cognitiveCapacity;      // Maximum cognitive load capacity (default: 100)
    double currentLoadPercentage;
    
    // Threshold levels for warnings
    double warningThreshold;       // 75%
    double criticalThreshold;      // 85%
    double dangerThreshold;        // 95%
    
    double recoveryRate;           // How quickly capacity replenishes (points per hour)
    vector<OverloadEvent> overloadHistory;
    vector<RecoveryPeriod> recoveryHistory;
    
    CognitiveLoad* cognitiveLoad;
    time_t lastUpdateTime;
    
    // Personal patterns
    int productiveHoursPerDay;
    string peakProductivityTime;   // "Morning", "Afternoon", "Evening", "Night"

public:
    // Constructor & Destructor
    User(string id, string name, double capacity = 100.0);
    ~User();
    
    // Capacity management
    void updateCapacity(double newCapacity);
    void adjustCapacityBasedOnHistory();
    double calculateCurrentLoadPercentage();
    
    // Overload prediction
    bool predictOverload(int daysAhead = 7);
    string getLoadStatus() const;
    double getLoadTrend() const;
    
    // Recovery
    void scheduleRecovery(string activity, int durationHours);
    vector<string> getRecoverySchedule() const;
    void applyRecovery(double hoursRested);
    
    // History management
    void recordOverloadEvent(double loadPercentage, string notes);
    void recordRecoveryPeriod(time_t start, time_t end, double loadBefore, 
                             double loadAfter, string activity);
    vector<OverloadEvent> getRecentOverloads(int days = 30) const;
    
    // Commitment management through user
    void addCommitment(MentalCommitment* commitment);
    bool removeCommitment(int commitmentID);
    void updateCommitmentStatus(int commitmentID, string status);
    
    // Getters
    string getUserID() const { return userID; }
    string getName() const { return name; }
    double getCognitiveCapacity() const { return cognitiveCapacity; }
    double getCurrentLoadPercentage() const { return currentLoadPercentage; }
    double getWarningThreshold() const { return warningThreshold; }
    double getCriticalThreshold() const { return criticalThreshold; }
    double getDangerThreshold() const { return dangerThreshold; }
    double getRecoveryRate() const { return recoveryRate; }
    CognitiveLoad* getCognitiveLoad() const { return cognitiveLoad; }
    int getProductiveHoursPerDay() const { return productiveHoursPerDay; }
    
    // Setters
    void setThresholds(double warning, double critical, double danger);
    void setRecoveryRate(double rate);
    void setProductiveHours(int hours);
    void setPeakProductivityTime(string time);
    
    // Display methods
    void displayProfile() const;
    void displayLoadSummary() const;
    void displayHistory() const;
};

#endif
