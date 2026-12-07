# smart-bin-monitor
# Smart City Bin Fill-Level Monitor

A simple C++ console program that tracks how full city dustbins are, warns when a bin overflows, and prints the order in which bins should be emptied.

## About the Project

In a smart city, bins should be emptied when they are full, not on a fixed schedule. This program:

- Keeps track of the fill level of each bin
- Shows an error if a bin would overflow
- Prints a **priority list** so the fullest bin is collected first

## Features

- Create bins with a fixed (constant) capacity
- Add waste to a bin using the `+=` operator
- Compare two bins using the `>` operator
- Show reports of all bins
- Throw an exception when a bin overflows
- Empty a bin after collection
- Print the collection priority list

## C++ Concepts Used

| Concept | Where it is used |
|---|---|
| Classes and Objects | `Bin` and `Monitor` classes |
| Constructors | `Bin(id, capacity, level)` sets up each bin |
| Constant Members | `const double capacity` cannot change after creation |
| Operator Overloading | `+=` adds waste, `>` compares fill levels |
| Const Functions | `report()`, `getId()`, `fillPercent()` only read data |
| Array of Objects | All bins are stored in one `Bin bins[]` array |
| Exception Handling | Overflow and wrong input are handled with `try` / `catch` |

## How It Works

1. Bins are created with an ID, capacity (litres) and current level.
2. `bin += 20;` adds 20 litres. If the bin would go over its capacity, an exception is thrown and the bin is left unchanged.
3. `bin1 > bin2` is true when bin1 has a higher fill percentage than bin2.
4. The priority list sorts the bins using `>`, so the fullest bin comes first.

## Classes

**Bin**: one dustbin
- `id`: bin number
- `capacity`: constant, fixed size of the bin
- `level`: current amount of waste
- `operator+=`, `operator>`, `report()`, `fillPercent()`, `empty()`

**Monitor**: manages all bins
- `showAll()`: shows every bin
- `addWaste(id, amount)`: adds waste to a bin
- `emptyBin(id)`: empties a bin
- `showPriority()`: prints the collection order

## How to Run

Make sure a C++ compiler (g++) is installed, then run:

```
g++ simple_smart_bin_fixed.cpp -o bin
./bin
```

On Windows, run `bin.exe` instead of `./bin`.

You can also run it online without installing anything: copy the code into [onlinegdb.com](https://www.onlinegdb.com), choose C++ and press Run.

## Menu

```
1. Show all bins
2. Add waste to a bin
3. Empty a bin
4. Show priority list
0. Exit
```

## Sample Output

Starting bins: Bin 1 (85%), Bin 2 (40%), Bin 3 (90%), Bin 4 (25%), Bin 5 (25%)

**Priority list**
```
1. Bin 3 (90% full)
2. Bin 1 (85% full)
3. Bin 2 (40% full)
4. Bin 4 (25% full)
5. Bin 5 (25% full)
```

**Overflow (adding 30 L to Bin 1, which has only 15 L free)**
```
[OVERFLOW] Bin 1 OVERFLOW ho jayega! (khali jagah: 15 L)
```

**Wrong input** is also handled, so the program never crashes:
```
[ERROR] Aisa koi bin nahi hai!
[ERROR] Number likhna hai, letters nahi!
```

## Files

| File | Description |
|---|---|
| `simple_smart_bin_fixed.cpp` | Main program |
| `README.md` | This file |
