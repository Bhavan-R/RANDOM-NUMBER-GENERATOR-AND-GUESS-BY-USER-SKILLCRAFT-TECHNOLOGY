# 🎯 Smart Number Guessing Game (C++ CLI Application)

---

## 🔍 1. Introduction

This project is an advanced command-line based Number Guessing Game developed in C++. It challenges the user to guess a randomly generated number within a specified range while providing intelligent feedback and guidance.

---

## 🎯 2. Objective

* Build an interactive CLI game
* Provide smart hints and feedback
* Track user performance
* Ensure robust input handling

---

## 🧠 3. System Description

The system generates a random number between 1 and 100 and guides the user using dynamic hints like “Too High” or “Too Low.” After multiple attempts, smart range hints are shown to improve gameplay strategy.

It also stores previous scores and calculates statistics like best score and average attempts.

---

## ⚙️ 4. Key Features

* Random number generation (`mt19937`)
* Dynamic hints
* Smart range suggestions
* File-based score storage
* Performance tracking
* Ranking system

---

## 🏗️ 5. System Architecture

* Game Engine
* Hint System
* Input Handler
* Storage Manager
* Statistics Module

---

## 🛠️ 6. Technologies Used

* C++
* STL
* File Handling (`fstream`)
* Chrono

---

## 📊 7. Sample Outputs

### ▶️ Game Start

```id="out1"
🚀 Smart Guessing Game - With Hints!

==================================================
     🎯 SMART GUESSING GAME 🎯
     Hints after 5 tries!
==================================================

💡 Guess 1-100 (hints after 5 tries)
```

---

### ▶️ Gameplay Example

```id="out2"
🔢 #1: 50
  📈 Too Low! (> 50)

🔢 #2: 75
  📉 Too High! (< 75)

🔢 #3: 62
  📈 Too Low! (> 62)

🔢 #4: 68
  📉 Too High! (< 68)

🔢 #5: 65
  📈 Too Low! (> 65)
  💡 Range: 66-67

🔢 #6: 66
  🎉 CORRECT!
```

---

### ▶️ Winning Output

```id="out3"
**************************************************
        🏆 YOU WIN! 🏆
**************************************************
🎯 Target: 66
⚡ Score: 6 tries
⏱️ Time: 842ms
🏅 🥈 MASTER

📊 STATS:
 Games: 5 | Best: 3 | Avg: 4.8
✅ Saved!
==================================================
```

---

### ▶️ Error Handling Example

```id="out4"
🔢 #1: abc
❌ Number 1-100!

🔢 #1: 150
❌ 1-100 only!
```

---

## 📈 8. Performance & Efficiency

* Fast execution using optimized logic
* Time tracking using `chrono`
* Lightweight and efficient

---

## ⚠️ 9. Error Handling

* Invalid input handling
* Range validation
* File safety checks

---

## 🚀 10. Future Enhancements

* GUI version
* Difficulty levels
* Leaderboard system
* Multiplayer mode

---

## 🏁 11. Conclusion

This project demonstrates strong C++ fundamentals, OOP design, and real-world features like persistence and analytics. It is structured, efficient, and suitable for internship-level evaluation.

---

