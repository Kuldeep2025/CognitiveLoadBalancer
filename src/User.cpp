#include "../include/User.h"
#include <iostream>
#include <iomanip>
#include <algorithm>

using namespace std;

User::User(string id, string name, double capacity)
    : userID(id), name(name), cognitiveCapacity(capacity), currentLoadPercentage(0.0),
      warningThreshold(75.0), criticalThreshold(85.0), dangerThreshold(95.0),
      recoveryRate(10.0), productiveHoursPerDay(8), peakProductivityTime("Morning") {
    cognitiveLoad = new CognitiveLoad();
    lastUpdateTime = time(nullptr);
}

User::~User() {
    delete cognitiveLoad;
}

void User::updateCapacity(double newCapacity) {
    if (newCapacity > 0) {
        cognitiveCapacity = newCapacity;
        currentLoadPercentage = calculateCurrentLoadPercentage();
    }
}

void User::adjustCapacityBasedOnHistory() {
    if (overloadHistory.size() < 5) return;  // Need sufficient data
    
    // Analyze recent overload patterns
    int recentOverloads = 0;
    time_t thirtyDaysAgo = time(nullptr) - (30 * 24 * 60 * 60);
    
    for (const auto& event : overloadHistory) {
        if (event.timestamp >= thirtyDaysAgo) {
            recentOverloads++;
        }
    }
    
    // Adjust capacity based on performance
    if (recentOverloads > 5) {
        // Frequently overloaded - might be overestimating capacity
        cognitiveCapacity *= 0.95;
        cout << "⚠️  Capacity adjusted down to " << cognitiveCapacity 
             << " based on recent overload patterns.\n";
    } else if (recentOverloads == 0 && overloadHistory.size() > 10) {
        // No recent overloads - might be underestimating capacity
        cognitiveCapacity *= 1.05;
        cout << "✅ Capacity adjusted up to " << cognitiveCapacity 
             << " - you're handling load well!\n";
    }
}

double User::calculateCurrentLoadPercentage() {
    cognitiveLoad->calculateAllLoads();
    double totalLoad = cognitiveLoad->getTotalLoad();
    currentLoadPercentage = (totalLoad / cognitiveCapacity) * 100.0;
    lastUpdateTime = time(nullptr);
    return currentLoadPercentage;
}

bool User::predictOverload(int daysAhead) {
    // Check current load
    double currentLoad = calculateCurrentLoadPercentage();
    
    if (currentLoad >= dangerThreshold) {
        return true;  // Already at danger level
    }
    
    // Analyze upcoming deadlines
    vector<MentalCommitment*> commitments = cognitiveLoad->getCommitments();
    int upcomingDeadlines = 0;
    
    time_t futureDate = time(nullptr) + (daysAhead * 24 * 60 * 60);
    
    for (auto commitment : commitments) {
        if (commitment->getStatus() == "Active") {
            time_t deadline = commitment->getDeadline();
            if (deadline <= futureDate && deadline > time(nullptr)) {
                upcomingDeadlines++;
            }
        }
    }
    
    // Predict overload based on deadline concentration
    if (upcomingDeadlines >= 3 && currentLoad >= warningThreshold) {
        return true;
    }
    
    // Check load trend
    double trend = getLoadTrend();
    if (trend > 5.0 && currentLoad >= criticalThreshold) {
        return true;  // Rapidly increasing load
    }
    
    return false;
}

string User::getLoadStatus() const {
    if (currentLoadPercentage >= dangerThreshold) {
        return "🔴 DANGER - Critical Overload";
    } else if (currentLoadPercentage >= criticalThreshold) {
        return "🟠 CRITICAL - High Load";
    } else if (currentLoadPercentage >= warningThreshold) {
        return "🟡 WARNING - Elevated Load";
    } else if (currentLoadPercentage >= 50.0) {
        return "🟢 NORMAL - Moderate Load";
    } else {
        return "🔵 OPTIMAL - Low Load";
    }
}

double User::getLoadTrend() const {
    if (overloadHistory.size() < 2) return 0.0;
    
    // Compare last two load measurements
    double recentLoad = overloadHistory.back().loadPercentage;
    double previousLoad = overloadHistory[overloadHistory.size() - 2].loadPercentage;
    
    return recentLoad - previousLoad;
}

