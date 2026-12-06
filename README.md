<div align="center">

# 🌿 PROJECT - SHANTHI

### **SENSE** · Emotional Wellbeing and Parent Support System

*A C programming mini project about daily check-ins and supportive communication.*

**Created by**  
Gitika K · Anu Darshini P S · Sharu Dharshini S · Roshini D

</div>

---

## ✨ About the Project

SENSE is a menu-driven **C11 console prototype**. A child can enter a short description of their day, and the program uses simple keyword rules to display an encouraging message. If it detects a response that may need support, it saves a **general notification** for the parent menu.

The child's written response is analyzed in memory only; it is **not saved** in the notification file.

## 🚀 Features

| Feature | What it does |
|---|---|
| 🧒 Daily check-in | Lets a child share a short response in the console |
| 💬 Supportive replies | Shows a message based on basic keyword matching |
| 👨‍👩‍👧 Parent menu | Displays saved notifications and their total count |
| 🕒 Date and time | Adds a timestamp to each notification |
| 🔒 Response privacy | Saves a general notice, not the child's typed response |
| ✅ Input checks | Handles invalid menu choices, blank answers, and long input |

## 🧰 Requirements

- GCC or Clang with C11 support
- A terminal or command prompt

## ▶️ Build and Run

### Linux / macOS

```bash
gcc -std=c11 -Wall -Wextra -pedantic main.c -o sense
./sense
```

### Windows (MinGW-w64)

```bash
gcc -std=c11 -Wall -Wextra -pedantic main.c -o sense.exe
sense.exe
```

## 🕹️ How to Use

1. Run the program.
2. Choose **1** for a child check-in and type a response, for example: `I am sad`.
3. Read the supportive message shown by SENSE.
4. Choose **2** to open the parent application and view general notifications.
5. Choose **3** to exit or return to the previous menu.

### Example interaction

```text
Choose 1-3: 1
Your response: I am sad

Thank you for checking in. Here is a response to what you shared:
I'm sorry you're feeling this way. Your feelings matter, and you deserve to be heard.
```

## 🧠 How the Prototype Classifies Responses

The program looks for a limited set of English words and phrases. Difficult-feeling and safety-related terms are checked before positive terms. This is a **basic rule-based demonstration**, not true language understanding.

It can misunderstand context, miss words it does not recognize, or misread negation (for example, “I am not sad”). Do not rely on it to decide whether a child is safe.

## 📁 Project Files

```text
PROJECT-SHANTHI/
├── main.c       # C source code
├── README.md    # Project overview and instructions
└── .gitignore   # Excludes generated data and executable files
```

When the program saves its first notification, it creates `sense_records.dat` in its working folder. This is local binary data. The `.gitignore` file excludes it, along with compiled executables, from Git by default.

## 🛡️ Important Safety and Privacy Note

> **SENSE is an educational prototype—not a medical, psychological, or crisis-assessment tool.** Its keyword rules are limited and may be wrong. It does not replace support from a trusted adult or qualified professional. If someone is in immediate danger, tell a trusted adult and contact local emergency services.

The program does not provide accounts, encryption, or secure multi-user storage. Do not commit real or sensitive notification data to a public repository.

## 🔮 Future Improvements

- Add Tamil and other language support with careful testing.
- Improve the keyword rules and add a broader test suite.
- Design secure storage, privacy controls, and an appropriate adult-support workflow.

---

<div align="center">

**Academic mini project · Programming in C**  
Built to demonstrate functions, structures, arrays, string handling, conditionals, date/time, and file handling.

</div>
