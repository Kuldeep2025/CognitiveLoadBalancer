#include <iostream>
#include <iomanip>
#include <ctime>
#include "../include/MentalCommitment.h"
#include "../include/CognitiveLoad.h"
#include "../include/User.h"
#include "../include/LoadManagement.h"
#include "../include/Utils.h"

using namespace std;
using namespace Utils;

// Global user instance
User* currentUser = nullptr;
LoadManagement* loadManager = nullptr;
int nextCommitmentID = 1;

// Function prototypes
void displayWelcome();
void displayMainMenu();
void handleAddCommitment();
void handleViewCommitments();
void handleViewLoadStatus();
void handleGetRecommendations();
void handleManageCommitments();
void handleViewProfile();
void handleViewHistory();
void handleRecovery();
void setupDemoData();
void cleanupAndExit();

// Commitment type menu handlers
void addProject();
void addLearningGoal();
void addResponsibility();
void addWorry();

int main() {
    displayWelcome();
    
    // User setup
    printInfo("Let's create your profile!");
    cin.ignore();
    string userName = getStringInput("\nEnter your name: ");
    double capacity = getDoubleInput("Enter your cognitive capacity (default 100): ", 50, 200);
    
    currentUser = new User("USER001", userName, capacity);
    loadManager = new LoadManagement(currentUser);
    
    printSuccess("Profile created successfully!");
    
    // Ask if user wants demo data
    if (getYesNoInput("\nWould you like to load demo data?")) {
        setupDemoData();
        printSuccess("Demo data loaded!");
    }
    
    // Main program loop
    bool running = true;
    while (running) {
        displayMainMenu();
        int choice = getMenuChoice(0, 9);
        
        cout << "\n";
        
        switch (choice) {
            case 1:
                handleAddCommitment();
                break;
            case 2:
                handleViewCommitments();
                break;
            case 3:
                handleViewLoadStatus();
                break;
            case 4:
                handleGetRecommendations();
                break;
            case 5:
                handleManageCommitments();
                break;
            case 6:
                handleViewProfile();
                break;
            case 7:
                handleViewHistory();
                break;
            case 8:
                handleRecovery();
                break;
            case 9:
                currentUser->displayProfile();
                currentUser->displayLoadSummary();
                break;
            case 0:
                running = false;
                cleanupAndExit();
                break;
        }
        
        if (running) {
            cout << "\nPress Enter to continue...";
            cin.get();
        }
    }
    
    return 0;
}

void displayWelcome() {
    cout << "\n";
    cout << "╔══════════════════════════════════════════════════════════════╗\n";
    cout << "║                                                              ║\n";
    cout << "║        🧠 COGNITIVE LOAD BALANCER 🎯                        ║\n";
    cout << "║                                                              ║\n";
    cout << "║        Manage Your Mental Capacity Intelligently            ║\n";
    cout << "║                                                              ║\n";
    cout << "╚══════════════════════════════════════════════════════════════╝\n";
    cout << "\n";
    cout << "  Track • Analyze • Optimize • Prevent Burnout\n";
    cout << "\n";
}

void displayMainMenu() {
    cout << "\n";
    printSeparator('=', 60);
    cout << BOLD << "                    MAIN MENU" << RESET << "\n";
    printSeparator('=', 60);
    
    if (currentUser != nullptr) {
        double loadPercentage = currentUser->getCurrentLoadPercentage();
        cout << "\n👤 User: " << currentUser->getName() << "\n";
        cout << "📊 Current Load: " << getLoadStatusEmoji(loadPercentage) << " ";
        cout << fixed << setprecision(1) << loadPercentage << "% ";
        displayProgressBar(loadPercentage, 25);
        cout << "\n";
        cout << "🎯 Status: " << currentUser->getLoadStatus() << "\n";
    }
    
    cout << "\n";
    cout << "1. ➕ Add Mental Commitment\n";
    cout << "2. 📋 View All Commitments\n";
    cout << "3. 📊 View Load Status & Analysis\n";
    cout << "4. 💡 Get Recommendations\n";
    cout << "5. ⚙️  Manage Commitments\n";
    cout << "6. 👤 View Profile\n";
    cout << "7. 📈 View History & Trends\n";
    cout << "8. 💆 Recovery & Unloading\n";
    cout << "9. 📑 Full Dashboard\n";
    cout << "0. 🚪 Exit\n";
}

void handleAddCommitment() {
    printHeader("ADD MENTAL COMMITMENT");
    
    cout << "Select commitment type:\n\n";
    cout << "1. 📊 Active Project\n";
    cout << "2. 📚 Learning Goal\n";
    cout << "3. 📋 Responsibility\n";
    cout << "4. 😰 Background Worry\n";
    cout << "0. ⬅️  Back\n";
    
    int choice = getMenuChoice(0, 4);
    
    if (choice == 0) return;
    
    cout << "\n";
    
    switch (choice) {
        case 1:
            addProject();
            break;
        case 2:
            addLearningGoal();
            break;
        case 3:
            addResponsibility();
            break;
        case 4:
            addWorry();
            break;
    }
}

