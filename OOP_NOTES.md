# OOP in C++ — Project Notes (Ride-Sharing Dispatch Engine)

This file tracks every concept we learn step by step as we build the project described in [DESIGN.md](./DESIGN.md).

---

## Step 0: Minimal Entry Point (`main.cpp`)

### What we built
A clean `main.cpp` containing **only** `main()`—an interactive CLI shell with no business logic or classes yet.

### Why we wrote it this way
1. **Explicit `std::` (no `using namespace std;`)**: Industry standard C++ avoids polluting the global namespace so names never collide as we add classes across files.
2. **Thin `main()`**: `main()` should only start the app and route user input—all real domain rules (`Rider`, `Driver`, `Vehicle`, `Trip`) will live in dedicated classes.
3. **Stream-safe input (`if (!(std::cin >> choice) || choice == 1)`)**: Guards against non-numeric input so the `while (true)` loop exits cleanly instead of spinning forever.
4. **`'\n'` over `std::endl`**: Prints a newline without forcing an unnecessary output buffer flush every time.

---

## Step 1: Classes, Objects, and Encapsulation (`Rider`)

### What problem did we solve?
A rider has a `name` and a `walletBalance`. If these were raw variables in `main()`, any bug could set a negative balance or deduct money the rider doesn't have.

### Core Concepts
- **Class (`class Rider`)**: Blueprint bundling the rider's data (`name_`, `walletBalance_`) with the only valid ways to change it (`addFunds`, `payFare`).
- **Object (`Rider rider(...)`)**: A concrete rider instance in memory created from the `Rider` blueprint.
- **Encapsulation (`private` vs `public`)**: Hiding data under `private:` so external code cannot corrupt it, while exposing a safe `public:` interface.
- **Invariant**: A rule that must *always* remain true—here, `walletBalance_ >= 0.0` at creation and after every operation.

### Why We Wrote It This Way
1. **Trailing underscore (`name_`, `walletBalance_`)**: Industry C++ convention to distinguish private member fields from function parameters (`name`, `amount`, `fare`).
2. **Member initializer list (`: name_(name), walletBalance_(...)`)**: Constructs members directly with their initial values instead of creating empty defaults first and overwriting them later.
3. **Validation inside methods (`addFunds`, `payFare`)**: Negative inputs are ignored, and `payFare` returns `bool` (`false` if insufficient funds) rather than letting the balance go negative.
4. **Pass by `const&` (`const std::string& name`)**: Reads the caller's string without copying it.
5. **`const` getters (`getName() const`, `getWalletBalance() const`)**: Compiler-checked promise that these methods only inspect state and never modify the `Rider`. (See the separate deep dive in [CONST_NOTES.md](./CONST_NOTES.md).)

---

## Step 2: Value Objects & Object Interaction (`Location`)

### What problem did we solve?
To match a rider with the nearest driver and calculate trip fares, our app needs 2D map coordinates and a clean way to compute distance—without scattering `x1, y1, x2, y2` math across `main()`.

### Core Concepts
- **Value Object (`Location`)**: A small class representing a value (like coordinates, money, or a date) rather than an identity like a `Rider`.
- **Object-to-Object Interaction (`pickup.distanceTo(dropoff)`)**: One `Location` object computes its Euclidean distance to another `Location` object.
- **Class-level access (`private`)**: Inside `Location::distanceTo`, `this` object can read `other.x_` and `other.y_` because `private` restricts access *outside the `Location` class*, not between two `Location` instances.

### Why We Wrote It This Way
1. **Default constructor arguments (`Location(double x = 0.0, double y = 0.0)`)**: Lets us create `Location()` at `(0, 0)` OR `Location(3.0, 4.0)` using a single constructor.
2. **`const Location& other` parameter**: Passes `dropoff` by read-only reference—zero copy and guaranteed not to modify `dropoff`.
3. **Right `const` on `distanceTo(...) const`**: Promises that calling `pickup.distanceTo(dropoff)` will not modify `pickup` either.
4. **Domain math lives in `Location`, not `main()`**: `main()` simply asks `pickup.distanceTo(dropoff)` instead of repeating `sqrt((x2-x1)^2 + (y2-y1)^2)` everywhere.

---

## Step 3: Modular File Structure (`.hpp` Interface vs. `.cpp` Implementation)

