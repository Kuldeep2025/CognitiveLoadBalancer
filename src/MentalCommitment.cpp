#include "../include/MentalCommitment.h"
#include <iostream>
#include <cmath>

using namespace std;

// ==================== MentalCommitment Base Class ====================

MentalCommitment::MentalCommitment(int id, string title, string desc, double weight, 
                                   int priority, time_t deadline)
    : commitmentID(id), title(title), description(desc), cognitiveWeight(weight),
      priority(priority), deadline(deadline), status("Active") {
    createdAt = time(nullptr);
}

void MentalCommitment::displayDetails() const {
    cout << "\n┌─────────────────────────────────────────────────┐\n";
    cout << "│ ID: " << commitmentID << " - " << title << "\n";
    cout << "├─────────────────────────────────────────────────┤\n";
    cout << "│ Description: " << description << "\n";
    cout << "│ Cognitive Weight: " << cognitiveWeight << "/10\n";
    cout << "│ Priority: " << priority << "/5\n";
    cout << "│ Status: " << status << "\n";
    cout << "│ Days until deadline: " << getDaysUntilDeadline() << "\n";
    cout << "└─────────────────────────────────────────────────┘\n";
}

void MentalCommitment::setPriority(int p) {
    if (p >= 1 && p <= 5) {
        priority = p;
    }
}

void MentalCommitment::setStatus(string s) {
    status = s;
}

void MentalCommitment::setCognitiveWeight(double w) {
    if (w >= 1.0 && w <= 10.0) {
        cognitiveWeight = w;
    }
}

void MentalCommitment::setDeadline(time_t d) {
    deadline = d;
}

int MentalCommitment::getDaysUntilDeadline() const {
    time_t now = time(nullptr);
    double seconds = difftime(deadline, now);
    return static_cast<int>(seconds / (60 * 60 * 24));
}

double MentalCommitment::getDeadlinePressure() const {
    int days = getDaysUntilDeadline();
    
    if (days < 0) return 2.0;  // Past deadline - maximum pressure
    if (days == 0) return 1.8;
    if (days <= 3) return 1.5;
    if (days <= 7) return 1.3;
    if (days <= 14) return 1.1;
    
    return 1.0;  // No additional pressure
}

// ==================== ActiveProject Class ====================

ActiveProject::ActiveProject(int id, string title, string desc, double weight, 
                             int priority, time_t deadline, string type, int teamSize)
    : MentalCommitment(id, title, desc, weight, priority, deadline),
      completionPercentage(0), projectType(type), teamSize(teamSize) {}

double ActiveProject::calculateWeight() const {
    double baseWeight = cognitiveWeight;
    double priorityMultiplier = 1.0 + (priority * 0.1);
    double deadlinePressure = getDeadlinePressure();
    double completionFactor = 1.0 + ((100 - completionPercentage) / 100.0) * 0.5;
    
    // Team projects have slightly lower individual cognitive load
    double teamFactor = (teamSize > 1) ? 0.9 : 1.0;
    
    double finalWeight = baseWeight * priorityMultiplier * deadlinePressure * 
                        completionFactor * teamFactor;
    
    return finalWeight;
}

void ActiveProject::displayDetails() const {
    cout << "\n┌─────────────────────────────────────────────────┐\n";
    cout << "│ 📊 PROJECT: " << title << "\n";
    cout << "├─────────────────────────────────────────────────┤\n";
    cout << "│ ID: " << commitmentID << "\n";
    cout << "│ Description: " << description << "\n";
    cout << "│ Type: " << projectType << "\n";
    cout << "│ Team Size: " << teamSize << "\n";
    cout << "│ Completion: " << completionPercentage << "%\n";
    cout << "│ Cognitive Weight: " << cognitiveWeight << "/10\n";
    cout << "│ Priority: " << priority << "/5\n";
    cout << "│ Status: " << status << "\n";
    cout << "│ Days until deadline: " << getDaysUntilDeadline() << "\n";
    cout << "│ Calculated Load: " << calculateWeight() << "\n";
    cout << "└─────────────────────────────────────────────────┘\n";
}

