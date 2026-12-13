# Custom Printing Order Workshop

CS212 Data Structures course project (Idea 149)
Misr University for Science and Technology (MUST), Fall 2026–2027
Lab Sections (CRN): 7180 and 7182
Instructor: Dr. Nehal Abdelsalam Mohamed Abdelaal

## About the project

This is a C++ console program for a small printing workshop that prints customer designs on products like T-shirts, mugs and paper. The workers use menus to:

- manage the materials catalog (price and stock)
- take customer orders and keep them in a production line
- change the design of an order, and undo the change
- produce the orders in the order they arrived, only when there is enough stock
- find an order by its ID and show reports

All the data structures and algorithms are written by hand.

## Data structures

| Structure | What it stores | Files | Written by |
|---|---|---|---|
| Singly linked list | The materials catalog (ID, name, price, stock) | `MaterialList.h` / `MaterialList.cpp` | Abdelrahman |
| Circular queue (array, size 50) | The IDs of the orders waiting for production (first in, first out) | `ProductionQueue.h` / `ProductionQueue.cpp` | Maya |
| Stack (array, size 100) | Old designs, so the last design change can be undone (last in, first out) | `RevisionStack.h` / `RevisionStack.cpp` | Zeina |
| Binary search tree | All the orders, arranged by order ID | `OrderBST.h` / `OrderBST.cpp` | Omar |
| Selection, bubble and insertion sort | Sort the materials by price, cheapest first. The Materials menu uses selection sort. The files also contain bubble sort and insertion sort | `Sorting.h` / `Sorting.cpp` | Abdelrahman |
| Linear search | Finds a material by its name (not case-sensitive) | `Search.h` / `Search.cpp` | Jana |

`Models.h` holds the shared `Material`, `Order` and `Revision` structs. `main.cpp` holds the menus and connects all the structures. The menu functions for the structures are also in `main.cpp`. The Team table below shows which member is assigned to each part.

## Menus

**Materials:** add, delete, update, find by ID, find by name, show all, sort by price, restock

**Orders:** place an order, find an order by ID, change an order's design, undo the last design change, delete an order

**Production:** produce the next order, show the orders waiting in the production line

**Reports:** all orders in inorder (sorted by ID), preorder and postorder, and the design revision history

Enter each name or design as one word. Use an underscore instead of a space, for example `Logo_A`.

The program starts with sample data: three materials (T-Shirt, Mug, Paper) and two orders in the production line, so the demo scenarios can be shown right away.

## Demo scenarios

**Scenario A: change a design, then undo it.**
Change the design of an order (the old design is pushed onto the stack), then undo (the old design is popped and put back).

**Scenario B: not enough stock.**
Produce order 101. Then produce order 102, which needs 30 mugs while only 25 are in stock. The program shows an error and order 102 stays first in line. Restock the mugs, then produce order 102 again.

## How to compile and run

You need a C++ compiler such as g++ (MinGW or MSYS2).

**With g++ in PowerShell**, from the main project folder:

```powershell
g++ -std=c++11 (Get-ChildItem Source_Code\*.cpp).FullName -o program.exe
.\program.exe
```

**On Linux or macOS:**

```bash
g++ -std=c++11 Source_Code/*.cpp -o program
./program
```

## Tests

Each data structure has its own test program in the `Tests` folder. Most of them print PASS or FAIL for each check. `test_Jana.cpp` and `test_omar.cpp` print the result of each test, and we compared the results with the expected ones.

Run them from the main project folder:

```powershell
g++ -std=c++11 Tests/test_abdulrahman.cpp Source_Code/MaterialList.cpp Source_Code/Sorting.cpp -o test_abdulrahman.exe
g++ -std=c++11 Tests/test_Jana.cpp Source_Code/Search.cpp -o test_jana.exe
g++ -std=c++11 Tests/test_maya.cpp Source_Code/ProductionQueue.cpp -o test_maya.exe
g++ -std=c++11 Tests/test_zeina.cpp Source_Code/RevisionStack.cpp -o test_zeina.exe
g++ -std=c++11 Tests/test_omar.cpp Source_Code/OrderBST.cpp -o test_omar.exe
```

Then run each one, for example `.\test_omar.exe`. The full list of test cases and their results is in the project report.

## Project structure

```
Source_Code/   the program (.h and .cpp files)
Tests/         one test program per data structure
Report/        the project report (Report/project_report.pdf)
Screenshots/   screenshots of the program and the tests
```

## Team

| Member | University ID | Part |
|---|---|---|
| Mark Ehab Alfons Mikhael Rizk | 200068500 | Team leader, repository, main menu and sub-menus, input checks, sample data and `main()` |
| Omar Ahmed Ibrahim Sayed Ahmed Elfalah | 200080336 | Binary search tree (orders). In `main.cpp`: `printOrder`, `placeOrderUI`, `findOrderUI`, `deleteOrderUI` |
| Abdelrahman Hany Helmy Ali | 200084593 | Linked list (materials) and sorting. In `main.cpp`: the materials functions (add, delete, update, find, sort, restock) |
| Zeina Amr Ahmed Abouelhoda | 200066913 | Stack (design revisions and undo). In `main.cpp`: `changeDesignUI`, `undoDesignUI` |
| Maya Khaled Abdulnabi Aldabraki | 200067756 | Circular queue (production line). In `main.cpp`: `showWaitingOrdersUI`, `produceNextUI` |
| Jana Mohamed Salem Hafez Ibrahim | 200067939 | Search by name and testing. In `main.cpp`: `searchMaterialUI` |