### What problem did we solve?
`main.cpp` was already nearing 100 lines with just two classes. Before adding `Driver`, `Vehicle`, `PricingStrategy`, `Trip`, and `DispatchService`, keeping everything in one file becomes unreadable and forces full recompilation on every small change.

### Core Concepts
- **Header file (`.hpp`) — The Menu / Contract**: Declares *what* a class has and *what* it can do (method signatures), hiding *how* it works.
- **Source file (`.cpp`) — The Kitchen / Implementation**: Defines the actual method bodies using the scope resolution operator (`ClassName::methodName`).
- **`#pragma once` (Header Guard)**: Prevents the compiler from pasting the same `.hpp` file twice if multiple files `#include` it.

### Why We Wrote It This Way
1. **Include own header first (`#include "Location.hpp"` at line 1 of `Location.cpp`)**: Industry check guaranteeing the header compiles cleanly on its own without hidden dependencies.
2. **Minimal includes in headers**: `<cmath>` lives in `Location.cpp`, not `Location.hpp`—other files using `Location` don't pay to parse `<cmath>`.
3. **Default arguments stay in the `.hpp` only**: `Location(double x = 0.0, double y = 0.0);` is written in `Location.hpp`, and omitted in `Location.cpp` (`Location::Location(double x, double y)`), because C++ forbids repeating default values in both places.
4. **Multi-file compilation**: Every `.cpp` translation unit is compiled and linked together: `g++ -std=c++17 -Wall -Wextra -Wpedantic main.cpp Location.cpp Rider.cpp -o rideshare.exe`.

#### Deep Dive: How `#pragma once` Works

1. **`#include` is literal copy-paste**:
   Before compiling, the C++ preprocessor replaces every `#include "File.hpp"` line by literally copy-pasting the entire text of `File.hpp` into that spot.

2. **The double-paste problem without `#pragma once`**:
   In our Ride-Sharing project:
   - `Driver.hpp` needs `#include "Location.hpp"` (a driver has a location).
   - `Trip.hpp` needs `#include "Driver.hpp"` **and** `#include "Location.hpp"` (a trip has a driver + pickup/dropoff locations).

   When `main.cpp` includes `Trip.hpp`, the preprocessor pastes `Location.hpp` twice:
   ```cpp
   class Location { ... }; // pasted via Driver.hpp
   class Location { ... }; // pasted again via Trip.hpp -> ERROR: redefinition of 'class Location'!
   ```

3. **How `#pragma once` fixes it**:
   Putting `#pragma once` on line 1 of a `.hpp` file tells the compiler:
   > *"Remember this header file. If I ask to `#include` it again while compiling the same `.cpp` file, skip it completely."*

   So `Location.hpp` is pasted **only once**, and any duplicate `#include` is ignored safely.

4. **`#pragma once` vs. Classic `#ifndef` Include Guards**:
   In older or strict cross-compiler C++ codebases, you may see this 3-line classic guard instead:
   ```cpp
   #ifndef RIDER_HPP
   #define RIDER_HPP
   // ... class Rider ...
   #endif
   ```
   Both solve the same problem. Modern C++ projects usually prefer `#pragma once` because it is shorter, avoids macro-naming typos, and is supported by GCC, Clang, and MSVC.

---

## Step 4: Composition — "Has-a" Relationship (`Driver`)

### What problem did we solve?
A driver needs a map position and availability status. Instead of copying `double x_; double y_;` and distance math inside `Driver`, we embed a `Location` object directly inside `Driver`.

### Core Concepts
- **Composition ("Has-a")**: Building a complex class by storing objects of simpler classes as member variables (`Driver` **has a** `Location`).
- **Code Reuse without Duplication**: `Driver` gets all of `Location`'s coordinate safety and `distanceTo()` math automatically.

### Why We Wrote It This Way
1. **`#include "Location.hpp"` inside `Driver.hpp`**: `Driver` holds a `Location location_;` member directly by value, so the compiler must know `Location`'s exact size from `Location.hpp`.
2. **Default `isAvailable_(true)` in initializer list**: Every newly registered driver starts ready for dispatch without needing a redundant parameter.
3. **`const Location& getLocation() const`**: Returns a read-only reference to the driver's internal `Location`, so callers can call `driver.getLocation().distanceTo(pickup)` without copying `Location` or modifying the driver's position directly.
4. **Controlled state updates (`updateLocation`, `setAvailable`)**: Driver location and availability only change through explicit methods.

