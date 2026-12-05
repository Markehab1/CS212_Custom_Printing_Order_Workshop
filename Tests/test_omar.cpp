// test_omar.cpp - tests for OrderBST.cpp
// Compile from the project folder:
// g++ Tests/test_omar.cpp Source_Code/OrderBST.cpp -o omar_test.exe

#include <iostream>
#include "../Source_Code/Models.h"
#include "../Source_Code/OrderBST.h"
using namespace std;

Order makeOrder(int id, string customer) {
  Order o;
  o.orderId = id;
  o.customer = customer;
  o.materialId = 1;
  o.qty = 1;
  o.design = "Design-" + to_string(id);
  o.status = "Pending";
  return o;
}

void check(string name, bool ok) {
  if (ok)
    cout << "[PASS] " << name << endl;
  else
    cout << "[FAIL] " << name << endl;
}

int main() {
  // ---------- Test 1: empty tree ----------
  cout << "\n=== Test 1: empty tree ===" << endl;
  check("isTreeEmpty is true", isTreeEmpty() == true);
  check("countOrders is 0", countOrders() == 0);
  check("search on empty tree returns NULL", searchOrder(5) == NULL);
  check("delete on empty tree returns false", deleteOrder(5) == false);
  inorderOrders();    // expect: No orders in the tree.
  preorderOrders();   // expect: No orders in the tree.
  postorderOrders();  // expect: No orders in the tree.

  // ---------- Test 2: one order (root only) ----------
  cout << "\n=== Test 2: one order ===" << endl;
  check("insert 10", insertOrder(makeOrder(10, "Ali")) == true);
  check("tree is not empty", isTreeEmpty() == false);
  check("count is 1", countOrders() == 1);
  check("search 10 found", searchOrder(10) != NULL);
  check("delete root-only tree", deleteOrder(10) == true);
  check("tree is empty again", isTreeEmpty() == true);
  check("count is 0", countOrders() == 0);

  // ---------- Test 3: normal insert + traversals ----------
  //          50
  //        /    \
  //      30      70
  //     /  \    /  \
  //   20   40  60   80
  cout << "\n=== Test 3: insert 7 orders ===" << endl;
  int ids[7] = {50, 30, 70, 20, 40, 60, 80};
  for (int i = 0; i < 7; i++)
    check("insert " + to_string(ids[i]), insertOrder(makeOrder(ids[i], "Cust")) == true);
  check("count is 7", countOrders() == 7);

  cout << "--- inorder (expect 20 30 40 50 60 70 80) ---" << endl;
  inorderOrders();
  cout << "--- preorder (expect 50 30 20 40 70 60 80) ---" << endl;
  preorderOrders();
  cout << "--- postorder (expect 20 40 30 60 80 70 50) ---" << endl;
  postorderOrders();

  // ---------- Test 4: invalid input ----------
  cout << "\n=== Test 4: invalid input ===" << endl;
  check("duplicate id 50 rejected", insertOrder(makeOrder(50, "Dup")) == false);
  check("count still 7", countOrders() == 7);
  check("id 0 rejected", insertOrder(makeOrder(0, "Zero")) == false);
  check("negative id rejected", insertOrder(makeOrder(-3, "Neg")) == false);
  check("count still 7", countOrders() == 7);

  // ---------- Test 5: search ----------
  cout << "\n=== Test 5: search ===" << endl;
  Order* p = searchOrder(40);
  check("search 40 found", p != NULL);
  if (p != NULL) {
    check("found order has id 40", p->orderId == 40);
    p->status = "Done";  // change through the pointer
    check("change is saved in the tree", searchOrder(40)->status == "Done");
  }
  check("search 99 returns NULL", searchOrder(99) == NULL);

  // ---------- Test 6: delete ----------
  cout << "\n=== Test 6: delete ===" << endl;
  check("delete leaf 20", deleteOrder(20) == true);
  check("20 is gone", searchOrder(20) == NULL);
  check("count is 6", countOrders() == 6);

  check("delete 30 (one child)", deleteOrder(30) == true);
  check("count is 5", countOrders() == 5);

  check("delete root 50 (two children)", deleteOrder(50) == true);
  check("new root is 60 (the successor)", orderRoot->data.orderId == 60);
  check("count is 4", countOrders() == 4);

  check("delete missing id 99 returns false", deleteOrder(99) == false);
  check("count still 4", countOrders() == 4);

  cout << "--- inorder (expect 40 60 70 80) ---" << endl;
  inorderOrders();
  cout << "--- preorder (expect 60 40 70 80) ---" << endl;
  preorderOrders();

  // ---------- Test 7: delete everything ----------
  cout << "\n=== Test 7: delete all ===" << endl;
  check("delete 40", deleteOrder(40) == true);
  check("delete 60", deleteOrder(60) == true);
  check("delete 70", deleteOrder(70) == true);
  check("delete 80", deleteOrder(80) == true);
  check("tree is empty", isTreeEmpty() == true);
  check("count is 0", countOrders() == 0);

  return 0;
}