void addProject() {
    printInfo("Creating new project...");
    
    cin.ignore();
    string title = getStringInput("Project title: ");
    string desc = getStringInput("Description: ");
    double weight = getDoubleInput("Cognitive weight (1-10): ", 1.0, 10.0);
    int priority = getIntInput("Priority (1-5): ", 1, 5);
    
    cout << "Deadline (YYYY-MM-DD): ";
    string deadlineStr;
    getline(cin, deadlineStr);
    time_t deadline = stringToTime(deadlineStr);
    
    cout << "\nProject type:\n";
    cout << "1. Personal\n";
    cout << "2. Academic\n";
    cout << "3. Professional\n";
    int typeChoice = getIntInput("Choice: ", 1, 3);
    
    string type;
    switch (typeChoice) {
        case 1: type = "Personal"; break;
        case 2: type = "Academic"; break;
        case 3: type = "Professional"; break;
    }
    
    int teamSize = getIntInput("Team size (1 = solo): ", 1, 20);
    
    ActiveProject* project = new ActiveProject(nextCommitmentID++, title, desc, 
                                               weight, priority, deadline, type, teamSize);
    currentUser->addCommitment(project);
    
    printSuccess("Project added successfully!");
}

void addLearningGoal() {
    printInfo("Creating new learning goal...");
    
    cin.ignore();
    string title = getStringInput("Learning goal title: ");
    string desc = getStringInput("Description: ");
    double weight = getDoubleInput("Cognitive weight (1-10): ", 1.0, 10.0);
    int priority = getIntInput("Priority (1-5): ", 1, 5);
    
    cout << "Deadline (YYYY-MM-DD): ";
    string deadlineStr;
    getline(cin, deadlineStr);
    time_t deadline = stringToTime(deadlineStr);
    
    string subject = getStringInput("Subject: ");
    int hoursPerWeek = getIntInput("Hours per week: ", 1, 40);
    int totalHours = getIntInput("Total hours required: ", 1, 1000);
    
    cout << "\nDifficulty:\n";
    cout << "1. Beginner\n";
    cout << "2. Intermediate\n";
    cout << "3. Advanced\n";
    int diffChoice = getIntInput("Choice: ", 1, 3);
    
    string difficulty;
    switch (diffChoice) {
        case 1: difficulty = "Beginner"; break;
        case 2: difficulty = "Intermediate"; break;
        case 3: difficulty = "Advanced"; break;
    }
    
    LearningGoal* learning = new LearningGoal(nextCommitmentID++, title, desc, 
                                              weight, priority, deadline, subject, 
                                              hoursPerWeek, totalHours, difficulty);
    currentUser->addCommitment(learning);
    
    printSuccess("Learning goal added successfully!");
}

void addResponsibility() {
    printInfo("Creating new responsibility...");
    
    cin.ignore();
    string title = getStringInput("Responsibility title: ");
    string desc = getStringInput("Description: ");
    double weight = getDoubleInput("Cognitive weight (1-10): ", 1.0, 10.0);
    int priority = getIntInput("Priority (1-5): ", 1, 5);
    
    cout << "Deadline (YYYY-MM-DD): ";
    string deadlineStr;
    getline(cin, deadlineStr);
    time_t deadline = stringToTime(deadlineStr);
    
    cout << "\nCategory:\n";
    cout << "1. Family\n";
    cout << "2. Work\n";
    cout << "3. Social\n";
    cout << "4. Health\n";
    cout << "5. Financial\n";
    int catChoice = getIntInput("Choice: ", 1, 5);
    
    string category;
    switch (catChoice) {
        case 1: category = "Family"; break;
        case 2: category = "Work"; break;
        case 3: category = "Social"; break;
        case 4: category = "Health"; break;
        case 5: category = "Financial"; break;
    }
    
    bool recurring = getYesNoInput("Is this recurring?");
    string frequency = "";
    
    if (recurring) {
        cout << "\nFrequency:\n";
        cout << "1. Daily\n";
        cout << "2. Weekly\n";
        cout << "3. Monthly\n";
        int freqChoice = getIntInput("Choice: ", 1, 3);
        
        switch (freqChoice) {
            case 1: frequency = "Daily"; break;
            case 2: frequency = "Weekly"; break;
            case 3: frequency = "Monthly"; break;
        }
    }
    
    int stress = getIntInput("Stress level (1-10): ", 1, 10);
    
    Responsibility* resp = new Responsibility(nextCommitmentID++, title, desc, 
                                             weight, priority, deadline, category, 
                                             recurring, frequency, stress);
    currentUser->addCommitment(resp);
    
    printSuccess("Responsibility added successfully!");
}