#### Deep Dive: Method Chaining (`driver.getLocation().distanceTo(pickup)`)
This expression evaluates **left to right** in two steps:
1. `driver.getLocation()` runs on `Driver` and returns a **`const Location&`** (Vikram's location).
2. `.distanceTo(pickup)` immediately runs on that returned `Location` object.

It is simply a shorter way of writing:
```cpp
const Location& driverLoc = driver.getLocation(); // Step 1
double km = driverLoc.distanceTo(pickup);         // Step 2
```
> **Why `const` matters here:** Step 1 returns a **read-only** `const Location&`, so Step 2 only compiles because `distanceTo(...) const` has **right `const`** (promising not to modify `driverLoc`).

---

## Step 5: Inheritance — "Is-a" Relationship (`Vehicle` -> `Bike`, `Sedan`, `SUV`)

### What problem did we solve?
Drivers operate different vehicle categories (`Bike`, `Sedan`, `SUV`). All three share a `licensePlate_`, `baseFare_`, `perKmRate_`, and `calculateFare(distanceKm)` logic. Copy-pasting those fields and methods into three separate classes creates maintenance bugs.

### Core Concepts
- **Inheritance (`class Bike : public Vehicle`)**: Creates an **"is-a"** relationship—a `Bike` *is a* `Vehicle`, a `Sedan` *is a* `Vehicle`, and an `SUV` *is a* `Vehicle`.
- **Base Class (`Vehicle`) & Derived Classes (`Bike`, `Sedan`, `SUV`)**: Common data and `calculateFare()` live once in `Vehicle`; specialized behavior (`getType()`) lives in each derived class.
- **Constructor Chaining (`: Vehicle(licensePlate, 20.0, 8.0)`)**: The derived class passes vehicle-specific rates up to the base class constructor.

### Why We Wrote It This Way
1. **Keep base data `private:` (not `protected:`)**: Even subclasses shouldn't mutate `baseFare_` or `perKmRate_` arbitrarily; they pass validated values through `Vehicle`'s constructor.
2. **`explicit` single-argument constructors (`explicit Bike(...)`)**: Industry C++ habit preventing accidental silent conversions from `"KA-01"` into a `Bike` object where a `Bike` wasn't asked for.
3. **`virtual ~Vehicle() = default;`**: Prepares `Vehicle` as a safe base class so deleting a `Bike`/`Sedan` through a `Vehicle*` (or `std::unique_ptr<Vehicle>` in Step 6) cleans up properly without memory leaks.
4. **`virtual` + `override` on `getType()`**: Marks `getType()` as customizable per subclass; `override` asks the compiler to verify we actually matched the base signature.

#### Deep Dive: Step 5 C++ Keywords Explained

1. **`explicit` (on 1-argument constructors like `explicit Bike(const std::string&)`):**
   - Without `explicit`, C++ lets a single-argument constructor silently convert a `std::string` into a `Bike` wherever a `Bike` is expected (e.g., `park(std::string("KA-01"))`).
   - `explicit` forbids silent conversions—callers must write `Bike("KA-01")` intentionally.

2. **`virtual ~Vehicle() = default;` (Virtual Destructor):**
   - `~Vehicle()` is the destructor (runs when an object is destroyed); `= default;` tells the compiler to generate the standard destructor automatically.
   - Making it `virtual` ensures that deleting a `Bike` or `SUV` through a `Vehicle*` / `std::unique_ptr<Vehicle>` runs the **derived destructor first**, then `~Vehicle()`, preventing memory leaks (Undefined Behavior without it).

3. **`virtual` vs. `override` (`getType() const override`):**
   - `virtual` in `Vehicle` tells C++: *"If someone calls `getType()` via a `Vehicle*` pointing to a `Bike`, run `Bike::getType()` instead of `Vehicle::getType()`."*
   - `override` in `Bike` is a compile-time safety check: if you accidentally mistype the signature (like forgetting `const`), the compiler throws an error instead of silently creating an unrelated function.

4. **`private:` + Constructor Chaining (`: Vehicle(plate, 20.0, 8.0)`) vs. `protected:`:**
   - Making `baseFare_` `protected` would let subclasses bypass `Vehicle`'s validation (`>= 0.0`). Keeping it `private` and passing values up via `: Vehicle(...)` protects `Vehicle`'s invariants forever.






