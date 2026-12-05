#include <iostream>
#include <string>
#include <limits>
#include <cstdlib>   // for system()
#include <cctype>    // for isalpha()
#include "MaterialList.h"
#include "Sorting.h"
#include "Search.h"
#include "ProductionQueue.h"
#include "RevisionStack.h"
#include "OrderBST.h"
using namespace std;

// ================= Input helpers =================

// keeps asking the user untill the user types the correct input (number)
int readInt(string prompt) {
  while (true){
    cout << prompt;
    string input;
    cin >> input;
    bool isValid = true;
    for (int i = 0; i < input.length(); i++){
      if (input[i] < '0' || input[i] > '9') {
      isValid = false;}
    }
    if (isValid == false) {
      cout << "Wrong input, please enter a number" << endl; 
    } else {
      int value = 0;
      for (int i = 0; i < input.length(); i++) {
        value = value * 10 + (input[i] - '0');
        
      }
      return value;
    }
  }
}

// keeps asking the user until they type a valid number (it can have one dot like 150.75) and returns it as a double
double readDouble(string prompt) {
  while(true){
    cout << prompt;
    string input;
    cin >> input;
    bool isValid = true;
    int dotCount = 0;
    for (int i = 0; i < input.length(); i++){
      if(input[i] == '.') {
        dotCount++;
      } else if (input[i] < '0' || input[i] > '9') {
        isValid = false;
      }
    }
    if (dotCount > 1) {
      isValid = false;
    } else if (input == ".") {
      isValid = false;
    }
    if (isValid == false) {
      cout << "Wrong input, Enter a number please" << endl;
    } else {
      double value = 0 ;
      bool afterPoint = false;
      double divider = 10;
      for (int i = 0 ; i < input.length(); i++) {
        if (input[i] == '.') {
          afterPoint = true;
        } else {
          if (afterPoint == false) {
            value = value * 10 + (input[i] - '0');
          } else {
            value = value + (input[i] - '0') / divider;
            divider *= 10;
          }
        }
      }
      return value;
    }
  }
}




// Reads a full line (so "Logo A" with a space works)
string readText(string prompt) {
  string text;
  while (true) {
    cout << prompt;
    getline(cin, text);
    if (text != "") {
      return text;
    }
    cout << "This field can't be empty.\n";
  }
}

// Clears the console window
void clearScreen() {
#ifdef _WIN32
  system("cls");      // Windows
#else
  system("clear");    // Mac / Linux
#endif
}

// Waits so the user can read the result before the screen clears
void pauseScreen() {
  cout << "\nPress Enter to continue...";
  string dummy;
  getline(cin, dummy);
}

// Returns true if the text has at least one letter (so "43" is not a valid name)
bool hasLetter(string text) {
  for (int i = 0; i < text.length(); i++) {
    if (isalpha(text[i])) {
      return true;
    }
  }
  return false;
}

// ================= Sample data =================

// Adds a few materials at startup so the demo is ready right away
void loadSampleData() {
  addMaterial({1, "T-Shirt", 150, 40});
  addMaterial({2, "Mug", 80, 25});        // low stock, for Scenario B
  addMaterial({3, "Paper", 5, 500});

  // Two orders waiting on the production line
  insertOrder({101, "Ahmed", 1, 10, "Logo A", "Pending"});
  enqueueOrder(101);
  insertOrder({102, "Sara", 2, 30, "Birthday photo", "Pending"});   // needs 30 mugs, only 25 in stock
  enqueueOrder(102);
}


// ================= Materials actions =================


void addMaterialUI() {
  Material m;

  m.id = readInt("Material ID: ");
  while (m.id <= 0 || m.id > 1000) {
    cout << "ID must be between 1 and 1000.\n";
    m.id = readInt("Material ID: ");
  }

  m.name = readText("Name: ");
  while (!hasLetter(m.name)) {
    cout << "Name must contain letters.\n";
    m.name = readText("Name: ");
  }

  m.price = readDouble("Price: ");
  while (m.price <= 0 || m.price > 10000) {
    cout << "Price must be more than 0 and up to 10000.\n";
    m.price = readDouble("Price: ");
  }

  m.stock = readInt("Stock: ");
  while (m.stock < 0) {
    cout << "Stock can't be negative.\n";
    m.stock = readInt("Stock: ");
  }

  if (addMaterial(m)) {
    cout << "Material added successfully.\n";
  } else {
    cout << "Could not add: this ID already exists.\n";
  }
}


