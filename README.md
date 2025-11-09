# 🧠 Cognitive Load Balancer

## Project Overview

The **Cognitive Load Balancer** is an innovative Object-Oriented Programming (OOP) project developed in C++ that helps individuals track, analyze, and manage their cognitive load to prevent mental burnout and optimize productivity.

### 🎯 The Problem

Modern individuals face critical challenges:
- **Brain Overload**: Managing multiple tasks, projects, learning commitments, and responsibilities simultaneously
- **Mental Burnout**: Inability to recognize cognitive capacity limits
- **Poor Prioritization**: Difficulty determining what to focus on
- **Decreased Productivity**: Cognitive overload leading to reduced efficiency

### 💡 The Solution

This system provides:
- ✅ Real-time cognitive load tracking
- ✅ Predictive overload warnings
- ✅ Intelligent task management recommendations
- ✅ Personalized capacity learning
- ✅ Strategic unloading strategies

---

## 🏗️ System Architecture

### Core Classes

#### 1. **MentalCommitment** (Abstract Base Class)
Base class for all mental commitments with polymorphic behavior.

**Derived Classes:**
- **ActiveProject**: Work/academic projects with completion tracking
- **LearningGoal**: Educational pursuits with progress monitoring
- **Responsibility**: Recurring or one-time obligations
- **BackgroundWorry**: Persistent concerns affecting mental state

#### 2. **CognitiveLoad**
Tracks and calculates different types of mental load:
- Working Memory Load (short-term active tasks)
- Long-term Load (ongoing responsibilities)
- Emotional Load (stress and worry factors)

#### 3. **User**
Manages individual user profiles with:
- Cognitive capacity tracking
- Load threshold management
- Overload history
- Recovery monitoring

#### 4. **LoadManagement**
Intelligent recommendation engine providing:
- Pause recommendations
- Delegation suggestions
- Deferral advice
- Prioritization guidance
- Unloading strategies

---

## 🔧 Installation & Setup

### Prerequisites
- **C++ Compiler**: g++ (GCC 4.9+) or equivalent
- **Make**: Build automation tool
- **Operating System**: Linux, macOS, or Windows (with MinGW)

### Building the Project

1. **Clone the repository**
```bash
git clone https://github.com/yourusername/CognitiveLoadBalancer.git
cd CognitiveLoadBalancer
```

2. **Build using Make**
```bash
make
```

3. **Run the program**
```bash
make run
```

### Alternative Build Methods

**Manual compilation:**
```bash
g++ -std=c++11 -Iinclude src/*.cpp -o CognitiveLoadBalancer
./CognitiveLoadBalancer
```

**VS Code:**
1. Open the project folder in VS Code
2. Install C/C++ extension
3. Use `Ctrl+Shift+B` to build
4. Run from terminal: `./bin/CognitiveLoadBalancer`

---

## 📚 Usage Guide

### Getting Started

1. **Launch the program**
2. **Create your profile** - Enter your name and cognitive capacity
3. **Add mental commitments** - Projects, learning goals, responsibilities, worries
4. **Monitor your load** - View real-time cognitive load percentage
5. **Get recommendations** - Receive intelligent suggestions for load management

### Main Menu Features

#### 1️⃣ **Add Mental Commitment**
Add different types of commitments:
- **Projects**: Work or academic projects with deadlines
- **Learning Goals**: Educational pursuits with time requirements
- **Responsibilities**: Recurring or one-time obligations
- **Worries**: Background concerns affecting mental state

#### 2️⃣ **View All Commitments**
Display all active, paused, and completed commitments with details.

#### 3️⃣ **View Load Status & Analysis**
- Current cognitive load percentage
- Load breakdown (Working Memory, Long-term, Emotional)
- Visual progress bars
- Overload prediction for next 7 days

#### 4️⃣ **Get Recommendations**
Receive intelligent suggestions:
- **Pause**: Temporarily pause low-priority items
- **Delegate**: Identify tasks suitable for delegation
- **Defer**: Postpone items with distant deadlines
- **Prioritize**: Focus on high-priority urgent items

#### 5️⃣ **Manage Commitments**
- Update status (Active, Paused, Completed, Cancelled)
- Update project progress percentage
- Log learning hours
- Resolve worries
- Remove commitments

#### 6️⃣ **View Profile**
Display user profile with cognitive capacity and thresholds.

#### 7️⃣ **View History & Trends**
Track past overload events and recovery periods.

