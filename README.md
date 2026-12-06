# PROJECT - SHANTHI

### SENSE — Emotional Wellbeing and Parent Support System

SENSE is a small, menu-driven C console project for a daily emotional check-in. It uses a simple keyword-based rule system to display an encouraging response. When a response matches a “Needs Support” keyword, the program saves a general notification for the parent interface without saving the child's actual response.

> **Important:** SENSE is an educational prototype, not a medical or mental-health diagnostic tool. Keyword matching can misunderstand context. It does not replace a conversation with a trusted adult or help from a qualified professional. If a child is in immediate danger, contact a trusted adult or local emergency services directly.

## Features

- Child daily check-in through the console.
- Basic response categories: Positive, Neutral, and Needs Support.
- Supportive messages based on the detected category.
- Parent menu to view notifications and see the total count.
- Notifications include a generated ID, date/time, status, and general message.
- The child's free-text response is analyzed in memory and is **not written to the notification file**.

## Requirements

- A C compiler such as GCC or Clang.
- A terminal or command prompt.

The program uses standard C library features and can be built as C11.

## Compile and run

### Linux / macOS

```bash
gcc -std=c11 -Wall -Wextra -pedantic main.c -o sense
./sense
```

### Windows with MinGW-w64

```bash
gcc -std=c11 -Wall -Wextra -pedantic main.c -o sense.exe
sense.exe
```

You can also open `main.c` in Code::Blocks or Visual Studio Code and build it with a GCC-compatible compiler.

## How to use

1. Choose **1. Child Daily Check-in** and enter a short description of the day.
2. SENSE displays a message based on simple keywords.
3. If a difficult-day keyword is found, a general parent notification is appended to `sense_records.dat` in the program's current working directory.
4. Choose **2. Parent Application** to view notifications or the total notification count.
5. Choose **3. Exit** to close the program.

The data file is created automatically the first time a notification is saved. It is a local binary file and is not a plain-text document.

## Keyword rules

The prototype currently checks for these English keyword fragments:

- **Needs Support:** `sad`, 
