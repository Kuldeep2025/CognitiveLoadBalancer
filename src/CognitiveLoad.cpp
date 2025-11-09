#include "../include/CognitiveLoad.h"
#include <iostream>
#include <algorithm>

using namespace std;

CognitiveLoad::CognitiveLoad() 
    : workingMemoryLoad(0.0), longTermLoad(0.0), emotionalLoad(0.0), totalLoad(0.0) {}

CognitiveLoad::~CognitiveLoad() {
    // Clean up dynamically allocated commitments
    for (auto commitment : commitments) {
        delete commitment;
    }
    commitments.clear();
}

void CognitiveLoad::addCommitment(MentalCommitment* commitment) {
    if (commitment != nullptr) {
        commitments.push_back(commitment);
        calculateAllLoads();
    }
}

bool CognitiveLoad::removeCommitment(int commitmentID) {
    for (auto it = commitments.begin(); it != commitments.end(); ++it) {
        if ((*it)->getCommitmentID() == commitmentID) {
            delete *it;
            commitments.erase(it);
            calculateAllLoads();
            return true;
        }
    }
    return false;
}

MentalCommitment* CognitiveLoad::getCommitment(int commitmentID) {
    for (auto commitment : commitments) {
        if (commitment->getCommitmentID() == commitmentID) {
            return commitment;
        }
    }
    return nullptr;
}

void CognitiveLoad::calculateAllLoads() {
    workingMemoryLoad = calculateWorkingMemoryLoad();
    longTermLoad = calculateLongTermLoad();
    emotionalLoad = calculateEmotionalLoad();
    totalLoad = calculateTotalLoad();
}

double CognitiveLoad::calculateTotalLoad() {
    double total = 0.0;
    
    for (auto commitment : commitments) {
        if (commitment->getStatus() == "Active") {
            total += commitment->calculateWeight();
        }
    }
    
    return total;
}

double CognitiveLoad::calculateWorkingMemoryLoad() {
    double load = 0.0;
    
    for (auto commitment : commitments) {
        if (commitment->getStatus() == "Active") {
            // Projects and tasks with approaching deadlines heavily impact working memory
            ActiveProject* project = dynamic_cast<ActiveProject*>(commitment);
            if (project != nullptr) {
                load += project->calculateWeight() * WORKING_MEMORY_MULTIPLIER;
            }
            
            // Learning goals actively being pursued
            LearningGoal* learning = dynamic_cast<LearningGoal*>(commitment);
            if (learning != nullptr && learning->getDaysUntilDeadline() <= 30) {
                load += learning->calculateWeight() * WORKING_MEMORY_MULTIPLIER;
            }
        }
    }
    
    return load;
}

double CognitiveLoad::calculateLongTermLoad() {
    double load = 0.0;
    
    for (auto commitment : commitments) {
        if (commitment->getStatus() == "Active") {
            // Responsibilities and long-term commitments
            Responsibility* responsibility = dynamic_cast<Responsibility*>(commitment);
            if (responsibility != nullptr) {
                load += responsibility->calculateWeight() * LONG_TERM_MULTIPLIER;
            }
            
            // Long-term learning goals
            LearningGoal* learning = dynamic_cast<LearningGoal*>(commitment);
            if (learning != nullptr && learning->getDaysUntilDeadline() > 30) {
                load += learning->calculateWeight() * LONG_TERM_MULTIPLIER;
            }
        }
    }
    
    return load;
}

double CognitiveLoad::calculateEmotionalLoad() {
    double load = 0.0;
    
    for (auto commitment : commitments) {
        if (commitment->getStatus() == "Active") {
            // Worries have high emotional impact
            BackgroundWorry* worry = dynamic_cast<BackgroundWorry*>(commitment);
            if (worry != nullptr) {
                load += worry->calculateWeight() * EMOTIONAL_MULTIPLIER;
            }
            
            // High-stress responsibilities
            Responsibility* responsibility = dynamic_cast<Responsibility*>(commitment);
            if (responsibility != nullptr && responsibility->getStressLevel() >= 7) {
                load += responsibility->calculateWeight() * 0.5 * EMOTIONAL_MULTIPLIER;
            }
            
            // High-priority projects under pressure
            if (commitment->getPriority() >= 4 && commitment->getDaysUntilDeadline() <= 7) {
                load += commitment->calculateWeight() * 0.3 * EMOTIONAL_MULTIPLIER;
            }
        }
    }
    
    return load;
}

LoadBreakdown CognitiveLoad::analyzeLoadDistribution() {
    calculateAllLoads();
    
    LoadBreakdown breakdown;
    breakdown.workingMemoryLoad = workingMemoryLoad;
    breakdown.longTermLoad = longTermLoad;
    breakdown.emotionalLoad = emotionalLoad;
    breakdown.totalLoad = totalLoad;
    breakdown.capacityPercentage = 0.0;  // Will be set by User class
    
    return breakdown;
}

void CognitiveLoad::displayAllCommitments() const {
    if (commitments.empty()) {
        cout << "\n📭 No commitments found.\n";
        return;
    }
    
    cout << "\n╔════════════════════════════════════════════════════════╗\n";
    cout << "║           ALL MENTAL COMMITMENTS (" << commitments.size() << ")             ║\n";
    cout << "╚════════════════════════════════════════════════════════╝\n";
    
    int projectCount = 0, learningCount = 0, responsibilityCount = 0, worryCount = 0;
    
    for (auto commitment : commitments) {
        commitment->displayDetails();
        
        if (dynamic_cast<ActiveProject*>(commitment)) projectCount++;
        else if (dynamic_cast<LearningGoal*>(commitment)) learningCount++;
        else if (dynamic_cast<Responsibility*>(commitment)) responsibilityCount++;
        else if (dynamic_cast<BackgroundWorry*>(commitment)) worryCount++;
    }
    
    cout << "\n📊 Summary by Type:\n";
    cout << "   Projects: " << projectCount << "\n";
    cout << "   Learning Goals: " << learningCount << "\n";
    cout << "   Responsibilities: " << responsibilityCount << "\n";
    cout << "   Worries: " << worryCount << "\n";
}

map<string, int> CognitiveLoad::getCommitmentsByType() const {
    map<string, int> typeCount;
    typeCount["Projects"] = 0;
    typeCount["Learning"] = 0;
    typeCount["Responsibilities"] = 0;
    typeCount["Worries"] = 0;
    
    for (auto commitment : commitments) {
        if (dynamic_cast<ActiveProject*>(commitment)) typeCount["Projects"]++;
        else if (dynamic_cast<LearningGoal*>(commitment)) typeCount["Learning"]++;
        else if (dynamic_cast<Responsibility*>(commitment)) typeCount["Responsibilities"]++;
        else if (dynamic_cast<BackgroundWorry*>(commitment)) typeCount["Worries"]++;
    }
    
    return typeCount;
}

double CognitiveLoad::getAveragePriority() const {
    if (commitments.empty()) return 0.0;
    
    double totalPriority = 0.0;
    int activeCount = 0;
    
    for (auto commitment : commitments) {
        if (commitment->getStatus() == "Active") {
            totalPriority += commitment->getPriority();
            activeCount++;
        }
    }
    
    return activeCount > 0 ? totalPriority / activeCount : 0.0;
}
