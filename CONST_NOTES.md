# Deep Dive: `const` in C++ Classes (Left `const` vs. Right `const`)

In `Rider`, you saw `const` appear in two different places:
```cpp
const std::string& getName() const { return name_; }
double getWalletBalance() const { return walletBalance_; }
```

They protect **two completely different things**.

---

## 1. Left `const` (Return Type): Protecting What Leaves the Method

| Method | Return Type | Why? |
| :--- | :--- | :--- |
| `const std::string& getName()` | Read-only **reference** | Avoids copying a potentially large string, while preventing the caller from doing `rider.getName() = "Hacked";`. |
| `double getWalletBalance()` | Plain **copy** (by value) | `double` is tiny (8 bytes), so returning a copy is cheap. Changing the returned copy cannot affect `rider.walletBalance_`, so `const double` isn't needed. |

---

## 2. Right `const` (Method Qualifier): Locking the Object Inside the Method

When `const` sits **at the far right after `()`**, it locks **the `Rider` object itself** (`name_` and `walletBalance_`) while that method runs.

Think of every method as having one of two modes:
- `void addFunds(double amount)` -> **Read-Write** (allowed to modify `walletBalance_`)
- `double getWalletBalance() const` -> **Read-Only** (NOT allowed to modify any member variable)

If you accidentally try to change a member inside a right-`const` method, the compiler catches it:
```cpp
double getWalletBalance() const {
    walletBalance_ = 0; // COMPILER ERROR: cannot modify member inside a const method
    return walletBalance_;
}
```

### Why Right `const` Matters: The "Look, Don't Touch" Rule
Suppose later in our Ride-Sharing app we write a helper function to print a receipt:
```cpp
// 'const Rider& r' means: "This function can ONLY LOOK at the rider, never edit it."
void printReceipt(const Rider& r) {
    std::cout << r.getWalletBalance();
}
```
- **Without right `const`** (`double getWalletBalance()`):
  The compiler says: *"Wait—`r` is read-only, and `getWalletBalance()` did NOT promise to be read-only. What if it changes `walletBalance_`?"* -> **Compiler Error!**
- **With right `const`** (`double getWalletBalance() const`):
  The compiler verifies that both `r` and `getWalletBalance()` are read-only -> **Compiles cleanly!**
- Meanwhile, calling `r.addFunds(50)` inside `printReceipt` is blocked by the compiler because `addFunds` has no right `const`.

---

## 3. One-Line Rule to Remember
> Put `const` after `()` on **every method that only reads data** (`getName()`, `getWalletBalance()`), and leave it off methods that **change data** (`addFunds()`, `payFare()`).
