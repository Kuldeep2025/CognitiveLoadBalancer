#ifndef LOAD_MANAGEMENT_H
#define LOAD_MANAGEMENT_H

#include <string>
#include <vector>
#include <map>
#include "User.h"
#include "MentalCommitment.h"

using namespace std;

// Structure for recommendations
struct Recommendation {
    string type;           // "Pause", "Delegate", "Defer", "Prioritize"
    int commitmentID;
    string commitmentTitle;
    string reason;
    int priorityScore;     // Higher = more important recommendation
    string actionSteps;
};

// Structure for unloading strategy
struct UnloadingStrategy {
    string strategyName;
    vector<Recommendation> recommendations;
    double expectedLoadReduction;
    int estimatedDays;
    string description;
};

// Class for intelligent load management
class LoadManagement {
private:
    User* user;
    vector<Recommendation> currentRecommendations;
    
    // Analysis methods
    vector<MentalCommitment*> identifyHighLoadItems();
    vector<MentalCommitment*> identifyLowPriorityItems();
    vector<MentalCommitment*> identifyDelegatableItems();
    vector<MentalCommitment*> identifyDeferrableItems();
    
    // Scoring methods
    int calculatePauseScore(MentalCommitment* commitment);
    int calculateDelegationScore(MentalCommitment* commitment);
    int calculateDeferScore(MentalCommitment* commitment);

public:
    // Constructor
    LoadManagement(User* user);
    
    // Recommendation generation
    vector<Recommendation> generateRecommendations();
    vector<Recommendation> getPauseRecommendations();
    vector<Recommendation> getDelegationSuggestions();
    vector<Recommendation> getDeferralSuggestions();
    vector<Recommendation> getPrioritizationAdvice();
    
    // Strategy creation
    UnloadingStrategy createUnloadingStrategy();
    UnloadingStrategy createEmergencyStrategy();    // For critical overload
    UnloadingStrategy createGradualStrategy();      // For moderate overload
    UnloadingStrategy createOptimizationStrategy(); // For fine-tuning
    
    // Workload optimization
    void optimizeWorkload();
    vector<string> suggestTaskReordering();
    map<string, vector<MentalCommitment*>> categorizeByUrgency();
    
    // Recovery suggestions
    vector<string> suggestRecoveryActivities();
    int calculateOptimalRecoveryDuration();
    
    // Display methods
    void displayRecommendations() const;
    void displayStrategy(const UnloadingStrategy& strategy) const;
    
    // Apply recommendations
    bool applyRecommendation(int recommendationIndex);
    void implementStrategy(const UnloadingStrategy& strategy);
    
    // Getters
    vector<Recommendation> getCurrentRecommendations() const { 
        return currentRecommendations; 
    }
};

#endif
