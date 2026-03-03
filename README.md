# QuakeAssist - Disaster Response Simulator 🚨🏥

A C++11 emergency coordination prototype designed to simulate post-earthquake crisis operations. The system dynamically manages incoming crisis reports (Supply and Rescue requests), evaluates their emergency levels, and assigns them to available field teams based on strict workload capacities.

## 📝 Project Overview

This project was developed to deeply explore fundamental **Data Structures** and **Dynamic Memory Management** in C++. It deliberately avoids standard template libraries (STL) for its core mechanics, instead relying on custom-built **Dynamic Array-Based Queues** and **Dynamic Array-Based Stacks** managed entirely through manual allocation (`new`/`delete`).

### Core Mechanics:
- **Dual Queue System:** - `SUPPLY` requests (food, water, medicine) and `RESCUE` requests (trapped people, evacuations) are stored in separate custom `RequestQueue` structures.
- **Dynamic Prioritization:** Each request calculates its own emergency score dynamically (e.g., based on the number of people at risk or the amount of supplies needed multiplied by an emergency multiplier).
- **Mission Stacking & Assignment:** The system compares the top requests from both queues and assigns the most critical one to a field team. Missions are pushed onto a team's custom `MissionStack`.
- **Intelligent Rollback Mechanism:** If assigning a new mission exceeds a team's `maxLoadCapacity`, the system automatically triggers a rollback. The team's current mission stack is popped, and all requests are safely returned to their respective queues in the correct order to prevent data loss.

## 🚀 Technical Features

- **Custom Data Structures:** Implements `MissionStack` and `RequestQueue` from scratch, including custom dynamic resizing (capacity doubling) algorithms.
- **Memory Safety:** Strict adherence to memory management principles in C++ to prevent memory leaks, utilizing custom destructors and carefully handling deep logic without memory corruption.
- **Command-Driven File I/O:** Driven by a robust parsing engine (`QuakeAssistController`) that reads commands like `INIT_TEAMS`, `ADD_SUPPLY`, `HANDLE_EMERGENCY`, and `DISPATCH_TEAM` in real-time.

## 🛠️ Installation & Usage

1. **Clone the repository:**

```bash
git clone [https://github.com/Afra-Topcu/Quake-Assist-System.git](https://github.com/Afra-Topcu/Quake-Assist-System.git)
```

2. **Compile the project:**
Navigate to the project directory and compile all `.cpp` files using a C++11 compatible compiler:

```bash
g++ -std=c++11 *.cpp -o quake_assist
```

3. **Run the simulation:**
You can run the executable and feed it an input text file containing the commands:

```bash
./quake_assist < input.txt > output.txt
```

## 📊 Example Output

When an emergency is handled and a team is dispatched, the system outputs the stack state:

```text
Team 1 assigned 3 requests (1 SUPPLY, 2 RESCUE), total workload 79.
TEAM 1 STACK:
R203 HATAY 8 HIGH 4
R202 ERZINCAN 5 HIGH 5
S103 HATAY FOOD 40 5
System cleared.
```

---

*Developed as a Computer Engineering student at Hacettepe University.*