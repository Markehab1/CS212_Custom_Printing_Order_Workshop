# Custom Printing Order Workshop

CS212 Data Structures course project (Idea 149)
Misr University for Science and Technology (MUST), Fall 2026–2027
Lab Section (CRN): 7180
Instructor: Dr. Nehal Abdelsalam Mohamed Abdelaal

## About the project

A menu-driven C++ console program for a printing workshop that prints customer designs on products such as T-shirts, mugs and paper. The workshop uses it to:

- keep a catalog of materials with their price and stock
- take customer orders and keep them in a production line
- let customers change an order's design, and undo that change
- produce orders in the order they arrived, only when there is enough stock
- find orders quickly by their ID and print reports

Every data structure is written by hand. The program does not use any ready-made containers from the C++ library (`std::stack`, `std::queue`, `std::list`, `std::map`, `std::vector`) or ready-made sort and search functions.

## Data structures

| Structure | What it stores | Files | Written by |
|---|---|---|---|
| Singly linked list | The materials catalog (ID, name, price, stock) | `MaterialList.h` / `MaterialList.cpp` | Abdulrahman |
| Circular queue (array, size 50) | The IDs of orders waiting for production (first in, first out) | `ProductionQueue.h` / `ProductionQueue.cpp` | Maya |
| Stack (array, size 100) | Old designs, so the last design change can be undone (last in, first out) | `RevisionStack.h` / `RevisionStack.cpp` | Zeina |
| Binary search tree | All orders, ordered by order ID | `OrderBST.h` / `OrderBST.cpp` | Omar |
| Exchange sort (Lab 5) | Sorts the materials by price, cheapest first | `Sorting.h` / `Sorting.cpp` | Abdulrahman |
| Linear search | Finds a material by its name (not case-sensitive) | `Search.h` / `Search.cpp` | Jana |

`main.cpp` (Mark) holds the menus and connects the structures. `Models.h` holds the shared `Material`, `Order` and `Revision` structs.

## Menus

**Materials:** add, delete, update, find by ID, find by name, show all, sort by price, restock

**Orders:** place an order, find an order by ID, change an order's design, undo the last design change, delete an order

**Production:** produce the next order, show the orders waiting in the production line

**Reports:** all orders in inorder (sorted by ID), preorder and postorder, and the design revision history

The program starts with sample data: three materials (T-Shirt, Mug, Paper) and two orders waiting in the production line, so the scenarios below can be shown right away.

## Demo scenarios

**Scenario A: change a design, then undo it**
Place an order → change its design (the old design is pushed onto the stack) → undo (the old design is popped and restored) → produce the order.

**Scenario B: not enough stock**
Produce order 101 → produce order 102, which needs 30 mugs while only 25 are in stock, so the program shows an error and the order stays first in line → restock the mugs → produce order 102 again.

## How to compile and run

You need a C++ compiler (g++ from MinGW / MSYS2, or Visual Studio).

**With g++ in PowerShell**, from the `Source_Code` folder:

```powershell
cd Source_Code
g++ (Get-ChildItem *.cpp).Name -o workshop.exe
.\workshop.exe
```

On Linux or macOS:

```bash
cd Source_Code
g++ *.cpp -o workshop
./workshop
```

**With Visual Studio:** create an empty C++ console project, add every `.h` and `.cpp` file from `Source_Code` to it, then build and run.

## Tests

Each data structure has its own test program in the `Tests` folder. Most of them print PASS or FAIL for each check; `test_Jana.cpp` prints the result of each search. Run them from the project folder:

```powershell
g++ -ISource_Code Tests/test_abdulrahman.cpp Source_Code/MaterialList.cpp Source_Code/Sorting.cpp -o test_abdulrahman.exe
g++ Tests/test_Jana.cpp Source_Code/Search.cpp -o test_jana.exe
g++ Tests/test_maya.cpp Source_Code/ProductionQueue.cpp -o test_maya.exe
g++ Tests/test_zeina.cpp Source_Code/RevisionStack.cpp -o test_zeina.exe
g++ Tests/test_omar.cpp Source_Code/OrderBST.cpp -o test_omar.exe
```

Then run each one, for example `.\test_maya.exe`. The full list of test cases and their results is in the project report.

## Project structure

```
Source_Code/   the program (.h and .cpp files)
Tests/         one test program per data structure
Report/        the project report (PDF)
Screenshots/   screenshots of the program and the tests
```

## Team

| Member | University ID | Part |
|---|---|---|
| Mark Ehab Alfons Mikhael Rizk | 200068500 | Team leader, repository, menus and integration (`main.cpp`) |
| Omar Ahmed Ibrahim Sayed Ahmed Elfalah | 200080336 | Binary search tree (orders) |
| Abdelrahman Hany Helmy Ali | 200084593 | Linked list (materials) and sorting |
| Zeina Amr Ahmed Abouelhoda | 200066913 | Stack (design revisions and undo) |
| Maya Khaled Abdulnabi Aldabraki | 200067756 | Circular queue (production line) |
| Jana Mohamed Salem Hafez Ibrahim | 200067939 | Search by name and testing |

## Use of AI tools

We used AI tools (Claude) to help with planning the project, explaining concepts, reviewing code and organizing the report. Every member is responsible for understanding and explaining their own part of the code.