# Ride-Sharing Dispatch & Fare Engine (Mini Uber)

## 1. Problem Statement
Build a modular, terminal-based **Ride-Sharing Dispatch & Fare Engine** in C++ that simulates how real ride-hailing backends work:
- Riders have wallets with strict balance protection (never negative, no invalid deductions).
- Riders and Drivers exist at 2D map coordinates (`Location`) so distance can be measured.
- Drivers operate different vehicle types (`Bike`, `Sedan`, `SUV`), each with its own fare rules.
- The system must match a Rider with the nearest available Driver, calculate trip fares dynamically (e.g., Standard vs. Surge pricing), process payment, update availability, and generate a trip receipt.
- The architecture must allow adding new vehicle types or pricing rules **without rewriting** the core dispatch loop.

---

## 2. Solution Notes (OOP Chain Architecture)
Each OOP concept solves one concrete architectural need in sequence:

1. **Encapsulation (`Rider`, `Location`)**
   - Protect internal state (`walletBalance_`, coordinates) behind validated public methods.
2. **Modular File Structure (`.hpp` / `.cpp`)**
   - Separate class declarations (interface) from definitions (implementation) so the project scales cleanly.
3. **Composition (`Driver` has a `Location` & `Vehicle`; `Trip` has a `Rider` & `Driver`)**
   - Build complex entities by combining smaller focused objects ("has-a" relationships).
4. **Inheritance (`Vehicle` -> `Bike`, `Sedan`, `SUV`)**
   - Share common driver/vehicle fields once in a base class while specializing rates and capacities in derived classes ("is-a" relationships).
5. **Abstraction & Polymorphism (`PricingStrategy`, `virtual`, `override`)**
   - Define abstract interfaces so `DispatchService` computes fares (`strategy->calculateFare(...)`) and dispatches vehicles without hardcoded `if/else` type checks.
6. **RAII & Smart Pointers (`std::unique_ptr`) + Error Handling**
   - Guarantee zero memory leaks for polymorphic objects and handle edge cases (e.g., no drivers available, low wallet balance) cleanly.
