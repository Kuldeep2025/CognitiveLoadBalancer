# 📖 Cognitive Load Balancer - User Manual

## Table of Contents
1. [Introduction](#introduction)
2. [Getting Started](#getting-started)
3. [Understanding Cognitive Load](#understanding-cognitive-load)
4. [Features Guide](#features-guide)
5. [Best Practices](#best-practices)
6. [Troubleshooting](#troubleshooting)
7. [FAQ](#faq)

---

## Introduction

### What is Cognitive Load Balancer?

The Cognitive Load Balancer is a personal productivity tool that helps you:
- **Track** your mental commitments
- **Measure** your cognitive capacity usage
- **Predict** potential overload before it happens
- **Optimize** your workload for better mental health

### Who Should Use This?

- **Students** managing multiple courses and assignments
- **Professionals** juggling various projects and responsibilities
- **Entrepreneurs** handling diverse business commitments
- **Anyone** wanting to prevent burnout and improve productivity

---

## Getting Started

### First Launch

1. **Start the program**
   ```bash
   ./bin/CognitiveLoadBalancer
   ```

2. **Create your profile**
   - Enter your name
   - Set cognitive capacity (default: 100)
   - Choose whether to load demo data

3. **Understand the interface**
   - Main menu with numbered options
   - Current load indicator at top
   - Color-coded status indicators

### Quick Start Tutorial

#### Step 1: Add Your First Commitment

1. Select option **1** (Add Mental Commitment)
2. Choose commitment type:
   - Projects for work/academic assignments
   - Learning Goals for study objectives
   - Responsibilities for obligations
   - Worries for concerns

3. Fill in the details:
   - **Title**: Short descriptive name
   - **Description**: Detailed explanation
   - **Cognitive Weight**: 1-10 scale (how mentally demanding)
   - **Priority**: 1-5 scale (5 = highest priority)
   - **Deadline**: YYYY-MM-DD format

#### Step 2: Check Your Load

1. Select option **3** (View Load Status)
2. Observe your current load percentage
3. Review load breakdown by type

#### Step 3: Get Recommendations

1. Select option **4** (Get Recommendations)
2. Review suggested actions
3. Consider implementing the unloading strategy

---

## Understanding Cognitive Load

### What is Cognitive Load?

Cognitive load represents the mental effort being used by your working memory. Think of your brain as a computer with limited RAM - cognitive load is how much of that RAM is currently in use.

### Load Thresholds

The system uses three warning levels:

| Status | Range | Color | Action Required |
|--------|-------|-------|----------------|
| 🔵 Optimal | 0-50% | Blue | Maintain balance |
| 🟢 Normal | 50-75% | Green | Monitor regularly |
| 🟡 Warning | 75-85% | Yellow | Consider reducing load |
| 🟠 Critical | 85-95% | Orange | Take action soon |
| 🔴 Danger | 95-100%+ | Red | Immediate action needed |

### Types of Cognitive Load

#### 1. Working Memory Load (1.5x multiplier)
- Active projects and tasks
- Items requiring immediate attention
- Short-term commitments

#### 2. Long-term Load (1.0x multiplier)
- Ongoing responsibilities
- Distant deadlines
- Background commitments

#### 3. Emotional Load (1.3x multiplier)
- Worries and concerns
- High-stress responsibilities
- Anxiety-inducing commitments

---

## Features Guide

### 1. Adding Commitments

#### Active Projects

**When to use**: Work projects, academic assignments, personal initiatives

**Key fields**:
- **Project Type**: Personal, Academic, or Professional
- **Team Size**: Number of people involved
- **Completion**: Track progress 0-100%

**Example**:
```
Title: Mobile App Development
Description: Create expense tracking app
Weight: 8/10
Priority: 5/5
Deadline: 2024-12-01
Type: Personal
Team Size: 2
```

#### Learning Goals

**When to use**: Study plans, skill development, course completion

**Key fields**:
- **Subject**: Area of study
- **Hours per Week**: Time commitment
- **Total Hours**: Estimated total time needed
- **Difficulty**: Beginner, Intermediate, or Advanced

**Example**:
```
Title: Machine Learning Fundamentals
Description: Complete online ML course
Weight: 7/10
Priority: 4/5
Subject: Artificial Intelligence
Hours/Week: 10
Total Hours: 100
Difficulty: Intermediate
```

#### Responsibilities

**When to use**: Regular obligations, recurring tasks, duties

**Key fields**:
- **Category**: Family, Work, Social, Health, Financial
- **Recurring**: Yes/No
- **Frequency**: Daily, Weekly, Monthly
- **Stress Level**: 1-10 scale

**Example**:
```
Title: Part-time Job
Description: Campus library assistant
Weight: 6/10
Priority: 3/5
Category: Work
Recurring: Yes
Frequency: Weekly
Stress Level: 4/10
```

#### Background Worries

**When to use**: Persistent concerns, anxieties, unresolved issues

**Key fields**:
- **Worry Type**: Financial, Health, Relationship, Career, Other
- **Intensity**: 1-10 scale
- **Coping Strategy**: Optional

**Example**:
```
Title: Financial Aid Uncertainty
Description: Waiting for scholarship decision
Weight: 5/10
Priority: 4/5
Type: Financial
Intensity: 7/10
```

### 2. Viewing Load Status

**What you see**:
- Current load percentage
- Visual progress bar
- Load status indicator
- Breakdown by type (Working Memory, Long-term, Emotional)
- Active commitment count
- Overload prediction

**How to interpret**:
- **Below 75%**: You're managing well
- **75-85%**: Monitor closely, consider reducing
- **85-95%**: Take action to reduce load
- **Above 95%**: Immediate action required

### 3. Getting Recommendations

The system provides four types of recommendations:

#### 🏗️ Pause Recommendations
- **What**: Temporarily stop low-priority items
- **When**: Distant deadlines, low priority
- **Action**: Document progress, set review date, inform stakeholders

#### 👥 Delegation Suggestions
- **What**: Transfer tasks to team members
- **When**: Non-personal projects, team available
- **Action**: Identify delegate, brief them, transfer resources

#### 📅 Deferral Suggestions
- **What**: Postpone items to future dates
- **When**: Distant deadlines, low priority
- **Action**: Set new start date, update calendar

#### ⭐ Prioritization Advice
- **What**: Focus on high-priority urgent items
- **When**: Multiple commitments with approaching deadlines
- **Action**: Block dedicated time, minimize distractions

### 4. Managing Commitments

#### Update Status
Change commitment status to:
- **Active**: Currently working on it
- **Paused**: Temporarily stopped
- **Completed**: Finished successfully
- **Cancelled**: Abandoned or no longer relevant

#### Track Progress
- **Projects**: Update completion percentage (0-100%)
- **Learning Goals**: Log hours completed
- **Worries**: Mark as resolved when addressed

#### Remove Commitments
Permanently delete commitments that are no longer relevant.

### 5. Recovery & Unloading

#### Recovery Activities
Based on your load level, the system suggests:

**Critical Load (95%+)**:
- Immediate 2+ hour rest
- Deep meditation
- Long nature walk
- Full night's sleep (8+ hours)
- Digital detox

**High Load (85-95%)**:
- Hourly breaks
- 30-minute exercise
- Leisurely reading
- Relaxing music
- Social time

**Moderate Load (75-85%)**:
- Regular short breaks
- Maintain exercise routine
- Enjoy hobbies
- Plan pleasant activities

#### Unloading Strategies

Three types of strategies based on urgency:

1. **🚨 Emergency Unloading** (95%+ load)
   - Timeline: 3 days
   - Target reduction: 25%
   - Aggressive action required

2. **📉 Gradual Reduction** (85-95% load)
   - Timeline: 7 days
   - Target reduction: 15%
   - Steady decrease over week

3. **⚡ Optimization** (75-85% load)
   - Timeline: 14 days
   - Target reduction: 10%
   - Fine-tune distribution

---

## Best Practices

### 1. Regular Monitoring
- Check your load status daily
- Review commitments weekly
- Analyze trends monthly

### 2. Accurate Weight Assignment
- Be honest about cognitive demands
- Update weights as commitments evolve
- Consider emotional aspects

### 3. Proactive Management
- Act on warnings early
- Don't wait for danger zone
- Implement recommendations promptly

### 4. Recovery Balance
- Schedule regular recovery periods
- Don't skip recommended breaks
- Prioritize sleep and exercise

### 5. Commitment Hygiene
- Remove completed items promptly
- Update progress regularly
- Pause or cancel unrealistic commitments

### 6. Threshold Calibration
- Adjust capacity based on experience
- Learn your personal limits
- Account for external factors (health, stress)

---

## Troubleshooting

### Problem: Load Always Shows High

**Solution**:
1. Review commitment weights - might be overestimating
2. Remove completed/cancelled items
3. Increase cognitive capacity if consistently managing well
4. Break large commitments into smaller ones

### Problem: Recommendations Not Helpful

**Solution**:
1. Update commitment details for accuracy
2. Ensure priorities are correctly set
3. Review deadlines for accuracy
4. Provide more context in descriptions

### Problem: Can't Track Progress Accurately

**Solution**:
1. Break down large tasks into milestones
2. Update progress incrementally
3. Use percentage estimates for projects
4. Log learning hours regularly

### Problem: Overload Not Predicted

**Solution**:
1. Enter all upcoming commitments
2. Set realistic deadlines
3. Update commitment list regularly
4. Account for hidden responsibilities

---

## FAQ

### Q1: What cognitive capacity should I set?

**A**: Start with 100 (default). The system will learn and adjust based on your performance. If you're consistently at 90%+ without feeling overloaded, consider increasing it.

### Q2: How do I choose the right cognitive weight?

**A**: Consider:
- Complexity of the task (1-3: Simple, 4-6: Moderate, 7-10: Complex)
- Time investment required
- Mental energy needed
- Stress level associated

### Q3: Can I use this for team management?

**A**: Currently designed for individual use, but you can track team projects with adjusted weights (team projects have lower individual load).

### Q4: How often should I update my commitments?

**A**: 
- Daily: Check load status
- Weekly: Update progress, add new commitments
- Monthly: Review and cleanup completed items

### Q5: What if I reach 100% capacity?

**A**: 
1. Implement emergency unloading strategy immediately
2. Pause lowest priority items
3. Seek help - delegate tasks
4. Take mandatory recovery time
5. Consider professional support if sustained

### Q6: Can I export my data?

**A**: Currently, data is session-based. Future versions will include export functionality.

### Q7: How accurate is the overload prediction?

**A**: Prediction improves with more data. Initial accuracy ~85%, improving to 95% with historical data.

### Q8: Should I include everything I do?

**A**: Include significant commitments that require mental effort. Don't include routine tasks like eating or basic hygiene.

### Q9: How do I handle urgent last-minute tasks?

**A**: 
1. Add them immediately with high priority
2. Check new load level
3. If critical, implement emergency strategy
4. Consider what can be paused temporarily

### Q10: What's the difference between pausing and cancelling?

**A**: 
- **Pause**: Temporary stop, plan to resume later
- **Cancel**: Permanent abandonment, no longer relevant

---

## Tips for Success

### 🎯 Set Realistic Expectations
Don't overcommit. Leave buffer capacity for unexpected tasks.

### 📊 Trust the Numbers
If the system warns of overload, take it seriously even if you feel fine.

### 🔄 Regular Review
Make it a habit to review your cognitive load weekly.

### 💆 Prioritize Recovery
Recovery is not optional - it's essential for sustained productivity.

### 🎓 Learn Your Patterns
Notice when you're most productive and when you need rest.

### 🤝 Communicate Boundaries
Use load data to justify saying "no" to additional commitments.

---

## Getting Help

### Technical Issues
- Check Makefile for build errors
- Ensure C++11 or later compiler
- Verify all source files are present

### Usage Questions
- Refer to this manual
- Review README.md
- Check example scenarios

### Feature Requests
- Document your suggested enhancement
- Explain the use case
- Submit via project repository

---

## Conclusion

The Cognitive Load Balancer is a powerful tool for managing your mental capacity. Use it consistently, trust its recommendations, and prioritize your mental health.

**Remember**: 
- 🧠 Your brain is your most valuable resource
- ⚖️ Balance is key to sustained productivity
- 💡 Prevention is better than burnout recovery
- 🌟 Small adjustments make big differences

---

**Happy Balancing! 🎯**

*Version 1.0 | Last Updated: 2025*