#### 8️⃣ **Recovery & Unloading**
- View recovery activity suggestions
- Schedule recovery periods
- Apply recovery to reduce load
- Optimize workload distribution

#### 9️⃣ **Full Dashboard**
Comprehensive view of profile and load summary.

---

## 🎨 OOP Concepts Demonstrated

### ✅ Abstraction
- `MentalCommitment` as abstract base class with pure virtual `calculateWeight()` method

### ✅ Inheritance
- `ActiveProject`, `LearningGoal`, `Responsibility`, `BackgroundWorry` inherit from `MentalCommitment`

### ✅ Polymorphism
- Runtime polymorphism through virtual functions
- Different load calculation algorithms for each commitment type

### ✅ Encapsulation
- Private data members with public getter/setter methods
- Data hiding and controlled access

### ✅ Composition
- `User` class contains `CognitiveLoad` object
- `CognitiveLoad` manages collection of `MentalCommitment` objects

---

## 📊 Load Calculation Algorithm

The system uses a sophisticated multi-factor algorithm:

```
Final Load = Base Weight × Priority Multiplier × Deadline Pressure × 
             Type-Specific Factor × Additional Modifiers

Where:
- Base Weight: User-assigned cognitive weight (1-10)
- Priority Multiplier: Based on priority level (1-5)
- Deadline Pressure: Increases as deadline approaches
- Type-Specific Factors:
  * Projects: Completion percentage, team size
  * Learning Goals: Difficulty level, progress
  * Responsibilities: Stress level, recurring nature
  * Worries: Intensity level, coping strategy
```

### Load Type Multipliers
- **Working Memory Load**: 1.5x (active short-term tasks)
- **Long-term Load**: 1.0x (ongoing commitments)
- **Emotional Load**: 1.3x (stress and worry factors)

---

## 🚀 Features

### Core Features
- [x] Real-time cognitive load tracking
- [x] Multiple commitment types (Projects, Learning, Responsibilities, Worries)
- [x] Intelligent load calculation algorithm
- [x] Predictive overload warnings
- [x] Personalized recommendations
- [x] Load breakdown analysis
- [x] Historical tracking
- [x] Recovery management

### Advanced Features
- [x] Dynamic capacity adjustment based on history
- [x] Multi-level threshold system (Warning, Critical, Danger)
- [x] Strategic unloading plans (Emergency, Gradual, Optimization)
- [x] Workload optimization suggestions
- [x] Visual progress indicators
- [x] Comprehensive reporting

---

## 📁 Project Structure

```
CognitiveLoadBalancer/
│
├── include/              # Header files
│   ├── MentalCommitment.h
│   ├── CognitiveLoad.h
│   ├── User.h
│   ├── LoadManagement.h
│   └── Utils.h
│
├── src/                  # Implementation files
│   ├── MentalCommitment.cpp
│   ├── CognitiveLoad.cpp
│   ├── User.cpp
│   ├── LoadManagement.cpp
│   ├── Utils.cpp
│   └── main.cpp
│
├── docs/                 # Documentation
│   └── ProjectReport.pdf
│
├── tests/                # Test files (future)
│
├── Makefile             # Build configuration
├── README.md            # This file
└── .gitignore           # Git ignore rules
```

---

## 👨‍💻 Author

**Kuldeep Behera**
- **UID**: 24BCA10108
- **Course**: OOPs in C++ (24CAH-201)
- **Institution**: Chandigarh University - UIC
- **Instructor**: Ms. Konika Grover

---

## 📝 License

This project is created for educational purposes as part of the OOPs in C++ course at Chandigarh University.

---

## 🙏 Acknowledgments

Special thanks to:
- **Ms. Konika Grover** - Course instructor for guidance and support
- **Chandigarh University** - For providing resources and environment
- **Cognitive Psychology Research** - For insights on mental load management

---

## 🔮 Future Enhancements

- [ ] Graphical User Interface (GUI)
- [ ] Database integration for data persistence
- [ ] Mobile application
- [ ] AI-powered prediction models
- [ ] Team collaboration features
- [ ] Calendar integration
- [ ] Analytics dashboard with charts
- [ ] Cloud synchronization
- [ ] Export reports to PDF

---

## 📧 Contact

For questions or feedback, please contact:
- **Email**: kuldeep.behera@example.com
- **GitHub**: [Your GitHub Profile]

---

## ⭐ Show Your Support

If you find this project helpful, please consider giving it a ⭐ on GitHub!

---

**Made with ❤️ and ☕ by Kuldeep Behera**
