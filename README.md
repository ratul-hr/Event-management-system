<!-- ================= ANIMATED HEADER ================= -->

<div align="center">

<img src="https://capsule-render.vercel.app/api?type=waving&color=0:0F2027,50:203A43,100:2C5364&height=200&section=header&text=EVENT%20MANAGEMENT%20SYSTEM&fontSize=35&fontColor=ffffff&animation=fadeIn&fontAlignY=38&desc=A%20C-Based%20Event%20Management%20Application&descAlignY=58&descSize=16" width="100%"/>

<!-- TYPING ANIMATION -->

<a href="https://github.com/ratul-hr/Event-management-system">
<img src="https://readme-typing-svg.demolab.com?font=Fira+Code&weight=600&size=22&pause=1000&color=00D9FF&center=true&vCenter=true&width=650&lines=Welcome+to+Event+Management+System;Manage+Events+with+Ease;Register+Participants+Effortlessly;Detect+Scheduling+Conflicts+Automatically;Built+with+C+Programming+%E2%9D%A4" alt="Typing SVG" />
</a>

<br/>

<img src="https://img.shields.io/badge/Language-C-blue?style=for-the-badge&logo=c&logoColor=white"/>
<img src="https://img.shields.io/badge/Standard-C99-00599C?style=for-the-badge&logo=c&logoColor=white"/>
<img src="https://img.shields.io/badge/Platform-Windows%20Compatible-0078D4?style=for-the-badge&logo=windows&logoColor=white"/>
<img src="https://img.shields.io/badge/License-MIT-yellow?style=for-the-badge"/>

<br/><br/>

**A lightweight, terminal-based Event Management System built using C.**

Designed to simplify event organization, participant registration, venue allocation, scheduling, and feedback collection through an efficient command-line application.

</div>

---

## ✨ About The Project

The **C-Based Event Management System** is a collaborative software development project built using C99. It demonstrates practical applications of modular programming, file handling, data validation, and software engineering principles.

The application provides a centralized platform for managing events, handling participant registrations, detecting scheduling conflicts, controlling event capacity, and collecting participant feedback.

It uses a modular architecture with CSV-based persistent storage and a role-based authentication system to maintain organized records and support essential event management operations.

### 🎯 Project Objectives

- Simplify event creation and management.
- Maintain organized participant records.
- Prevent venue double-booking.
- Automatically detect scheduling conflicts.
- Collect and manage participant feedback.
- Apply practical software engineering concepts.

---

## 🚀 Key Features

<table>
<tr>
<td width="50%">

<h3 align="center">🔐 Authentication System</h3>
<p align="center">
User registration, login, password hashing, and role-based access control.
</p>

</td>
<td width="50%">

<h3 align="center">📅 Event Management</h3>
<p align="center">
Create, view, search, update, and delete events.
</p>

</td>
</tr>

<tr>
<td width="50%">

<h3 align="center">👥 Participant Registration</h3>
<p align="center">
Register users for events and manage their registrations.
</p>

</td>
<td width="50%">

<h3 align="center">🚫 Duplicate Prevention</h3>
<p align="center">
Prevent users from registering multiple times for the same event.
</p>

</td>
</tr>

<tr>
<td width="50%">

<h3 align="center">📊 Event Capacity Management</h3>
<p align="center">
Set participant limits and prevent registrations when an event reaches capacity.
</p>

</td>
<td width="50%">

<h3 align="center">⚡ Conflict Detection</h3>
<p align="center">
Detect overlapping schedules and venue conflicts.
</p>

</td>
</tr>

<tr>
<td width="50%">

<h3 align="center">🕒 Schedule Validation</h3>
<p align="center">
Validate dates and times and prevent scheduling events in the past.
</p>

</td>
<td width="50%">

<h3 align="center">⭐ Feedback System</h3>
<p align="center">
Collect ratings and comments and calculate average event ratings.
</p>

</td>
</tr>

