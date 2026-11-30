# Deep Dive: Pointers, `virtual`, `override`, and `virtual ~Vehicle()`

Step-by-step examples from our Ride-Sharing project (`Vehicle` and `Bike`).

---

## 1. Pointers (`*`, `&`, `->`) in Plain English

Think of computer memory like houses on a street:
- `Bike myBike("KA-01");` builds the **actual house** in memory (say, at address `0x100`).
- A **pointer** is NOT the house—it is just a **paper slip with the address `0x100` written on it**.

| Symbol | Example | Meaning |
| :--- | :--- | :--- |
| **`*`** (next to a type) | `Vehicle* v` | `v` is a pointer (holds an address of a `Vehicle`, not the object itself). |
| **`&`** (in front of a variable) | `&myBike` | Gives the memory address of `myBike` (e.g., `0x100`). |
| **`->`** (on a pointer) | `v->getType()` | Follow the address in `v` to the real object and call `getType()`. |

*(Contrast: on a normal object you use `.` like `myBike.getType()`; on a pointer you use `->` like `v->getType()`.)*

---

## 2. `virtual` — Check the Real Object, Not Just the Pointer Label

```cpp
Bike myBike("KA-01");       // Actual Bike house at address 0x100
Vehicle* v = &myBike;       // Address slip labeled "Vehicle*" holding 0x100

std::cout << v->getType();
```

- **WITHOUT `virtual`** in `Vehicle.hpp`:
  C++ only reads the **label on the slip (`Vehicle*`)** and ignores what is actually at `0x100` -> prints **`"Vehicle"`**.
- **WITH `virtual`** (`virtual std::string getType() const;`):
  C++ walks to `0x100`, sees `myBike` is really a `Bike`, and runs `Bike::getType()` -> prints **`"Bike"`**.

---

## 3. `override` — The Typo-Catcher

Even without writing `override`, `Bike` works if you spell everything identically.
`override` protects you from silent typos—for example, accidentally writing lowercase `t` in **`gettype()`**:

- **WITHOUT `override` (Silent Bug!):**
  ```cpp
  // Inside Bike:
  std::string gettype() const;   // Oops! Lowercase 't'
  ```
  C++ gives **no error**—it assumes `Bike` just added a separate new method called `gettype()`, while keeping `Vehicle`'s `getType()`. Then `v->getType()` prints `"Vehicle"` instead of `"Bike"`!

- **WITH `override` (Compiler Catches It!):**
  ```cpp
  // Inside Bike:
  std::string gettype() const override;   // COMPILER ERROR!
  ```
  `override` tells the compiler: *"Check that `Vehicle` actually has a matching `virtual` method—stop the build if I misspelled anything!"*

---

## 4. `virtual ~Vehicle() = default;` — Safe Cleanup Without Leaks

- **`~Vehicle()`** is the **destructor**: runs automatically when an object is destroyed (freeing members like `std::string licensePlate_`).
- **`= default;`** tells the compiler: *"Generate the standard automatic cleanup; I don't need custom code here, just make it `virtual`."*

### Why `virtual` on `~Vehicle()` Matters
Imagine `Bike` adds its own extra data (`std::string helmetBrand_;`), and we delete it through a `Vehicle*` pointer:
```cpp
Vehicle* v = new Bike("KA-01");
delete v;
```
- **WITHOUT `virtual` (`~Vehicle() = default;`):**
  C++ sees only `Vehicle*`, runs `~Vehicle()`, and **skips `~Bike()`** -> `helmetBrand_` is **never freed (Memory Leak!)**.
- **WITH `virtual` (`virtual ~Vehicle() = default;`):**
  1. Runs **`~Bike()` first** -> frees `helmetBrand_`.
  2. Runs **`~Vehicle()` second** -> frees `licensePlate_`.
  **Zero leaks!**
