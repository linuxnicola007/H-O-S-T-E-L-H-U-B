# HostelHub — OOP Final Semester Project
**Team:** Muhammad Sadeeq | Ubaidullah | Sudais Ahmad  
**Program:** BS Artificial Intelligence (2025–2026)

---

## How to Compile & Run

### On Linux / Mac
```bash
g++ -std=c++17 -o hostelhub main.cpp
./hostelhub
```

### On Windows (MinGW)
```bash
g++ -std=c++17 -o hostelhub.exe main.cpp
hostelhub.exe
```

---

## Project Structure

| File | Purpose |
|------|---------|
| `Person.h` | Abstract base class (Encapsulation + Abstraction) |
| `Student.h` | Derived from Person (Inheritance + Polymorphism) |
| `Warden.h` | Derived from Person (Inheritance + Polymorphism) |
| `Room.h` | Entity class — tracks beds and occupancy |
| `Allocation.h` | Relationship class — links student to room |
| `HostelManager.h` | Controller / Facade — all business logic lives here |
| `main.cpp` | Entry point + interactive menu system |

---

## OOP Concepts Demonstrated

- **Encapsulation** — all attributes are `private`; accessed via getters/setters  
- **Inheritance** — `Person → Student` and `Person → Warden`  
- **Polymorphism** — `displayInfo()` and `getRole()` are virtual and overridden  
- **Abstraction** — `HostelManager` hides complex allocation logic behind a simple API  
- **Composition** — `HostelManager` owns all entity vectors internally  
