# Stack Rewrite Guide (Simple Version)

---

## Part 1: The idea in 30 seconds

A **stack** is like a **pile of plates**.

- You can only put a plate on **top**.
- You can only take a plate from **top**.
- The last plate you put is the first one you take. This is called **LIFO** (Last In, First Out).

**Why do we need it?**
When the user changes an order's design, we save the **old design** in the stack. If they press **Undo**, we take the top one out and put it back.

```
User changes design:   Logo A → Logo B → Logo C
Stack holds old ones:  [Logo B]   ← top (newest)
                       [Logo A]
Undo → we get Logo B back.   Undo again → we get Logo A back.
```

---

## Part 2: What we store

One thing in the stack = one "revision". It is already defined in `Models.h`, so **you do not rewrite it**:

```cpp
struct Revision {
    int orderId;       // which order
    string oldDesign;  // what the design was before
};
```

---

## Part 3: The two variables

The stack needs only **two things**:

| Variable | What it is | Start value |
|---|---|---|
| `stackArr` | An array (a row of boxes) that holds up to 100 revisions | empty |
| `top` | A number saying which box has the newest item | `-1` |

**Why -1?** Boxes are numbered 0, 1, 2... Before we add anything there is no newest box, so we use -1 to mean "nothing here".

```
Boxes:   [0] [1] [2] [3] ...
top = -1  → empty
top = 0   → one item (in box 0)
top = 2   → three items (boxes 0, 1, 2)
```

---

## Part 4: The 7 functions (what each one does)

Write them in this order. Each one builds on the previous.

### 1. `isStackEmpty()`: "Is it empty?"
- **Returns:** `true` or `false`
- **Logic:** it is empty if `top` is still `-1`.

### 2. `isStackFull()`: "Is it full?"
- **Returns:** `true` or `false`
- **Logic:** it is full if `top` is at the last box. With 100 boxes the last number is **99**, so `STACK_SIZE - 1`.

### 3. `pushRevision(r)`: "Put one on top"
Steps:
1. If the stack is full → print a message, **return false**, stop.
2. Add 1 to `top` (move to the next free box).
3. Put `r` in `stackArr[top]`.
4. **Return true.**

```
Before: top = 1   [A][B][ ][ ]
push C
After:  top = 2   [A][B][C][ ]
```

### 4. `popRevision(r)`: "Take the top one out"
Steps:
1. If the stack is empty → print a message, **return false**, stop.
2. Copy `stackArr[top]` into `r` (so the caller receives it).
3. Subtract 1 from `top`.
4. **Return true.**

> **Why `Revision &r` with the `&`?**
> The `&` means "give me the real variable, not a copy". This is how the function sends the removed item back to whoever called it.

### 5. `peekRevision(r)`: "Look at the top, don't remove it"
Same as pop, but **skip the "subtract 1 from top" step**.
- Empty → print message, return false.
- Otherwise → copy `stackArr[top]` into `r`, return true.

### 6. `stackSize()`: "How many items?"
- **Returns:** `top + 1`
- **Why +1?** Boxes start at 0. If `top` is 2, there are 3 items (0, 1, 2).

### 7. `displayRevisions()`: "Print everything"
Steps:
1. If empty → print `No design revisions` and stop.
2. Start at `top` and **count down to 0**, printing each one.

> Counting **down** means the **newest prints first**, the same order Undo would use.

---

## Part 5: The header file (`RevisionStack.h`)

The header is just the **menu of functions** so other files can use them. It contains:

1. `#ifndef / #define / #endif` (a guard so it isn't included twice)
2. `#include "Models.h"` (so it knows what a `Revision` is)
3. `const int STACK_SIZE = 100;`
4. One line for each of the 7 functions (just the name, no body)

If the function names or parameters in the `.h` and the `.cpp` don't match, the program won't compile.

---

## Part 6: The test file (`test_zeina.cpp`)

### How it works
The test file has its own `main()`. It calls your stack functions and checks that the answer is what we expect. It prints **PASS** or **FAIL** for each test.

### Two helper functions at the top

| Helper | What it does |
|---|---|
| `check(bool ok)` | Prints `PASS` if `ok` is true, otherwise `FAIL` |
| `makeRevision(id, design)` | Creates a `Revision` and fills it, so you don't repeat 3 lines every time |

### Inside `main()`
Make one variable `Revision r;` to receive items from pop and peek.

### The tests, in 3 groups

**Group A: Empty stack** (a new stack with nothing in it)
| Test | What to check |
|---|---|
| 1 | `isStackEmpty()` is true |
| 2 | `isStackFull()` is false |
| 3 | `stackSize()` is 0 |
| 4 | `popRevision` returns false |
| 5 | `peekRevision` returns false |
| 6 | `displayRevisions()` prints the "empty" message |

**Group B: A few items** (checks the LIFO order)
| Test | What to check |
|---|---|
| 7 | push `(101, "Logo A")` returns true |
| 8 | stack is not empty now |
| 9 | size is 1 |
| 10 | peek gives `101` / `"Logo A"` |
| 11 | after peek the size is **still 1** (peek removes nothing) |
| – | push two more: `(101, "Logo B")` and `(102, "Text C")` |
| 12 | size is 3 |
| 13 | display prints newest first |
| 14 | first pop gives `Text C` |
| 15 | second pop gives `Logo B` |
| 16 | third pop gives `Logo A` |
| 17 | stack is empty again |

> Tests 14–16 are the most important. They prove **Last In, First Out**.

**Group C: Full stack**
| Test | What to check |
|---|---|
| – | use a loop to push 100 items |
| 18 | `isStackFull()` is true |
| 19 | size is 100 |
| 20 | pushing a 101st item returns **false** |
| 21 | the top is still item 100 (the refused push changed nothing) |
| 22 | after one pop it is not full and size is 99 |

---

## Part 7: Order of work (checklist)

1. [ ] Write `RevisionStack.h` (the list of 7 functions + `STACK_SIZE`)
2. [ ] In `RevisionStack.cpp` create `stackArr` and `top = -1`
3. [ ] Write `isStackEmpty` and `isStackFull`
4. [ ] Write `pushRevision`
5. [ ] Write `popRevision` and `peekRevision`
6. [ ] Write `stackSize` and `displayRevisions`
7. [ ] Write `test_zeina.cpp`: helpers first, then Group A, B, C
8. [ ] Compile and run. Every line should say **PASS**

**Tip:** test after each step instead of writing everything and testing at the end. For example, after step 3 you can already run tests 1 and 2.

---

## Part 8: Common mistakes

| Mistake | Result |
|---|---|
| Forgetting the `&` in `popRevision(Revision &r)` | `r` never receives the item |
| Starting `top` at 0 instead of -1 | the stack looks like it has 1 item when empty |
| Forgetting `top--` in pop | pop returns the same item forever |
| Adding `top--` in peek | peek accidentally removes the item |
| Checking full with `top == STACK_SIZE` | off by one, the array overflows |
| Printing from 0 up to `top` in display | oldest prints first, not newest |
| Header and `.cpp` function names don't match | compile error |

---

## Part 9: One-line summary of every function

| Function | In plain words |
|---|---|
| `isStackEmpty` | nothing inside? |
| `isStackFull` | no room left? |
| `pushRevision` | put on top |
| `popRevision` | take off the top |
| `peekRevision` | look at the top |
| `stackSize` | how many? |
| `displayRevisions` | show all, newest first |