void addWorry() {
    printInfo("Creating new worry entry...");
    
    cin.ignore();
    string title = getStringInput("Worry title: ");
    string desc = getStringInput("Description: ");
    double weight = getDoubleInput("Cognitive weight (1-10): ", 1.0, 10.0);
    int priority = getIntInput("Priority (1-5): ", 1, 5);
    
    cout << "\nWorry type:\n";
    cout << "1. Financial\n";
    cout << "2. Health\n";
    cout << "3. Relationship\n";
    cout << "4. Career\n";
    cout << "5. Other\n";
    int typeChoice = getIntInput("Choice: ", 1, 5);
    
    string type;
    switch (typeChoice) {
        case 1: type = "Financial"; break;
        case 2: type = "Health"; break;
        case 3: type = "Relationship"; break;
        case 4: type = "Career"; break;
        case 5: type = "Other"; break;
    }
    
    int intensity = getIntInput("Intensity level (1-10): ", 1, 10);
    
    BackgroundWorry* worry = new BackgroundWorry(nextCommitmentID++, title, desc, 
                                                 weight, priority, type, intensity);
    currentUser->addCommitment(worry);
    
    printSuccess("Worry added successfully!");
}

void handleViewCommitments() {
    printHeader("ALL MENTAL COMMITMENTS");
    currentUser->getCognitiveLoad()->displayAllCommitments();
}

void handleViewLoadStatus() {
    printHeader("COGNITIVE LOAD STATUS");
    currentUser->displayLoadSummary();
    
    cout << "\n📊 Detailed Analysis:\n";
    LoadBreakdown breakdown = currentUser->getCognitiveLoad()->analyzeLoadDistribution();
    
    cout << "\nLoad Distribution:\n";
    cout << "  Working Memory: ";
    displayProgressBar((breakdown.workingMemoryLoad / breakdown.totalLoad) * 100, 20);
    cout << "\n  Long-term: ";
    displayProgressBar((breakdown.longTermLoad / breakdown.totalLoad) * 100, 20);
    cout << "\n  Emotional: ";
    displayProgressBar((breakdown.emotionalLoad / breakdown.totalLoad) * 100, 20);
    cout << "\n";
    
    // Overload prediction
    if (currentUser->predictOverload(7)) {
        printWarning("⚠️  OVERLOAD PREDICTED within next 7 days!");
        printInfo("Consider reviewing recommendations to prevent burnout.");
    } else {
        printSuccess("✅ No overload predicted - load is manageable.");
    }
}

void handleGetRecommendations() {
    printHeader("LOAD MANAGEMENT RECOMMENDATIONS");
    
    vector<Recommendation> recommendations = loadManager->generateRecommendations();
    
    if (recommendations.empty()) {
        printSuccess("Your cognitive load is well-balanced! No urgent recommendations.");
        return;
    }
    
    loadManager->displayRecommendations();
    
    cout << "\n";
    if (getYesNoInput("Would you like to see a complete unloading strategy?")) {
        UnloadingStrategy strategy = loadManager->createUnloadingStrategy();
        loadManager->displayStrategy(strategy);
        
        if (getYesNoInput("\nImplement this strategy?")) {
            loadManager->implementStrategy(strategy);
        }
    }
}

void handleManageCommitments() {
    printHeader("MANAGE COMMITMENTS");
    
    cout << "1. Update commitment status\n";
    cout << "2. Update project progress\n";
    cout << "3. Log learning hours\n";
    cout << "4. Resolve worry\n";
    cout << "5. Remove commitment\n";
    cout << "0. Back\n";
    
    int choice = getMenuChoice(0, 5);
    if (choice == 0) return;
    
    int commitmentID = getIntInput("\nEnter commitment ID: ", 1, 1000);
    MentalCommitment* commitment = currentUser->getCognitiveLoad()->getCommitment(commitmentID);
    
    if (commitment == nullptr) {
        printError("Commitment not found!");
        return;
    }
    
    switch (choice) {
        case 1: {
            cout << "\nNew status:\n";
            cout << "1. Active\n";
            cout << "2. Paused\n";
            cout << "3. Completed\n";
            cout << "4. Cancelled\n";
            int statusChoice = getIntInput("Choice: ", 1, 4);
            
            string status;
            switch (statusChoice) {
                case 1: status = "Active"; break;
                case 2: status = "Paused"; break;
                case 3: status = "Completed"; break;
                case 4: status = "Cancelled"; break;
            }
            
            currentUser->updateCommitmentStatus(commitmentID, status);
            break;
        }
        case 2: {
            ActiveProject* project = dynamic_cast<ActiveProject*>(commitment);
            if (project) {
                int progress = getIntInput("Progress percentage (0-100): ", 0, 100);
                project->updateProgress(progress);
                printSuccess("Progress updated!");
            } else {
                printError("This is not a project!");
            }
            break;
        }
        case 3: {
            LearningGoal* learning = dynamic_cast<LearningGoal*>(commitment);
            if (learning) {
                int hours = getIntInput("Hours completed: ", 1, 100);
                learning->logHours(hours);
                printSuccess("Hours logged!");
            } else {
                printError("This is not a learning goal!");
            }
            break;
        }
        case 4: {
            BackgroundWorry* worry = dynamic_cast<BackgroundWorry*>(commitment);
            if (worry) {
                worry->resolve();
                printSuccess("Worry resolved!");
            } else {
                printError("This is not a worry!");
            }
            break;
        }
        case 5: {
            if (getYesNoInput("Are you sure you want to remove this commitment?")) {
                currentUser->removeCommitment(commitmentID);
                printSuccess("Commitment removed!");
            }
            break;
        }
    }
}