<tr>
<td colspan="2">

<h3 align="center">💾 CSV Data Storage</h3>
<p align="center">
Store users, events, registrations, and feedback in CSV files.
</p>

</td>
</tr>
</table>

---

## 🛠️ Technology Stack

<div align="center">

| Technology | Purpose |
|:---:|:---|
| <img src="https://skillicons.dev/icons?i=c" width="35"/> **C Programming** | Core application development |
| **C99** | Programming standard |
| <img src="https://skillicons.dev/icons?i=gcc" width="35"/> **GCC** | Compilation |
| <img src="https://skillicons.dev/icons?i=gcc" width="35"/> **CSV (Comma-Separated Values)** | Persistent data storage |
| <img src="https://skillicons.dev/icons?i=vscode" width="35"/> **Visual Studio Code** | Development environment |
| <img src="https://skillicons.dev/icons?i=git" width="35"/> **Git** | Version control |
| <img src="https://skillicons.dev/icons?i=github" width="35"/> **GitHub** | Repository hosting |
| <img src="https://skillicons.dev/icons?i=slack" width="35"/> **Slack** | Team communication |
| <img src="https://skillicons.dev/icons?i=trello" width="35"/> **Trello** | Project management |

</div>

---

## 📂 Project Architecture

The project follows a modular structure to maintain code organization, readability, and maintainability.

```text
Event-management-system/
├── 🗂️ include/                  # Header declarations (.h)
│   ├── 🛡️ auth.h                # Authentication declarations
│   ├── 🗓️ event.h               # Event data structures & CRUD prototypes
│   ├── 📝 registration.h        # Participant registration module specs
│   ├── 💭 feedback.h            # Feedback collection module prototypes
│   └── 🚩 conflict.h            # Conflict detection & helper algorithms
│ 
├── 🗂️ src/                      # Implementation source code (.c)
│   ├── 📄 main.c                # Main application menu and integration
│   ├── 🛡️ auth.c                # Authentication and account management
│   ├── 🗓️ event.c               # Event management and CRUD operations
│   ├── 📝 registration.c        # Event registration management
│   ├── 💭 feedback.c            # Feedback handling engine
│   └── 🚩 conflict.c            # Automated scheduling collision handler
│ 
├── 🗂️ data/                     # Persistent CSV data storage
│   ├── 🗓️ events.csv            # Event records and capacity
│   ├── 📝 registrations.csv     # Participant registration records
│   ├── 🪪 users.csv             # User accounts and authentication data
│   └── 💭 feedback.csv          # Feedback comments and ratings
│
├── 🗂️ tests/                    # Individual module test programs
│   ├── 🕵🏻 test_auth.c           # Authentication testing
│   ├── 🕵🏻 test_conflict.c       # Conflict detection testing
│   ├── 🕵🏻 test_event.c          # Event CRUD testing
│   ├── 🕵🏻 test_feedback.c       # Feedback testing
│   └── 🕵🏻 test_registration.c   # Registration testing
│ 
├── 📑 .gitignore                # Excludes build artifacts and workspace files
├── 📑 LICENSE                   # MIT Open Source License
└── 📑 README.md                 # Project documentation
```

---
## 💾 Data Storage and Management

The system uses CSV (Comma-Separated Values) files for persistent data storage. Each major module maintains its own dataset, allowing information to remain available between application executions.

| File | Stored Information |
| :--- | :--- |
| `events.csv` | Event details, schedules, venues, and capacity |
| `users.csv` | User IDs, usernames, password hashes, and roles |
| `registrations.csv` | Registration IDs, event IDs, user IDs, and participant details |
| `feedback.csv` | Feedback IDs, event IDs, ratings, and comments |

> The application implements custom CSV parsing and writing functions to handle records, including quoted fields containing commas.

---

## ⚙️ Installation & Setup

Follow these steps to run the project locally.

### 1️⃣ Clone the Repository

```bash
git clone https://github.com/ratul-hr/Event-management-system.git
```

