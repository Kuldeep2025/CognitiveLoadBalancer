#ifndef MENTAL_COMMITMENT_H
#define MENTAL_COMMITMENT_H

#include <string>
#include <ctime>

using namespace std;

// Abstract Base Class for all mental commitments
class MentalCommitment {
protected:
    int commitmentID;
    string title;
    string description;
    double cognitiveWeight;  // 1-10 scale
    int priority;            // 1-5 scale (5 = highest)
    time_t deadline;
    string status;           // "Active", "Paused", "Completed", "Cancelled"
    time_t createdAt;

public:
    // Constructor
    MentalCommitment(int id, string title, string desc, double weight, int priority, time_t deadline);
    
    // Virtual destructor
    virtual ~MentalCommitment() {}
    
    // Pure virtual function - makes this class abstract
    virtual double calculateWeight() const = 0;
    
    // Virtual function for displaying commitment details
    virtual void displayDetails() const;
    
    // Getters
    int getCommitmentID() const { return commitmentID; }
    string getTitle() const { return title; }
    string getDescription() const { return description; }
    double getCognitiveWeight() const { return cognitiveWeight; }
    int getPriority() const { return priority; }
    time_t getDeadline() const { return deadline; }
    string getStatus() const { return status; }
    time_t getCreatedAt() const { return createdAt; }
    
    // Setters
    void setPriority(int p);
    void setStatus(string s);
    void setCognitiveWeight(double w);
    void setDeadline(time_t d);
    
    // Utility methods
    int getDaysUntilDeadline() const;
    double getDeadlinePressure() const;
};

// Derived Class: ActiveProject
class ActiveProject : public MentalCommitment {
private:
    int completionPercentage;
    string projectType;  // "Personal", "Academic", "Professional"
    int teamSize;

public:
    ActiveProject(int id, string title, string desc, double weight, int priority, 
                  time_t deadline, string type, int teamSize);
    
    double calculateWeight() const override;
    void displayDetails() const override;
    
    void updateProgress(int percentage);
    int getCompletionPercentage() const { return completionPercentage; }
    string getProjectType() const { return projectType; }
};

// Derived Class: LearningGoal
class LearningGoal : public MentalCommitment {
private:
    string subject;
    int hoursPerWeek;
    int totalHoursRequired;
    int hoursCompleted;
    string difficulty;  // "Beginner", "Intermediate", "Advanced"

public:
    LearningGoal(int id, string title, string desc, double weight, int priority,
                 time_t deadline, string subject, int hoursPerWeek, int totalHours, string difficulty);
    
    double calculateWeight() const override;
    void displayDetails() const override;
    
    void logHours(int hours);
    int getProgressPercentage() const;
    string getSubject() const { return subject; }
};

// Derived Class: Responsibility
class Responsibility : public MentalCommitment {
private:
    string category;  // "Family", "Work", "Social", "Health", "Financial"
    bool isRecurring;
    string frequency;  // "Daily", "Weekly", "Monthly"
    int stressLevel;   // 1-10 scale

public:
    Responsibility(int id, string title, string desc, double weight, int priority,
                   time_t deadline, string category, bool recurring, string freq, int stress);
    
    double calculateWeight() const override;
    void displayDetails() const override;
    
    string getCategory() const { return category; }
    int getStressLevel() const { return stressLevel; }
    void setStressLevel(int level);
};

// Derived Class: BackgroundWorry
class BackgroundWorry : public MentalCommitment {
private:
    string worryType;     // "Financial", "Health", "Relationship", "Career", "Other"
    int intensityLevel;   // 1-10 scale
    bool isResolved;
    string copingStrategy;

public:
    BackgroundWorry(int id, string title, string desc, double weight, int priority,
                    string type, int intensity);
    
    double calculateWeight() const override;
    void displayDetails() const override;
    
    void resolve();
    void setCopingStrategy(string strategy);
    int getIntensityLevel() const { return intensityLevel; }
};

#endif