void User::scheduleRecovery(string activity, int durationHours) {
    RecoveryPeriod recovery;
    recovery.startTime = time(nullptr);
    recovery.endTime = recovery.startTime + (durationHours * 60 * 60);
    recovery.loadBefore = currentLoadPercentage;
    recovery.recoveryActivity = activity;
    
    // Simulate load reduction during recovery
    double loadReduction = recoveryRate * durationHours;
    recovery.loadAfter = max(0.0, currentLoadPercentage - loadReduction);
    
    recoveryHistory.push_back(recovery);
    
    cout << "✅ Recovery scheduled: " << activity << " for " << durationHours << " hours\n";
    cout << "📉 Expected load reduction: " << loadReduction << "%\n";
}

vector<string> User::getRecoverySchedule() const {
    vector<string> suggestions;
    
    if (currentLoadPercentage >= dangerThreshold) {
        suggestions.push_back("URGENT: Take immediate 2-hour break");
        suggestions.push_back("Consider taking a full day off");
        suggestions.push_back("Delegate or defer non-critical tasks");
    } else if (currentLoadPercentage >= criticalThreshold) {
        suggestions.push_back("Schedule 1-hour break today");
        suggestions.push_back("Plan light activity evening");
        suggestions.push_back("Ensure 8 hours sleep tonight");
    } else if (currentLoadPercentage >= warningThreshold) {
        suggestions.push_back("Take 30-minute break");
        suggestions.push_back("Schedule downtime this weekend");
    } else {
        suggestions.push_back("Maintain current balance");
        suggestions.push_back("Continue healthy routines");
    }
    
    return suggestions;
}

void User::applyRecovery(double hoursRested) {
    double loadReduction = recoveryRate * hoursRested;
    currentLoadPercentage = max(0.0, currentLoadPercentage - loadReduction);
    
    cout << "✅ Recovery applied: " << hoursRested << " hours\n";
    cout << "📉 Load reduced by " << loadReduction << "%\n";
    cout << "📊 New load: " << currentLoadPercentage << "%\n";
}

void User::recordOverloadEvent(double loadPercentage, string notes) {
    OverloadEvent event;
    event.timestamp = time(nullptr);
    event.loadPercentage = loadPercentage;
    event.commitmentCount = cognitiveLoad->getCommitmentCount();
    event.notes = notes;
    
    overloadHistory.push_back(event);
    
    // Adjust capacity if needed
    if (overloadHistory.size() % 10 == 0) {
        adjustCapacityBasedOnHistory();
    }
}

void User::recordRecoveryPeriod(time_t start, time_t end, double loadBefore, 
                               double loadAfter, string activity) {
    RecoveryPeriod recovery;
    recovery.startTime = start;
    recovery.endTime = end;
    recovery.loadBefore = loadBefore;
    recovery.loadAfter = loadAfter;
    recovery.recoveryActivity = activity;
    
    recoveryHistory.push_back(recovery);
}

vector<OverloadEvent> User::getRecentOverloads(int days) const {
    vector<OverloadEvent> recent;
    time_t cutoff = time(nullptr) - (days * 24 * 60 * 60);
    
    for (const auto& event : overloadHistory) {
        if (event.timestamp >= cutoff) {
            recent.push_back(event);
        }
    }
    
    return recent;
}

void User::addCommitment(MentalCommitment* commitment) {
    cognitiveLoad->addCommitment(commitment);
    calculateCurrentLoadPercentage();
    
    // Check for overload after adding
    if (currentLoadPercentage >= criticalThreshold) {
        cout << "⚠️  WARNING: Adding this commitment brings you to " 
             << fixed << setprecision(1) << currentLoadPercentage << "% capacity!\n";
    }
}

bool User::removeCommitment(int commitmentID) {
    bool removed = cognitiveLoad->removeCommitment(commitmentID);
    if (removed) {
        calculateCurrentLoadPercentage();
        cout << "✅ Commitment removed. New load: " << fixed << setprecision(1) 
             << currentLoadPercentage << "%\n";
    }
    return removed;
}

void User::updateCommitmentStatus(int commitmentID, string status) {
    MentalCommitment* commitment = cognitiveLoad->getCommitment(commitmentID);
    if (commitment != nullptr) {
        commitment->setStatus(status);
        calculateCurrentLoadPercentage();
        cout << "✅ Status updated to: " << status << "\n";
    }
}

void User::setThresholds(double warning, double critical, double danger) {
    warningThreshold = warning;
    criticalThreshold = critical;
    dangerThreshold = danger;
}

void User::setRecoveryRate(double rate) {
    if (rate > 0) {
        recoveryRate = rate;
    }
}

void User::setProductiveHours(int hours) {
    if (hours > 0 && hours <= 24) {
        productiveHoursPerDay = hours;
    }
}