### 2️⃣ Navigate to the Project Directory

```bash
cd Event-management-system
```

### 3️⃣ Compile the Project

Make sure GCC is installed and available in your terminal.

```bash
mkdir -p build
gcc -std=c99 -Wall -Wextra -Wformat=2 -Iinclude src/main.c src/auth.c src/event.c src/conflict.c src/feedback.c src/registration.c -o build/event_management.exe -lbcrypt
```

### 4️⃣ Run the Application

**Windows (Git Bash):**

```bash
./build/event_management.exe
```

---

## 🧠 Core Programming Concepts

This project demonstrates several important concepts of C programming and software engineering.

- **Structures:** Organizing event and participant information.
- **Functions:** Dividing application operations into reusable functions.
- **File Handling:** Reading, writing, updating, and maintaining persistent records.
- **Pointers:** Managing data and memory efficiently.
- **Modular Programming:** Separating functionality into independent modules.
- **Conditional Logic:** Implementing validation and scheduling rules.
- **CRUD Operations:** Creating, reading, updating, and deleting records.
- **CSV Parsing:** Reading and processing comma-separated records, including quoted fields.
- **Data Validation:** Validating event dates, times, capacities, and user inputs.
- **Authentication:** Implementing password hashing and role-based access control.
- **File Rewriting:** Updating and deleting records using temporary files.
- **Scheduling Algorithms:** Detecting overlapping event schedules and venue conflicts.

---

## 👨‍👧‍👦 Collaborators

<div align="center">

<table>
<tr>
<td align="center" width="33%">

<a href="https://github.com/ratul-hr">
<img src="https://github.com/ratul-hr.png" width="100px;" alt="Ratul Hasan Riad"/>
<br/>
<b>RATUL HASAN RIAD</b>
</a>
<br/>
<sub>Team Leader</sub>

</td>

<td align="center" width="33%">

<a href="https://github.com/ovikrahman321">
<img src="https://github.com/ovikrahman321.png" width="100px;" alt="Ovik Rahman"/>
<br/>
<b>OVIK RAHMAN</b>
</a>
<br/>
<sub>Contributor</sub>

</td>

<td align="center" width="33%">

<a href="https://github.com/kritaakter">
<img src="https://github.com/kritaakter.png" width="100px;" alt="Khandakar Rita"/>
<br/>
<b>KHANDAKAR RITA</b>
</a>
<br/>
<sub>Contributor</sub>

</td>
</tr>
</table>

</div>

---

## 🎓 Project Mentor

<div align="center">

<a href="https://github.com/MehediHFaysal">
<img src="https://github.com/MehediHFaysal.png" width="110px;" alt="Mehedi H. Faysal"/>
<br/>
<b>Mehedi H. Faysal</b>
</a>

<br/>

<sub>Project Mentor</sub>

</div>

---

## 🌟 Future Improvements

Potential enhancements for future versions include:

- Interactive graphical user interface (GUI).
- Advanced event searching and filtering.
- Participant attendance tracking.
- Automated event reminders.
- Improved reporting and analytics.
- Enhanced data validation and security.
- Database integration for more scalable and structured data management.

---

## 📜 License

This project is distributed under the **MIT License**.

See the `LICENSE` file for more information.

---

<div align="center">

<h3>💙 Built with C, Creativity & Teamwork</h3>

**If you find this project interesting, consider giving it a ⭐!**

<img src="https://readme-typing-svg.demolab.com?font=Fira+Code&weight=500&size=16&pause=1500&color=00D9FF&center=true&vCenter=true&width=450&lines=Thank+you+for+visiting!;Happy+Coding!+%F0%9F%9A%80;Keep+Building.+Keep+Learning." alt="Footer Typing Animation"/>

<img src="https://capsule-render.vercel.app/api?type=waving&color=0:0F2027,50:203A43,100:2C5364&height=110&section=footer" width="100%"/>

</div>