// Asks for a material ID and removes it from the list
void deleteMaterialUI() {
  if (isMaterialListEmpty()) {
    cout << "No materials to delete.\n";
    return;
  }

  int id = readInt("Material ID to delete: ");
  if (deleteMaterial(id)) {
    cout << "Material deleted.\n";
  } else {
    cout << "Material not found.\n";
  }
}

// Changes the price and stock of an existing material
void updateMaterialUI() {
  int id = readInt("Material ID to update: ");
  Material* m = findMaterial(id);
  if (m == NULL) {
    cout << "Material not found.\n";
    return;
  }

  cout << "Current: " << m->name << " | Price: $" << m->price
      << " | Stock: " << m->stock << "\n";

  double price = readDouble("New price: ");
  while (price <= 0 || price > 10000) {
    cout << "Price must be more than 0 and up to 10000.\n";
    price = readDouble("New price: ");
  }

  int stock = readInt("New stock: ");
  while (stock < 0) {
    cout << "Stock can't be negative.\n";
    stock = readInt("New stock: ");
  }

  if (updateMaterial(id, price, stock)) {
    cout << "Material updated.\n";
  } else {
    cout << "Could not update the material.\n";
  }
}

// Shows one material's details by its ID
void findMaterialUI() {
  int id = readInt("Material ID: ");
  Material* m = findMaterial(id);
  if (m == NULL) {
    cout << "Material not found.\n";
  } else {
    cout << "ID: " << m->id << " | Name: " << m->name
        << " | Price: $" << m->price << " | Stock: " << m->stock << "\n";
  }
}

// Finds a material by its name (not case-sensitive)
void searchMaterialUI() {
  string name = readText("Material name: ");
  Material* m = searchMaterialByName(name);
  if (m == NULL) {
    cout << "Material not found.\n";
  } else {
    cout << "ID: " << m->id << " | Name: " << m->name
        << " | Price: $" << m->price << " | Stock: " << m->stock << "\n";
  }
}

// Sorts the materials from cheapest to most expensive, then shows them
void sortMaterialsUI() {
  if (isMaterialListEmpty()) {
    cout << "No materials to sort.\n";
    return;
  }
  sortMaterialsByPrice();
  cout << "Materials sorted by price (cheapest first):\n\n";
  displayMaterials();
}

// Adds more stock to an existing material
void restockUI() {
  int id = readInt("Material ID to restock: ");
  Material* m = findMaterial(id);
  if (m == NULL) {
    cout << "Material not found.\n";
    return;
  }

  int amount = readInt("Amount to add: ");
  while (amount <= 0) {
    cout << "Amount must be more than 0.\n";
    amount = readInt("Amount to add: ");
  }

  m->stock += amount;
  cout << "New stock of " << m->name << ": " << m->stock << "\n";
}




// ================= Orders actions =================

// Prints one order's details
void printOrder(Order* o) {
  cout << "Order #" << o->orderId << " | Customer: " << o->customer
       << " | Material: " << o->materialId << " | Qty: " << o->qty
       << " | Design: " << o->design << " | Status: " << o->status << "\n";
}

