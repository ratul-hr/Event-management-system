<div align="center">

# 📅 C-BASED EVENT MANAGEMENT SYSTEM

<img src="https://capsule-render.vercel.app/api?type=waving&color=gradient&customColorList=6,11,20&height=120&section=header&text=Event%20Management%20System&fontSize=32&fontColor=ffffff&animation=fadeIn&fontAlignY=38" width="100%" />

[![C99 Standard](https://img.shields.io/badge/Language-C99-blue.svg?style=for-the-badge&logo=c&logoColor=white)](https://en.wikipedia.org/wiki/C99)
[![Storage](https://img.shields.io/badge/Storage-File%20I%2F%20O-orange.svg?style=for-the-badge&logo=files&logoColor=white)](https://en.wikipedia.org/wiki/C_file_input/output)
[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg?style=for-the-badge)](LICENSE)
[![Maintenance](https://img.shields.io/badge/Maintained%3F-yes-green.svg?style=for-the-badge)]()

*A high-performance, terminal-driven event coordination and scheduling platform built in pure C utilizing persistent local file handling.*

</div>

---

## ⚡ Key Features

<table>
  <tr>
    <td width="50%">
      <h3>🏢 Event Control Center</h3>
      <p>Seamlessly create, update, delete, and browse events structured with unique metadata, timestamps, and target venues.</p>
    </td>
    <td width="50%">
      <h3>📝 Participant Registration</h3>
      <p>Register attendees dynamically, track seating limits, and instantly issue confirmation reference numbers.</p>
    </td>
  </tr>
  <tr>
    <td width="50%">
      <h3>🛡️ Smart Conflict Detection</h3>
      <p>Automated scheduling algorithms scan active venue allocations to eliminate double-booking overlaps in real time.</p>
    </td>
    <td width="50%">
      <h3>📊 Feedback & Review Pipeline</h3>
      <p>Collect participant ratings and post-event feedback to measure engagement and improve future event planning.</p>
    </td>
  </tr>
  <tr>
    <td colspan="2" align="center">
      <h3>💾 Persistent Local Storage</h3>
      <p>Zero-database setup! All data safely persists across local program executions using robust structured File I/O workflows.</p>
    </td>
  </tr>
</table>

---

## 🛠️ Tech Stack & Tools

* **Core Language:** `C (C99 Standard)`
* **Data Persistence:** Native C File I/O (`fopen`, `fwrite`, `fread`, `fprintf`, `fscanf`)
* **Compilation Target:** `GCC` / `Clang` / `MSVC`
* **Development Environment:** Visual Studio Code, Git, GitHub, Slack, Trello

---
## 👥 Collaborators
* [RATUL HASAN RIAD](https://github.com/ratul-hr)
* [ovikrahman321](https://github.com/ovikrahman321)
* [Khandakar Rita](https://github.com/kritaakter-ux)

---
## 👥 Mentor

* [Mehedi H. Faysal](https://github.com/mahdibuilds)

---

## 🚀 Getting Started & Installation

Follow these instructions to get a copy of the project up and running on your local machine for development and testing purposes.

### Prerequisites
Make sure you have a C compiler installed on your system:
* **Windows:** MinGW-w64 or MSVC via Visual Studio Code
* **Linux (Ubuntu/Debian):** `sudo apt install build-essential`
* **macOS:** Xcode Command Line Tools (`xcode-select --install`)

### Cloning the Repository
```bash
git clone [https://github.com/ratul-hr/Event-management-system.git](https://github.com/ratul-hr/Event-management-system.git)
cd Event-management-system

Event-management-system/
├── 📂 include/              # Header declarations (.h)
│   ├── 📄 event.h           # Event data structures & CRUD prototypes
│   ├── 📄 registration.h    # Participant registration module specs
│   ├── 📄 feedback.h        # Feedback collection module prototypes
│   └── 📄 utils.h           # Conflict detection & helper algorithms
├── 📂 src/                  # Implementation source code (.c)
│   ├── 📄 main.c            # CLI main menu loop & controller driver
│   ├── 📄 event.c           # Event management execution logic
│   ├── 📄 registration.c    # Participant registration logic
│   ├── 📄 feedback.c        # Feedback handling engine
│   └── 📄 utils.c           # Automated scheduling collision handler
├── 📂 data/                 # Persistent local flat-file storage
│   ├── 📄 events.txt        # Stored event records
│   ├── 📄 users.txt         # Registered participant database
│   └── 📄 feedback.txt      # Collected review and rating logs
├── 📄 .gitignore            # Excludes binaries and system trash (.exe, .o)
├── 📄 LICENSE               # MIT Open Source License
└── 📄 README.md             # Project documentation