void ActiveProject::updateProgress(int percentage) {
    if (percentage >= 0 && percentage <= 100) {
        completionPercentage = percentage;
        if (percentage == 100) {
            status = "Completed";
        }
    }
}

// ==================== LearningGoal Class ====================

LearningGoal::LearningGoal(int id, string title, string desc, double weight, 
                           int priority, time_t deadline, string subject, 
                           int hoursPerWeek, int totalHours, string difficulty)
    : MentalCommitment(id, title, desc, weight, priority, deadline),
      subject(subject), hoursPerWeek(hoursPerWeek), 
      totalHoursRequired(totalHours), hoursCompleted(0), difficulty(difficulty) {}

double LearningGoal::calculateWeight() const {
    double baseWeight = cognitiveWeight;
    double priorityMultiplier = 1.0 + (priority * 0.1);
    double deadlinePressure = getDeadlinePressure();
    
    // Difficulty multiplier
    double difficultyMultiplier = 1.0;
    if (difficulty == "Advanced") difficultyMultiplier = 1.4;
    else if (difficulty == "Intermediate") difficultyMultiplier = 1.2;
    else difficultyMultiplier = 1.0;  // Beginner
    
    // Progress factor - more pressure as deadline approaches with less progress
    double progressPercentage = getProgressPercentage();
    double progressFactor = 1.0 + ((100 - progressPercentage) / 100.0) * 0.3;
    
    double finalWeight = baseWeight * priorityMultiplier * deadlinePressure * 
                        difficultyMultiplier * progressFactor;
    
    return finalWeight;
}

void LearningGoal::displayDetails() const {
    cout << "\n┌─────────────────────────────────────────────────┐\n";
    cout << "│ 📚 LEARNING GOAL: " << title << "\n";
    cout << "├─────────────────────────────────────────────────┤\n";
    cout << "│ ID: " << commitmentID << "\n";
    cout << "│ Description: " << description << "\n";
    cout << "│ Subject: " << subject << "\n";
    cout << "│ Difficulty: " << difficulty << "\n";
    cout << "│ Hours per week: " << hoursPerWeek << "\n";
    cout << "│ Progress: " << hoursCompleted << "/" << totalHoursRequired << " hours\n";
    cout << "│ Completion: " << getProgressPercentage() << "%\n";
    cout << "│ Cognitive Weight: " << cognitiveWeight << "/10\n";
    cout << "│ Priority: " << priority << "/5\n";
    cout << "│ Status: " << status << "\n";
    cout << "│ Days until deadline: " << getDaysUntilDeadline() << "\n";
    cout << "│ Calculated Load: " << calculateWeight() << "\n";
    cout << "└─────────────────────────────────────────────────┘\n";
}

void LearningGoal::logHours(int hours) {
    hoursCompleted += hours;
    if (hoursCompleted >= totalHoursRequired) {
        hoursCompleted = totalHoursRequired;
        status = "Completed";
    }
}

int LearningGoal::getProgressPercentage() const {
    if (totalHoursRequired == 0) return 0;
    return (hoursCompleted * 100) / totalHoursRequired;
}

// ==================== Responsibility Class ====================

Responsibility::Responsibility(int id, string title, string desc, double weight, 
                               int priority, time_t deadline, string category, 
                               bool recurring, string freq, int stress)
    : MentalCommitment(id, title, desc, weight, priority, deadline),
      category(category), isRecurring(recurring), frequency(freq), stressLevel(stress) {}

