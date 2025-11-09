#include "../include/LoadManagement.h"
#include <iostream>
#include <algorithm>
#include <iomanip>

using namespace std;

LoadManagement::LoadManagement(User* user) : user(user) {}

vector<MentalCommitment*> LoadManagement::identifyHighLoadItems() {
    vector<MentalCommitment*> highLoadItems;
    vector<MentalCommitment*> commitments = user->getCognitiveLoad()->getCommitments();
    
    for (auto commitment : commitments) {
        if (commitment->getStatus() == "Active" && commitment->calculateWeight() > 8.0) {
            highLoadItems.push_back(commitment);
        }
    }
    
    return highLoadItems;
}

vector<MentalCommitment*> LoadManagement::identifyLowPriorityItems() {
    vector<MentalCommitment*> lowPriorityItems;
    vector<MentalCommitment*> commitments = user->getCognitiveLoad()->getCommitments();
    
    for (auto commitment : commitments) {
        if (commitment->getStatus() == "Active" && commitment->getPriority() <= 2) {
            lowPriorityItems.push_back(commitment);
        }
    }
    
    return lowPriorityItems;
}

vector<MentalCommitment*> LoadManagement::identifyDelegatableItems() {
    vector<MentalCommitment*> delegatableItems;
    vector<MentalCommitment*> commitments = user->getCognitiveLoad()->getCommitments();
    
    for (auto commitment : commitments) {
        if (commitment->getStatus() == "Active") {
            // Projects with team can be delegated
            ActiveProject* project = dynamic_cast<ActiveProject*>(commitment);
            if (project != nullptr && project->getProjectType() != "Personal") {
                delegatableItems.push_back(commitment);
            }
            
            // Some responsibilities can be delegated
            Responsibility* resp = dynamic_cast<Responsibility*>(commitment);
            if (resp != nullptr && resp->getCategory() != "Personal" && 
                resp->getPriority() <= 3) {
                delegatableItems.push_back(commitment);
            }
        }
    }
    
    return delegatableItems;
}

vector<MentalCommitment*> LoadManagement::identifyDeferrableItems() {
    vector<MentalCommitment*> deferrableItems;
    vector<MentalCommitment*> commitments = user->getCognitiveLoad()->getCommitments();
    
    for (auto commitment : commitments) {
        if (commitment->getStatus() == "Active") {
            // Items with distant deadlines can be deferred
            if (commitment->getDaysUntilDeadline() > 30 && commitment->getPriority() <= 3) {
                deferrableItems.push_back(commitment);
            }
        }
    }
    
    return deferrableItems;
}

int LoadManagement::calculatePauseScore(MentalCommitment* commitment) {
    int score = 0;
    
    // Lower priority = higher pause score
    score += (5 - commitment->getPriority()) * 20;
    
    // Distant deadline = higher pause score
    int days = commitment->getDaysUntilDeadline();
    if (days > 60) score += 30;
    else if (days > 30) score += 20;
    else if (days > 14) score += 10;
    
    // Lower cognitive weight = easier to pause
    if (commitment->getCognitiveWeight() < 5.0) score += 15;
    
    return score;
}

int LoadManagement::calculateDelegationScore(MentalCommitment* commitment) {
    int score = 0;
    
    ActiveProject* project = dynamic_cast<ActiveProject*>(commitment);
    if (project != nullptr) {
        // Non-personal projects are more delegatable
        if (project->getProjectType() == "Professional") score += 40;
        else if (project->getProjectType() == "Academic") score += 30;
        
        // Lower completion = easier to delegate
        if (project->getCompletionPercentage() < 30) score += 20;
    }
    
    Responsibility* resp = dynamic_cast<Responsibility*>(commitment);
    if (resp != nullptr) {
        if (resp->getCategory() == "Work") score += 35;
        if (resp->getPriority() <= 3) score += 25;
    }
    
    return score;
}

