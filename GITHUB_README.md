# 🧠 Cognitive Load Balancer

<div align="center">

![C++](https://img.shields.io/badge/C++-11-blue.svg)
![License](https://img.shields.io/badge/license-MIT-green.svg)
![Status](https://img.shields.io/badge/status-complete-success.svg)
![Platform](https://img.shields.io/badge/platform-Linux%20%7C%20macOS%20%7C%20Windows-lightgrey.svg)

**Manage Your Mental Capacity Intelligently**

*Track • Analyze • Optimize • Prevent Burnout*

[Quick Start](#-quick-start) • [Features](#-features) • [Documentation](#-documentation) • [Demo](#-demo) • [Contributing](#-contributing)

</div>

---

## 📖 About

The **Cognitive Load Balancer** is an innovative C++ application that helps you track, analyze, and manage your mental capacity to prevent burnout and optimize productivity. Built using advanced Object-Oriented Programming principles, it quantifies cognitive load scientifically and provides intelligent recommendations.

### 🎯 The Problem

Modern individuals face:
- **Mental Overload**: Juggling multiple tasks, projects, and responsibilities
- **Burnout Risk**: Unable to recognize capacity limits
- **Poor Prioritization**: Difficulty determining what to focus on
- **Productivity Loss**: Cognitive overload reducing efficiency

### 💡 The Solution

This system provides:
- ✅ Real-time cognitive load tracking
- ✅ Predictive overload warnings
- ✅ Intelligent task management recommendations
- ✅ Personalized capacity learning
- ✅ Strategic unloading strategies

---

## ⚡ Quick Start

### Installation

```bash
# Clone the repository
git clone https://github.com/yourusername/CognitiveLoadBalancer.git
cd CognitiveLoadBalancer

# Build
make

# Run
./bin/CognitiveLoadBalancer
```

### First Launch

1. Enter your name and cognitive capacity (default: 100)
2. Optionally load demo data to explore features
3. Start adding your commitments and tracking your load!

**[See detailed setup instructions →](SETUP.md)**

---

## ✨ Features

### Core Functionality

🔷 **Multiple Commitment Types**
- 📊 Active Projects with progress tracking
- 📚 Learning Goals with hour logging
- 📋 Responsibilities with stress tracking
- 😰 Background Worries with intensity monitoring

🔷 **Intelligent Analysis**
- Real-time cognitive load calculation
- Load breakdown (Working Memory, Long-term, Emotional)
- Predictive overload warnings (7-day forecast)
- Historical trend analysis

🔷 **Smart Recommendations**
- **Pause**: Temporarily stop low-priority items
- **Delegate**: Transfer tasks to team members
- **Defer**: Postpone non-urgent commitments
- **Prioritize**: Focus on critical items

🔷 **Recovery Management**
- Activity suggestions based on load level
- Optimal recovery duration calculation
- Recovery period tracking
- Load reduction monitoring

### Advanced Features

- 📈 Dynamic capacity learning
- 🎯 Personalized threshold adjustment
- 🔄 Strategic unloading plans (Emergency/Gradual/Optimization)
- 📊 Comprehensive dashboard with visual indicators
- 📝 Detailed history and pattern tracking

---

## 🏗️ Architecture

### Class Hierarchy

```
MentalCommitment (Abstract Base Class)
├── ActiveProject
├── LearningGoal
├── Responsibility
└── BackgroundWorry

CognitiveLoad
├── WorkingMemoryLoad
├── LongTermLoad
└── EmotionalLoad

User
├── CognitiveCapacity
├── LoadThreshold
├── RecoveryRate
└── OverloadHistory

LoadManagement
├── PauseRecommendation
├── DelegationSuggestion
├── PrioritizationAdvice
└── UnloadingStrategy
```

### OOP Concepts Demonstrated

- ✅ **Abstraction**: Abstract base classes with pure virtual functions
- ✅ **Inheritance**: 4-level class hierarchy
- ✅ **Polymorphism**: Runtime polymorphism with virtual functions
- ✅ **Encapsulation**: Private data with controlled access
- ✅ **Composition**: Complex object relationships

---

## 📊 Load Calculation

The system uses a sophisticated multi-factor algorithm:

```
Final Load = Base Weight × Priority Multiplier × Deadline Pressure × 
             Type-Specific Factor × Additional Modifiers
```

**Load Type Multipliers:**
- Working Memory: 1.5x (short-term active tasks)
- Long-term: 1.0x (ongoing commitments)
- Emotional: 1.3x (stress and worry factors)

---

## 🎨 Screenshots

### Main Menu
```
╔══════════════════════════════════════════════════════════════╗
║        🧠 COGNITIVE LOAD BALANCER 🎯                        ║
╚══════════════════════════════════════════════════════════════╝

👤 User: Kuldeep Behera
📊 Current Load: 🟡 78.5% [████████████████████░░░░░░]
🎯 Status: 🟡 WARNING - Elevated Load

1. ➕ Add Mental Commitment
2. 📋 View All Commitments
3. 📊 View Load Status & Analysis
4. 💡 Get Recommendations
...
```

### Load Dashboard
```
╔════════════════════════════════════════════════════════╗
║              COGNITIVE LOAD SUMMARY                   ║
╚════════════════════════════════════════════════════════╝

📊 Current Load: 78.5% of capacity
🎯 Status: 🟡 WARNING - Elevated Load

📈 Load Breakdown:
   Working Memory: 45.2
   Long-term: 25.8
   Emotional: 7.5
   ─────────────────────
   Total: 78.5

[████████████████████████████████░░░░░░░] 78.5%
```

---

## 📚 Documentation

- **[README.md](README.md)** - Project overview
- **[QUICKSTART.md](QUICKSTART.md)** - 5-minute setup guide
- **[USER_MANUAL.md](docs/USER_MANUAL.md)** - Comprehensive usage guide
- **[SETUP.md](SETUP.md)** - Installation for all platforms
- **[PROJECT_SUMMARY.md](docs/PROJECT_SUMMARY.md)** - Technical details
- **[CONTRIBUTING.md](CONTRIBUTING.md)** - Contribution guidelines

---

## 🛠️ Technical Stack

- **Language**: C++ (C++11 standard)
- **Build System**: Make
- **Compiler**: g++ / clang
- **Data Structures**: STL (vector, map, string)
- **Design Patterns**: Factory, Strategy, Observer
- **Platform**: Cross-platform (Linux, macOS, Windows)

---

## 📁 Project Structure

```
CognitiveLoadBalancer/
├── include/                 # Header files
│   ├── MentalCommitment.h
│   ├── CognitiveLoad.h
│   ├── User.h
│   ├── LoadManagement.h
│   └── Utils.h
├── src/                     # Implementation files
│   ├── MentalCommitment.cpp
│   ├── CognitiveLoad.cpp
│   ├── User.cpp
│   ├── LoadManagement.cpp
│   ├── Utils.cpp
│   └── main.cpp
├── docs/                    # Documentation
│   ├── USER_MANUAL.md
│   └── PROJECT_SUMMARY.md
├── .vscode/                 # VS Code configuration
├── Makefile                 # Build configuration
├── README.md
├── QUICKSTART.md
├── SETUP.md
├── CONTRIBUTING.md
└── LICENSE
```

---

## 🎓 Academic Context

This project was developed as part of the **OOPs in C++ course (24CAH-201)** at **Chandigarh University**, under the guidance of **Ms. Konika Grover**.

### Learning Objectives

- Master Object-Oriented Programming concepts
- Apply inheritance and polymorphism
- Design complex class hierarchies
- Implement real-world software solutions
- Practice professional development workflows

---

## 🚀 Demo

### Try Demo Data

Launch the program and select "Yes" when asked to load demo data. This will populate the system with sample commitments:

- 📊 C++ Project (75% complete)
- 📚 Data Structures Learning Goal
- 📋 Part-time Job Responsibility
- 😰 Exam Stress Worry

Explore features with realistic data!

---

## 🤝 Contributing

Contributions are welcome! Please see [CONTRIBUTING.md](CONTRIBUTING.md) for guidelines.

### Ways to Contribute

- 🐛 Report bugs
- 💡 Suggest features
- 📝 Improve documentation
- 🔧 Submit pull requests
- ⭐ Star the project

---

## 📈 Future Roadmap

### Planned Features

- [ ] Graphical User Interface (Qt/wxWidgets)
- [ ] Data persistence (file I/O, database)
- [ ] Mobile applications (iOS/Android)
- [ ] Machine learning for predictions
- [ ] Team collaboration features
- [ ] Calendar integration
- [ ] Analytics dashboard with charts
- [ ] Cloud synchronization

---

## 📄 License

This project is licensed under the MIT License - see [LICENSE](LICENSE) file for details.

### Academic Use

For academic purposes, proper attribution must be given to the original author.

---

## 👨‍💻 Author

**Kuldeep Behera**
- UID: 24BCA10108
- Course: OOPs in C++ (24CAH-201)
- Institution: Chandigarh University - UIC
- Email: kuldeep.behera@example.com
- GitHub: [@kuldeepbehera](https://github.com/kuldeepbehera)

---

## 🙏 Acknowledgments

Special thanks to:
- **Ms. Konika Grover** - Course instructor for guidance
- **Chandigarh University** - For resources and support
- **Cognitive Psychology Research** - For theoretical foundation

---

## 📊 Stats

![Code Size](https://img.shields.io/badge/code-2500%2B%20lines-blue)
![Classes](https://img.shields.io/badge/classes-10-green)
![Files](https://img.shields.io/badge/files-15-orange)
![Documentation](https://img.shields.io/badge/docs-15000%2B%20words-red)

---

## ⭐ Show Your Support

Give a ⭐️ if this project helped you!

---

## 📞 Contact

Questions? Issues? Feedback?

- Open an [Issue](https://github.com/yourusername/CognitiveLoadBalancer/issues)
- Start a [Discussion](https://github.com/yourusername/CognitiveLoadBalancer/discussions)
- Email: kuldeep.behera@example.com

---

<div align="center">

**Made with ❤️ and ☕ by Kuldeep Behera**

*Manage your cognitive load. Prevent burnout. Work smarter.*

[⬆ Back to top](#-cognitive-load-balancer)

</div>