// Creates a new order: saves it in the BST and adds its ID to the production queue
void placeOrderUI() {
  if (isMaterialListEmpty()) {
    cout << "Add a material first.\n";
    return;
  }
  if (isQueueFull()) {
    cout << "The production line is full (50 orders). Produce some orders first.\n";
    return;
  }

  Order o;

  o.orderId = readInt("Order ID: ");
  while (o.orderId <= 0 || o.orderId > 100000 || searchOrder(o.orderId) != NULL) {
    if (o.orderId <= 0 || o.orderId > 100000) {
      cout << "Order ID must be between 1 and 100000.\n";
    } else {
      cout << "This order ID already exists.\n";
    }
    o.orderId = readInt("Order ID: ");
  }

  o.customer = readText("Customer name: ");
  while (!hasLetter(o.customer)) {
    cout << "Name must contain letters.\n";
    o.customer = readText("Customer name: ");
  }

  o.materialId = readInt("Material ID: ");
  while (findMaterial(o.materialId) == NULL) {
    cout << "Material not found.\n";
    o.materialId = readInt("Material ID: ");
  }

  o.qty = readInt("Quantity: ");
  while (o.qty <= 0) {
    cout << "Quantity must be more than 0.\n";
    o.qty = readInt("Quantity: ");
  }

  o.design = readText("Design: ");
  o.status = "Pending";

  insertOrder(o);            // BST: store the order
  enqueueOrder(o.orderId);   // Queue: wait for production
  cout << "Order placed successfully.\n";
}

// Shows one order by its ID
void findOrderUI() {
  int id = readInt("Order ID: ");
  Order* o = searchOrder(id);
  if (o == NULL) {
    cout << "Order not found.\n";
  } else {
    printOrder(o);
  }
}

// Changes an order's design and saves the old one in the stack so it can be undone
void changeDesignUI() {
  int id = readInt("Order ID: ");
  Order* o = searchOrder(id);                 // BST: find the order
  if (o == NULL) {
    cout << "Order not found.\n";
    return;
  }
  if (o->status == "Done") {
    cout << "This order is already produced, its design can't be changed.\n";
    return;
  }

  cout << "Current design: " << o->design << "\n";
  string newDesign = readText("New design: ");

  Revision r;                                 // save the OLD design first
  r.orderId = id;
  r.oldDesign = o->design;
  if (!pushRevision(r)) {                     // Stack: push
    cout << "Revision history is full, the design was not changed.\n";
    return;
  }

  o->design = newDesign;                      // now change it in the BST
  cout << "Design changed. You can undo this from option 4.\n";
}

// Restores the last design change (Last In, First Out)
void undoDesignUI() {
  if (isStackEmpty()) {
    cout << "Nothing to undo.\n";
    return;
  }

  Revision r;
  peekRevision(r);                            // Stack: look at the newest change

  Order* o = searchOrder(r.orderId);          // BST: find its order
  if (o != NULL && o->status == "Done") {
    cout << "Order " << r.orderId << " is already produced, the change can't be undone.\n";
    return;
  }

  popRevision(r);                             // Stack: remove the newest change
  if (o == NULL) {
    cout << "Order " << r.orderId << " was deleted, the change was removed from the history.\n";
    return;
  }

  o->design = r.oldDesign;                    // put the old design back
  cout << "Undo done. Order " << o->orderId
      << " design is back to: " << o->design << "\n";
}

// Deletes an order from the BST
void deleteOrderUI() {
  int id = readInt("Order ID to delete: ");
  if (deleteOrder(id)) {
    cout << "Order deleted.\n";
  } else {
    cout << "Order not found.\n";
  }
}

// ================= Production actions =================
// Shows the order IDs waiting on the production line (first in line first)
void showWaitingOrdersUI() {
  displayQueue();
  if (!isQueueEmpty()) {
    cout << "Total waiting: " << queueSize() << "\n";
  }
}

// Produces the first order in the queue if there is enough stock
void produceNextUI() {
  if (isQueueEmpty()) {
    cout << "No orders waiting.\n";
    return;
  }

  int id = frontOrder();                      // Queue: first order in line
  Order* o = searchOrder(id);                 // BST: its details
  if (o == NULL) {                            // it was deleted after it was placed
    dequeueOrder();
    cout << "Order " << id << " was deleted, so it was skipped.\n";
    return;
  }

  Material* m = findMaterial(o->materialId);  // Linked List: its material
  if (m == NULL) {
    cout << "Material " << o->materialId << " no longer exists. "
        << "Add it again or delete order " << id << ".\n";
    return;
  }

  if (m->stock < o->qty) {                    // Scenario B: not enough stock
    cout << "Not enough stock for order " << id << ": needs " << o->qty
        << " " << m->name << ", only " << m->stock << " left.\n";
    cout << "The order stays first in line. Restock the material and try again.\n";
    return;
  }

  m->stock -= o->qty;                         // use the material
  dequeueOrder();                             // Queue: remove from the line
  o->status = "Done";                         // BST: mark as produced
  cout << "Order " << id << " produced. " << m->name
      << " stock left: " << m->stock << "\n";
}