int LoadManagement::calculateDeferScore(MentalCommitment* commitment) {
    int score = 0;
    
    // Distant deadline = more deferrable
    int days = commitment->getDaysUntilDeadline();
    if (days > 90) score += 50;
    else if (days > 60) score += 35;
    else if (days > 30) score += 20;
    
    // Lower priority = more deferrable
    score += (5 - commitment->getPriority()) * 15;
    
    // Learning goals are often deferrable
    LearningGoal* learning = dynamic_cast<LearningGoal*>(commitment);
    if (learning != nullptr && learning->getProgressPercentage() < 20) {
        score += 25;
    }
    
    return score;
}

vector<Recommendation> LoadManagement::generateRecommendations() {
    currentRecommendations.clear();
    
    double loadPercentage = user->getCurrentLoadPercentage();
    
    if (loadPercentage >= user->getDangerThreshold()) {
        // Emergency: need immediate action
        auto pauses = getPauseRecommendations();
        auto delegations = getDelegationSuggestions();
        currentRecommendations.insert(currentRecommendations.end(), pauses.begin(), pauses.end());
        currentRecommendations.insert(currentRecommendations.end(), delegations.begin(), delegations.end());
    } else if (loadPercentage >= user->getCriticalThreshold()) {
        // Critical: suggest various options
        auto pauses = getPauseRecommendations();
        auto deferrals = getDeferralSuggestions();
        auto prioritization = getPrioritizationAdvice();
        currentRecommendations.insert(currentRecommendations.end(), pauses.begin(), pauses.end());
        currentRecommendations.insert(currentRecommendations.end(), deferrals.begin(), deferrals.end());
        currentRecommendations.insert(currentRecommendations.end(), prioritization.begin(), prioritization.end());
    } else if (loadPercentage >= user->getWarningThreshold()) {
        // Warning: gentle suggestions
        auto deferrals = getDeferralSuggestions();
        auto prioritization = getPrioritizationAdvice();
        currentRecommendations.insert(currentRecommendations.end(), deferrals.begin(), deferrals.end());
        currentRecommendations.insert(currentRecommendations.end(), prioritization.begin(), prioritization.end());
    }
    
    // Sort by priority score
    sort(currentRecommendations.begin(), currentRecommendations.end(),
         [](const Recommendation& a, const Recommendation& b) {
             return a.priorityScore > b.priorityScore;
         });
    
    return currentRecommendations;
}

vector<Recommendation> LoadManagement::getPauseRecommendations() {
    vector<Recommendation> recommendations;
    vector<MentalCommitment*> lowPriority = identifyLowPriorityItems();
    
    for (auto commitment : lowPriority) {
        int score = calculatePauseScore(commitment);
        if (score >= 40) {
            Recommendation rec;
            rec.type = "Pause";
            rec.commitmentID = commitment->getCommitmentID();
            rec.commitmentTitle = commitment->getTitle();
            rec.reason = "Low priority with manageable deadline - safe to pause temporarily";
            rec.priorityScore = score;
            rec.actionSteps = "1. Document current progress\n"
                            "2. Set reminder for review date\n"
                            "3. Update status to 'Paused'\n"
                            "4. Inform stakeholders if needed";
            recommendations.push_back(rec);
        }
    }
    
    return recommendations;
}

vector<Recommendation> LoadManagement::getDelegationSuggestions() {
    vector<Recommendation> recommendations;
    vector<MentalCommitment*> delegatable = identifyDelegatableItems();
    
    for (auto commitment : delegatable) {
        int score = calculateDelegationScore(commitment);
        if (score >= 50) {
            Recommendation rec;
            rec.type = "Delegate";
            rec.commitmentID = commitment->getCommitmentID();
            rec.commitmentTitle = commitment->getTitle();
            rec.reason = "Suitable for delegation - can be handled by team member";
            rec.priorityScore = score;
            rec.actionSteps = "1. Identify suitable delegate\n"
                            "2. Brief them on requirements\n"
                            "3. Transfer resources and access\n"
                            "4. Schedule follow-up check-in";
            recommendations.push_back(rec);
        }
    }
    
    return recommendations;
}

