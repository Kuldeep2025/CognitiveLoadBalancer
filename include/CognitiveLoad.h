#ifndef COGNITIVE_LOAD_H
#define COGNITIVE_LOAD_H

#include <vector>
#include <map>
#include <string>
#include "MentalCommitment.h"

using namespace std;

// Structure to hold load breakdown
struct LoadBreakdown {
    double workingMemoryLoad;
    double longTermLoad;
    double emotionalLoad;
    double totalLoad;
    double capacityPercentage;
};

// Class to track and calculate cognitive load
class CognitiveLoad {
private:
    vector<MentalCommitment*> commitments;
    double workingMemoryLoad;
    double longTermLoad;
    double emotionalLoad;
    double totalLoad;
    
    // Load type multipliers
    static constexpr double WORKING_MEMORY_MULTIPLIER = 1.5;
    static constexpr double LONG_TERM_MULTIPLIER = 1.0;
    static constexpr double EMOTIONAL_MULTIPLIER = 1.3;

public:
    CognitiveLoad();
    ~CognitiveLoad();
    
    // Add/Remove commitments
    void addCommitment(MentalCommitment* commitment);
    bool removeCommitment(int commitmentID);
    MentalCommitment* getCommitment(int commitmentID);
    
    // Load calculations
    void calculateAllLoads();
    double calculateTotalLoad();
    LoadBreakdown analyzeLoadDistribution();
    
    // Load type calculations
    double calculateWorkingMemoryLoad();
    double calculateLongTermLoad();
    double calculateEmotionalLoad();
    
    // Getters
    double getTotalLoad() const { return totalLoad; }
    double getWorkingMemoryLoad() const { return workingMemoryLoad; }
    double getLongTermLoad() const { return longTermLoad; }
    double getEmotionalLoad() const { return emotionalLoad; }
    vector<MentalCommitment*> getCommitments() const { return commitments; }
    int getCommitmentCount() const { return commitments.size(); }
    
    // Utility methods
    void displayAllCommitments() const;
    map<string, int> getCommitmentsByType() const;
    double getAveragePriority() const;
};

#endif