// ================= Sub-menus =================

void materialsMenu() {
  int choice;
  do {
    clearScreen();
    cout << "----- Materials -----\n";
    cout << "1. Add material\n";
    cout << "2. Delete material\n";
    cout << "3. Update material\n";
    cout << "4. Find material by ID\n";
    cout << "5. Find material by name\n";
    cout << "6. Show all materials\n";
    cout << "7. Sort materials by price\n";
    cout << "8. Restock material\n";
    cout << "0. Back\n";
    choice = readInt("Choose: ");

    switch (choice) {
      case 1: addMaterialUI(); break;
      case 2: deleteMaterialUI(); break;
      case 3: updateMaterialUI(); break;
      case 4: findMaterialUI(); break;
      case 5: searchMaterialUI(); break;
      case 6: displayMaterials(); break;
      case 7: sortMaterialsUI(); break;
      case 8: restockUI(); break;
      case 0: break;
      default: cout << "Invalid choice, try again.\n";
    }

    if (choice != 0) {
      pauseScreen();
    }
  } while (choice != 0);
}

void ordersMenu() {
  int choice;
  do {
    clearScreen();
    cout << "----- Orders -----\n";
    cout << "1. Place order\n";
    cout << "2. Find order by ID\n";
    cout << "3. Change order design\n";
    cout << "4. Undo last design change\n";
    cout << "5. Delete order\n";
    cout << "0. Back\n";
    choice = readInt("Choose: ");

    switch (choice) {
      case 1: placeOrderUI(); break;
      case 2: findOrderUI(); break;
      case 3: changeDesignUI(); break;
      case 4: undoDesignUI(); break;
      case 5: deleteOrderUI(); break;
      case 0: break;
      default: cout << "Invalid choice, try again.\n";
    }

    if (choice != 0) {
      pauseScreen();
    }
  } while (choice != 0);
}

void productionMenu() {
  int choice;
  do {
    clearScreen();
    cout << "----- Production -----\n";
    cout << "1. Produce next order\n";
    cout << "2. Show waiting orders\n";
    cout << "0. Back\n";
    choice = readInt("Choose: ");

    switch (choice) {
      case 1: produceNextUI(); break;
      case 2: showWaitingOrdersUI(); break;
      case 0: break;
      default: cout << "Invalid choice, try again.\n";
    }

    if (choice != 0) {
      pauseScreen();
    }
  } while (choice != 0);
}

void reportsMenu() {
  int choice;
  do {
    clearScreen();
    cout << "----- Reports -----\n";
    cout << "1. All orders (inorder - sorted by ID)\n";
    cout << "2. All orders (preorder)\n";
    cout << "3. All orders (postorder)\n";
    cout << "4. Design revision history\n";
    cout << "0. Back\n";
    choice = readInt("Choose: ");

    switch (choice) {
      case 1: inorderOrders(); break;
      case 2: preorderOrders(); break;
      case 3: postorderOrders(); break;
      case 4: displayRevisions(); break;
      case 0: break;
      default: cout << "Invalid choice, try again.\n";
    }

    if (choice != 0) {
      pauseScreen();
    }
  } while (choice != 0);
}

// ================= Main menu =================

int main() {
  loadSampleData();
  int choice;
  do {
    clearScreen();
    cout << "===== Custom Printing Order Workshop =====\n";
    cout << "1. Materials\n";
    cout << "2. Orders\n";
    cout << "3. Production\n";
    cout << "4. Reports\n";
    cout << "0. Exit\n";
    choice = readInt("Choose: ");

    switch (choice) {
      case 1: materialsMenu(); break;
      case 2: ordersMenu(); break;
      case 3: productionMenu(); break;
      case 4: reportsMenu(); break;
      case 0: cout << "Goodbye!\n"; break;
      default:
        cout << "Invalid choice, try again.\n";
        pauseScreen();
    }
  } while (choice != 0);

  return 0;
}