vector<Recommendation> LoadManagement::getDeferralSuggestions() {
    vector<Recommendation> recommendations;
    vector<MentalCommitment*> deferrable = identifyDeferrableItems();
    
    for (auto commitment : deferrable) {
        int score = calculateDeferScore(commitment);
        if (score >= 45) {
            Recommendation rec;
            rec.type = "Defer";
            rec.commitmentID = commitment->getCommitmentID();
            rec.commitmentTitle = commitment->getTitle();
            rec.reason = "Distant deadline allows postponement without risk";
            rec.priorityScore = score;
            rec.actionSteps = "1. Set new start date\n"
                            "2. Update deadline if needed\n"
                            "3. Add to future calendar\n"
                            "4. Remove from active focus";
            recommendations.push_back(rec);
        }
    }
    
    return recommendations;
}

vector<Recommendation> LoadManagement::getPrioritizationAdvice() {
    vector<Recommendation> recommendations;
    vector<MentalCommitment*> commitments = user->getCognitiveLoad()->getCommitments();
    
    // Find high-priority items with approaching deadlines
    for (auto commitment : commitments) {
        if (commitment->getStatus() == "Active" && 
            commitment->getPriority() >= 4 && 
            commitment->getDaysUntilDeadline() <= 14) {
            
            Recommendation rec;
            rec.type = "Prioritize";
            rec.commitmentID = commitment->getCommitmentID();
            rec.commitmentTitle = commitment->getTitle();
            rec.reason = "High priority with approaching deadline - needs focus";
            rec.priorityScore = commitment->getPriority() * 20 + (14 - commitment->getDaysUntilDeadline()) * 5;
            rec.actionSteps = "1. Block dedicated time daily\n"
                            "2. Minimize distractions\n"
                            "3. Break into smaller tasks\n"
                            "4. Track progress daily";
            recommendations.push_back(rec);
        }
    }
    
    return recommendations;
}

UnloadingStrategy LoadManagement::createUnloadingStrategy() {
    double loadPercentage = user->getCurrentLoadPercentage();
    
    if (loadPercentage >= user->getDangerThreshold()) {
        return createEmergencyStrategy();
    } else if (loadPercentage >= user->getCriticalThreshold()) {
        return createGradualStrategy();
    } else {
        return createOptimizationStrategy();
    }
}

UnloadingStrategy LoadManagement::createEmergencyStrategy() {
    UnloadingStrategy strategy;
    strategy.strategyName = "🚨 EMERGENCY UNLOADING";
    strategy.estimatedDays = 3;
    strategy.description = "Immediate action required to prevent burnout";
    
    auto recommendations = generateRecommendations();
    
    // Take top 5 most impactful recommendations
    for (size_t i = 0; i < min(recommendations.size(), size_t(5)); i++) {
        strategy.recommendations.push_back(recommendations[i]);
    }
    
    strategy.expectedLoadReduction = 25.0;  // Aggressive reduction target
    
    return strategy;
}

UnloadingStrategy LoadManagement::createGradualStrategy() {
    UnloadingStrategy strategy;
    strategy.strategyName = "📉 GRADUAL REDUCTION";
    strategy.estimatedDays = 7;
    strategy.description = "Steady reduction over one week";
    
    auto recommendations = generateRecommendations();
    
    // Take top 7 recommendations
    for (size_t i = 0; i < min(recommendations.size(), size_t(7)); i++) {
        strategy.recommendations.push_back(recommendations[i]);
    }
    
    strategy.expectedLoadReduction = 15.0;
    
    return strategy;
}

