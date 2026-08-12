# 🔫 Counter 1.7

**Course:** Intermediate Programming / OOP  
**Language:** C++  
**Platform:** Windows Console

A console-based multiplayer-style game inspired by **Counter-Strike 1.6**, implemented from scratch using modern C++ features and solid object-oriented design.

The project focuses on proper class hierarchy, smart pointers, a custom data structure, the Singleton pattern, file-based user persistence, and basic game mechanics (teams, weapons, maps, health/armor/money).

---

## 1. Features

- **Team-based gameplay**: Counter-Terrorists (CT) vs Terrorists
- **Player system** with health, armor, money, alive status, and AI/human flag
- **Weapon system** (AK-47, M4A1, AWP, Pistol) with ammo, price, and power
- **Custom Rotating Linked List** for managing a player’s guns (using `shared_ptr` / `weak_ptr`)
- **Game maps** with name, designer, and condition
- **Login / Sign-up** system with password hashing and file storage (`data.txt`)
- **GameManager** implemented as a **Singleton**
- **Menu & Settings** system
- Extensive use of **smart pointers** (`unique_ptr`, `shared_ptr`, `weak_ptr`)
- Unit tests for core classes (Player, CT, Terrorist, …)

---

## 2. Class Hierarchy & Design

```
Player (base)
├── CT          (has defuse kit, bomb disposal ability)
└── Terrorist   (has bomb, planted bomb status)

Gun             (ammo, price, type, power)
GameMap         (name, designer, condition)
IDguns          (custom rotating linked list of GunType)
GameManager     (Singleton – manages teams and match)
Enterance       (login / sign-up)
MenuManager
Setting
```

### Notable Design Choices

| Concept                    | Implementation                              |
|---------------------------|---------------------------------------------|
| Inheritance               | `CT` and `Terrorist` extend `Player`        |
| Custom Data Structure     | Rotating Linked List (`Node` + `IDguns`)    |
| Smart Pointers            | `unique_ptr`, `shared_ptr`, `weak_ptr`      |
| Creational Pattern        | Singleton (`GameManager`)                   |
| Persistence               | File-based user accounts + password hash    |
| Rule of Five / Move       | Copy & move constructors implemented        |

---

## 3. Project Structure

```text
.
├── main.cpp                 # Entry point + unit tests
├── AllHeader.h              # Central include file
├── Player.h / Player.cpp
├── CT.h / CT.cpp
├── Terrorist.h / Terrorist.cpp
├── Gun.h / Gun.cpp
├── GameMap.h / GameMap.cpp
├── RotatingLinkList.h / RotatingLinkList.cpp
├── GameManager.h / GameManager.cpp
├── Enterance.h / Enterance.cpp   # Login & Sign-up
├── MenuManager.h / MenuManager.cpp
├── Setting.h / Setting.cpp
├── guid.h
├── data.txt                 # User data (generated)
└── README.md
```

---

## 4. How to Build & Run

### Requirements
- Windows
- MinGW-w64 or MSVC (g++ recommended)
- C++17 or later

### Compile
```bash
g++ -std=c++17 *.cpp -o counter17.exe
```

### Run
```bash
./counter17.exe
```

> **Note:** The current `main.cpp` contains unit tests.  
> To run the actual game flow, uncomment the original `main()` that calls `Enterance::enter(...)` and comment out the test `main()`.

---

## 5. Core Mechanics (Summary)

- Players have health, armor, money, and a list of guns
- CTs can carry a defuse kit
- Terrorists can carry and plant the bomb
- Guns have different power levels and prices
- GameManager calculates player power and applies damage
- Users can register and log in; credentials are stored in `data.txt` with hashed passwords

---

## 6. Technical Highlights for Reviewers

- Proper use of **inheritance** and polymorphism
- Custom **linked-list** data structure with smart pointers
- **Singleton** pattern for the game manager
- Move semantics and Rule of Five considerations
- Basic authentication with hashing
- Separation of concerns across multiple classes

---

## 7. Author

**Fatemeh Almasi**  
Intermediate Programming / OOP Mini-Project

---

## 8. License

Educational use only.