void User::setPeakProductivityTime(string time) {
    peakProductivityTime = time;
}

void User::displayProfile() const {
    cout << "\n╔════════════════════════════════════════════════════════╗\n";
    cout << "║                    USER PROFILE                       ║\n";
    cout << "╚════════════════════════════════════════════════════════╝\n";
    cout << "👤 Name: " << name << "\n";
    cout << "🆔 ID: " << userID << "\n";
    cout << "🧠 Cognitive Capacity: " << cognitiveCapacity << "\n";
    cout << "⏰ Productive Hours/Day: " << productiveHoursPerDay << "\n";
    cout << "🌅 Peak Productivity: " << peakProductivityTime << "\n";
    cout << "📊 Recovery Rate: " << recoveryRate << " points/hour\n";
    cout << "\n🎯 Thresholds:\n";
    cout << "   Warning: " << warningThreshold << "%\n";
    cout << "   Critical: " << criticalThreshold << "%\n";
    cout << "   Danger: " << dangerThreshold << "%\n";
    cout << "\n📈 History:\n";
    cout << "   Total Overload Events: " << overloadHistory.size() << "\n";
    cout << "   Recovery Sessions: " << recoveryHistory.size() << "\n";
}

void User::displayLoadSummary() const {
    cout << "\n╔════════════════════════════════════════════════════════╗\n";
    cout << "║              COGNITIVE LOAD SUMMARY                   ║\n";
    cout << "╚════════════════════════════════════════════════════════╝\n";
    
    LoadBreakdown breakdown = cognitiveLoad->analyzeLoadDistribution();
    
    cout << "\n📊 Current Load: " << fixed << setprecision(1) 
         << currentLoadPercentage << "% of capacity\n";
    cout << "🎯 Status: " << getLoadStatus() << "\n\n";
    
    cout << "📈 Load Breakdown:\n";
    cout << "   Working Memory: " << breakdown.workingMemoryLoad << "\n";
    cout << "   Long-term: " << breakdown.longTermLoad << "\n";
    cout << "   Emotional: " << breakdown.emotionalLoad << "\n";
    cout << "   ─────────────────────\n";
    cout << "   Total: " << breakdown.totalLoad << "\n\n";
    
    cout << "📋 Active Commitments: " << cognitiveLoad->getCommitmentCount() << "\n";
    
    map<string, int> typeCount = cognitiveLoad->getCommitmentsByType();
    cout << "   Projects: " << typeCount["Projects"] << "\n";
    cout << "   Learning: " << typeCount["Learning"] << "\n";
    cout << "   Responsibilities: " << typeCount["Responsibilities"] << "\n";
    cout << "   Worries: " << typeCount["Worries"] << "\n";
    
    // Display load bar
    cout << "\n";
    int barLength = 50;
    int filled = static_cast<int>((currentLoadPercentage / 100.0) * barLength);
    cout << "[";
    for (int i = 0; i < barLength; i++) {
        if (i < filled) cout << "█";
        else cout << "░";
    }
    cout << "] " << fixed << setprecision(1) << currentLoadPercentage << "%\n";
}

void User::displayHistory() const {
    cout << "\n╔════════════════════════════════════════════════════════╗\n";
    cout << "║                  HISTORY & TRENDS                     ║\n";
    cout << "╚════════════════════════════════════════════════════════╝\n";
    
    cout << "\n📉 Recent Overload Events (Last 30 days):\n";
    vector<OverloadEvent> recent = getRecentOverloads(30);
    
    if (recent.empty()) {
        cout << "   ✅ No overload events - Great job!\n";
    } else {
        for (size_t i = 0; i < min(recent.size(), size_t(5)); i++) {
            cout << "   • " << fixed << setprecision(1) << recent[i].loadPercentage 
                 << "% - " << recent[i].commitmentCount << " commitments\n";
            if (!recent[i].notes.empty()) {
                cout << "     Note: " << recent[i].notes << "\n";
            }
        }
    }
    
    cout << "\n💆 Recent Recovery Periods:\n";
    if (recoveryHistory.empty()) {
        cout << "   No recovery periods logged\n";
    } else {
        size_t start = recoveryHistory.size() > 5 ? recoveryHistory.size() - 5 : 0;
        for (size_t i = start; i < recoveryHistory.size(); i++) {
            cout << "   • " << recoveryHistory[i].recoveryActivity << "\n";
            cout << "     Load: " << fixed << setprecision(1) 
                 << recoveryHistory[i].loadBefore << "% → " 
                 << recoveryHistory[i].loadAfter << "%\n";
        }
    }
}