UnloadingStrategy LoadManagement::createOptimizationStrategy() {
    UnloadingStrategy strategy;
    strategy.strategyName = "⚡ OPTIMIZATION";
    strategy.estimatedDays = 14;
    strategy.description = "Fine-tune workload distribution";
    
    auto prioritization = getPrioritizationAdvice();
    auto deferrals = getDeferralSuggestions();
    
    strategy.recommendations.insert(strategy.recommendations.end(), 
                                   prioritization.begin(), prioritization.end());
    strategy.recommendations.insert(strategy.recommendations.end(), 
                                   deferrals.begin(), deferrals.end());
    
    strategy.expectedLoadReduction = 10.0;
    
    return strategy;
}

void LoadManagement::optimizeWorkload() {
    cout << "\n🔧 OPTIMIZING WORKLOAD...\n\n";
    
    auto categories = categorizeByUrgency();
    
    cout << "📊 Workload Distribution:\n\n";
    
    cout << "🔴 URGENT (< 7 days):\n";
    for (auto commitment : categories["Urgent"]) {
        cout << "   • " << commitment->getTitle() << " (Priority: " 
             << commitment->getPriority() << ")\n";
    }
    
    cout << "\n🟡 SOON (7-14 days):\n";
    for (auto commitment : categories["Soon"]) {
        cout << "   • " << commitment->getTitle() << " (Priority: " 
             << commitment->getPriority() << ")\n";
    }
    
    cout << "\n🟢 LATER (> 14 days):\n";
    for (auto commitment : categories["Later"]) {
        cout << "   • " << commitment->getTitle() << " (Priority: " 
             << commitment->getPriority() << ")\n";
    }
    
    cout << "\n💡 Optimization Suggestions:\n";
    cout << "   • Focus on " << categories["Urgent"].size() << " urgent items\n";
    cout << "   • Schedule " << categories["Soon"].size() << " upcoming tasks\n";
    cout << "   • Consider deferring some of " << categories["Later"].size() << " later items\n";
}

vector<string> LoadManagement::suggestTaskReordering() {
    vector<string> suggestions;
    auto categories = categorizeByUrgency();
    
    suggestions.push_back("Focus on urgent, high-priority items first");
    suggestions.push_back("Schedule 'Soon' tasks for next week");
    suggestions.push_back("Review 'Later' tasks - some may be deferrable");
    suggestions.push_back("Batch similar tasks together for efficiency");
    suggestions.push_back("Protect time for high-cognitive-load activities");
    
    return suggestions;
}

map<string, vector<MentalCommitment*>> LoadManagement::categorizeByUrgency() {
    map<string, vector<MentalCommitment*>> categories;
    vector<MentalCommitment*> commitments = user->getCognitiveLoad()->getCommitments();
    
    for (auto commitment : commitments) {
        if (commitment->getStatus() == "Active") {
            int days = commitment->getDaysUntilDeadline();
            
            if (days < 7) {
                categories["Urgent"].push_back(commitment);
            } else if (days <= 14) {
                categories["Soon"].push_back(commitment);
            } else {
                categories["Later"].push_back(commitment);
            }
        }
    }
    
    return categories;
}

vector<string> LoadManagement::suggestRecoveryActivities() {
    vector<string> activities;
    double loadPercentage = user->getCurrentLoadPercentage();
    
    if (loadPercentage >= user->getDangerThreshold()) {
        activities.push_back("🛌 Take immediate rest - minimum 2 hours");
        activities.push_back("🧘 Deep meditation or breathing exercises");
        activities.push_back("🚶 Long walk in nature");
        activities.push_back("😴 Ensure full night's sleep (8+ hours)");
        activities.push_back("📵 Digital detox for remainder of day");
    } else if (loadPercentage >= user->getCriticalThreshold()) {
        activities.push_back("☕ Take regular breaks every hour");
        activities.push_back("🏃 Light exercise - 30 minutes");
        activities.push_back("📖 Leisurely reading");
        activities.push_back("🎵 Listen to relaxing music");
        activities.push_back("👥 Social time with friends/family");
    } else {
        activities.push_back("🎯 Maintain current healthy habits");
        activities.push_back("🏋️ Regular exercise routine");
        activities.push_back("😊 Enjoy hobbies and interests");
        activities.push_back("🌟 Plan enjoyable weekend activities");
    }
    
    return activities;
}