double Responsibility::calculateWeight() const {
    double baseWeight = cognitiveWeight;
    double priorityMultiplier = 1.0 + (priority * 0.1);
    double deadlinePressure = getDeadlinePressure();
    
    // Stress level significantly impacts cognitive load
    double stressMultiplier = 1.0 + (stressLevel * 0.08);
    
    // Recurring responsibilities have constant mental presence
    double recurringMultiplier = isRecurring ? 1.25 : 1.0;
    
    double finalWeight = baseWeight * priorityMultiplier * deadlinePressure * 
                        stressMultiplier * recurringMultiplier;
    
    return finalWeight;
}

void Responsibility::displayDetails() const {
    cout << "\n┌─────────────────────────────────────────────────┐\n";
    cout << "│ 📋 RESPONSIBILITY: " << title << "\n";
    cout << "├─────────────────────────────────────────────────┤\n";
    cout << "│ ID: " << commitmentID << "\n";
    cout << "│ Description: " << description << "\n";
    cout << "│ Category: " << category << "\n";
    cout << "│ Recurring: " << (isRecurring ? "Yes" : "No");
    if (isRecurring) cout << " (" << frequency << ")";
    cout << "\n";
    cout << "│ Stress Level: " << stressLevel << "/10\n";
    cout << "│ Cognitive Weight: " << cognitiveWeight << "/10\n";
    cout << "│ Priority: " << priority << "/5\n";
    cout << "│ Status: " << status << "\n";
    cout << "│ Days until deadline: " << getDaysUntilDeadline() << "\n";
    cout << "│ Calculated Load: " << calculateWeight() << "\n";
    cout << "└─────────────────────────────────────────────────┘\n";
}

void Responsibility::setStressLevel(int level) {
    if (level >= 1 && level <= 10) {
        stressLevel = level;
    }
}

// ==================== BackgroundWorry Class ====================

BackgroundWorry::BackgroundWorry(int id, string title, string desc, double weight, 
                                 int priority, string type, int intensity)
    : MentalCommitment(id, title, desc, weight, priority, time(nullptr) + (365 * 24 * 60 * 60)),
      worryType(type), intensityLevel(intensity), isResolved(false), 
      copingStrategy("None") {}

double BackgroundWorry::calculateWeight() const {
    if (isResolved) return 0.0;
    
    double baseWeight = cognitiveWeight;
    double priorityMultiplier = 1.0 + (priority * 0.1);
    
    // Intensity has major impact on cognitive load for worries
    double intensityMultiplier = 1.0 + (intensityLevel * 0.15);
    
    // Having a coping strategy reduces load
    double copingFactor = (copingStrategy != "None") ? 0.8 : 1.0;
    
    // Worries tend to have higher emotional load multiplier
    double emotionalMultiplier = 1.4;
    
    double finalWeight = baseWeight * priorityMultiplier * intensityMultiplier * 
                        copingFactor * emotionalMultiplier;
    
    return finalWeight;
}

void BackgroundWorry::displayDetails() const {
    cout << "\n┌─────────────────────────────────────────────────┐\n";
    cout << "│ 😰 WORRY: " << title << "\n";
    cout << "├─────────────────────────────────────────────────┤\n";
    cout << "│ ID: " << commitmentID << "\n";
    cout << "│ Description: " << description << "\n";
    cout << "│ Type: " << worryType << "\n";
    cout << "│ Intensity: " << intensityLevel << "/10\n";
    cout << "│ Resolved: " << (isResolved ? "Yes" : "No") << "\n";
    cout << "│ Coping Strategy: " << copingStrategy << "\n";
    cout << "│ Cognitive Weight: " << cognitiveWeight << "/10\n";
    cout << "│ Priority: " << priority << "/5\n";
    cout << "│ Status: " << status << "\n";
    cout << "│ Calculated Load: " << calculateWeight() << "\n";
    cout << "└─────────────────────────────────────────────────┘\n";
}

void BackgroundWorry::resolve() {
    isResolved = true;
    status = "Resolved";
}

void BackgroundWorry::setCopingStrategy(string strategy) {
    copingStrategy = strategy;
}
