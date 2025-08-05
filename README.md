# ➗ Math Quiz Game – C++ Console Application

A console-based math quiz game implemented in C++. The game generates random arithmetic questions based on user-selected difficulty and operation types. Players answer multiple questions and receive a final score with a pass/fail result.

---

## 🎮 Gameplay Overview

- Choose how many questions to answer.
- Select difficulty level: Easy, Medium, Hard, or Mixed.
- Choose operation type: Addition, Multiplication, Subtraction, Division, or Mixed.
- Answer math questions generated randomly.
- Get instant feedback on each answer (correct or wrong).
- At the end, see your total correct/wrong answers and pass/fail status.
- Option to replay the quiz.

---

## 📂 Features

- Multiple difficulty levels with dynamic random number ranges
- Mixed operation mode for variety
- Immediate result feedback per question
- Summary screen with pass/fail message and color-coded console output
- User-friendly input prompts and validations

---

## 🧠 Concepts Demonstrated

- Enums and structs for game state management
- Modular functions for input, question generation, and result processing
- Random number generation with custom library functions (`mylibrary`)
- Console color manipulation (`system("color")`)
- Basic arithmetic operations and logic
- Looping through quizzes with replay option

---

## 🔧 How to Compile and Run

### ✅ Prerequisites:

- C++ compiler (g++, clang++, or MSVC)
- `mylibrary.h` and its implementation (make sure this custom library is available)

### 💻 Compile:

```bash
g++ mathquiz.cpp -o mathquiz
```