void handleViewProfile() {
    printHeader("USER PROFILE");
    currentUser->displayProfile();
}

void handleViewHistory() {
    printHeader("HISTORY & TRENDS");
    currentUser->displayHistory();
}

void handleRecovery() {
    printHeader("RECOVERY & UNLOADING");
    
    cout << "1. View recovery suggestions\n";
    cout << "2. Schedule recovery period\n";
    cout << "3. Apply recovery\n";
    cout << "4. Optimize workload\n";
    cout << "0. Back\n";
    
    int choice = getMenuChoice(0, 4);
    
    switch (choice) {
        case 1: {
            vector<string> suggestions = loadManager->suggestRecoveryActivities();
            cout << "\n💆 Recovery Activity Suggestions:\n\n";
            for (size_t i = 0; i < suggestions.size(); i++) {
                cout << "  " << (i + 1) << ". " << suggestions[i] << "\n";
            }
            
            int optimalDuration = loadManager->calculateOptimalRecoveryDuration();
            cout << "\n⏱️  Recommended recovery duration: " << optimalDuration << " hours\n";
            break;
        }
        case 2: {
            cin.ignore();
            string activity = getStringInput("\nRecovery activity: ");
            int duration = getIntInput("Duration (hours): ", 1, 48);
            currentUser->scheduleRecovery(activity, duration);
            break;
        }
        case 3: {
            double hours = getDoubleInput("\nHours of recovery completed: ", 0.5, 24.0);
            currentUser->applyRecovery(hours);
            break;
        }
        case 4: {
            loadManager->optimizeWorkload();
            break;
        }
    }
}

void setupDemoData() {
    // Add sample project
    ActiveProject* proj1 = new ActiveProject(nextCommitmentID++, 
        "OOPs C++ Project", 
        "Complete cognitive load balancer implementation",
        8.5, 5, time(nullptr) + (7 * 24 * 60 * 60), 
        "Academic", 1);
    proj1->updateProgress(75);
    currentUser->addCommitment(proj1);
    
    // Add learning goal
    LearningGoal* learn1 = new LearningGoal(nextCommitmentID++,
        "Data Structures Mastery",
        "Learn advanced data structures and algorithms",
        7.0, 4, time(nullptr) + (60 * 24 * 60 * 60),
        "Computer Science", 10, 100, "Advanced");
    learn1->logHours(35);
    currentUser->addCommitment(learn1);
    
    // Add responsibility
    Responsibility* resp1 = new Responsibility(nextCommitmentID++,
        "Part-time Job",
        "Work at campus library",
        6.0, 3, time(nullptr) + (180 * 24 * 60 * 60),
        "Work", true, "Weekly", 4);
    currentUser->addCommitment(resp1);
    
    // Add worry
    BackgroundWorry* worry1 = new BackgroundWorry(nextCommitmentID++,
        "Exam Preparation Stress",
        "Worried about upcoming semester exams",
        5.5, 4, "Career", 6);
    currentUser->addCommitment(worry1);
    
    currentUser->calculateCurrentLoadPercentage();
}

void cleanupAndExit() {
    printHeader("THANK YOU!");
    
    cout << "📊 Final Statistics:\n\n";
    currentUser->displayLoadSummary();
    
    cout << "\n\n💡 Remember:\n";
    cout << "   • Take regular breaks\n";
    cout << "   • Monitor your cognitive load\n";
    cout << "   • Prioritize mental health\n";
    cout << "   • Balance work and recovery\n\n";
    
    printSuccess("Stay balanced! Goodbye! 👋\n");
    
    delete loadManager;
    delete currentUser;
}
