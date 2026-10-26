# 📅 C-Based Event Management System

A lightweight, terminal-based Event Management System built in C utilizing file handling for persistent data storage. The application automates event creation, participant registration, venue allocation with automated scheduling conflict detection, and feedback collection.

---

## 🚀 Key Features

* **Event Management:** Create, update, delete, and view events defined by unique titles, descriptions, dates, times, and venues.
* **Participant Registration:** Register participants for specific events and generate confirmation records.
* **Scheduling Conflict & Venue Allocation:** Detect time and location overlaps automatically to prevent double-booking venues.
* **Feedback System:** Collect and store post-event ratings and participant feedback.
* **Persistent File Handling:** All data (events, registrations, feedback) persists locally across program runs using structured text/binary files.

---

## 🛠️ Tech Stack & Tools

* **Language:** C (C99 standard or higher)
* **Storage:** C File I/O (`fopen`, `fwrite`, `fread`, `fprintf`, `fscanf`)
* **Environment:** GCC / Clang / MSVC
* **IDE & VCS:** Visual Studio Code, Git, GitHub, Slack, Trello

---
## 👥 Collaborators

* [RATUL HASAN RIAD](https://github.com/ratul-hr)
* [rasakib21](https://github.com/rasakib21)
* [sadikunnahin](https://github.com/sadikunnahin)
* [ovikrahman321](https://github.com/ovikrahman321)
* [Khandakar Rita Akter](https://github.com/kritaakter-ux)

---
## 👥 Mentor

* [Mehedi H. Faysal](https://github.com/mahdibuilds)

## 📁 Project Architecture

```text
Event-management-system/
├── include/            # Header files (.h)
│   ├── event.h         # Event structure & function declarations
│   ├── registration.h  # Participant registration module
│   ├── feedback.h      # Feedback collection module
│   └── utils.h         # Conflict detection & helper functions
├── src/                # Source code files (.c)
│   ├── main.c          # Main menu driver & CLI loop
│   ├── event.c         # Event CRUD implementation
│   ├── registration.c  # Registration logic
│   ├── feedback.c      # Feedback handling
│   └── utils.c         # Scheduling conflict detection logic
├── data/               # Persistent storage files
│   ├── events.txt      # Event records
│   ├── users.txt       # Participant details
│   └── feedback.txt    # Feedback records
├── .gitignore          # Excludes compiled binaries (.exe, .o)
├── LICENSE             # MIT License
└── README.md           # Documentation