int LoadManagement::calculateOptimalRecoveryDuration() {
    double loadPercentage = user->getCurrentLoadPercentage();
    
    if (loadPercentage >= user->getDangerThreshold()) {
        return 24;  // Full day
    } else if (loadPercentage >= user->getCriticalThreshold()) {
        return 4;   // Half day
    } else if (loadPercentage >= user->getWarningThreshold()) {
        return 2;   // Few hours
    }
    
    return 1;  // Just a break
}

void LoadManagement::displayRecommendations() const {
    if (currentRecommendations.empty()) {
        cout << "\n✅ No specific recommendations - your load is well-managed!\n";
        return;
    }
    
    cout << "\n╔════════════════════════════════════════════════════════╗\n";
    cout << "║              LOAD MANAGEMENT RECOMMENDATIONS          ║\n";
    cout << "╚════════════════════════════════════════════════════════╝\n";
    
    for (size_t i = 0; i < currentRecommendations.size(); i++) {
        const auto& rec = currentRecommendations[i];
        
        cout << "\n" << (i + 1) << ". ";
        if (rec.type == "Pause") cout << "⏸️  PAUSE";
        else if (rec.type == "Delegate") cout << "👥 DELEGATE";
        else if (rec.type == "Defer") cout << "📅 DEFER";
        else if (rec.type == "Prioritize") cout << "⭐ PRIORITIZE";
        
        cout << " - " << rec.commitmentTitle << "\n";
        cout << "   Priority Score: " << rec.priorityScore << "\n";
        cout << "   Reason: " << rec.reason << "\n";
        cout << "   Action Steps:\n";
        cout << "   " << rec.actionSteps << "\n";
    }
}

void LoadManagement::displayStrategy(const UnloadingStrategy& strategy) const {
    cout << "\n╔════════════════════════════════════════════════════════╗\n";
    cout << "║                 UNLOADING STRATEGY                    ║\n";
    cout << "╚════════════════════════════════════════════════════════╝\n";
    
    cout << "\n" << strategy.strategyName << "\n";
    cout << "📝 " << strategy.description << "\n";
    cout << "⏱️  Timeline: " << strategy.estimatedDays << " days\n";
    cout << "📉 Expected Load Reduction: " << strategy.expectedLoadReduction << "%\n";
    
    cout << "\n📋 Action Plan (" << strategy.recommendations.size() << " steps):\n";
    
    for (size_t i = 0; i < strategy.recommendations.size(); i++) {
        const auto& rec = strategy.recommendations[i];
        cout << "\nStep " << (i + 1) << ": " << rec.type << " - " << rec.commitmentTitle << "\n";
        cout << "   " << rec.reason << "\n";
    }
}

bool LoadManagement::applyRecommendation(int recommendationIndex) {
    if (recommendationIndex < 0 || recommendationIndex >= static_cast<int>(currentRecommendations.size())) {
        return false;
    }
    
    const auto& rec = currentRecommendations[recommendationIndex];
    
    if (rec.type == "Pause") {
        user->updateCommitmentStatus(rec.commitmentID, "Paused");
        cout << "✅ Paused: " << rec.commitmentTitle << "\n";
    } else if (rec.type == "Defer") {
        user->updateCommitmentStatus(rec.commitmentID, "Deferred");
        cout << "✅ Deferred: " << rec.commitmentTitle << "\n";
    }
    
    return true;
}

void LoadManagement::implementStrategy(const UnloadingStrategy& strategy) {
    cout << "\n🚀 Implementing Strategy: " << strategy.strategyName << "\n\n";
    
    for (const auto& rec : strategy.recommendations) {
        cout << "   • " << rec.type << ": " << rec.commitmentTitle << "\n";
    }
    
    cout << "\n✅ Strategy implementation guide displayed.\n";
    cout << "💡 Follow the action steps for each recommendation.\n";
}
