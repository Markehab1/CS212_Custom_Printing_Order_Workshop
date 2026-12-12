// test_omar.cpp - simple tests for OrderBST.cpp
// Compile from the project folder:
// g++ Tests/test_omar.cpp Source_Code/OrderBST.cpp -o omar_test.exe

#include <iostream>
#include "../Source_Code/Models.h"
#include "../Source_Code/OrderBST.h"
using namespace std;

int main()
{
  // 1. Test empty tree
  cout << "--- Test 1: Empty Tree ---" << endl;
  if (isTreeEmpty())
  {
    cout << "Tree is empty" << endl;
  }
  else
  {
    cout << "Tree is NOT empty" << endl;
  }
  cout << "Count: " << countOrders() << " (expected 0)" << endl;
  inorderOrders();

  if (searchOrder(5) == NULL)
  {
    cout << "Order 5 not found (empty tree)" << endl;
  }

  if (!deleteOrder(5))
  {
    cout << "Delete 5 failed (empty tree)" << endl;
  }

  // 2. Insert multiple orders and print the traversals
  cout << "\n--- Test 2: Insert and Traversals ---" << endl;
  Order o1 = {50, "Omar", 1, 2, "Logo Print", "Pending"};
  Order o2 = {30, "Ali", 2, 5, "Banner", "Pending"};
  Order o3 = {70, "Sara", 1, 1, "Flyer", "Done"};
  Order o4 = {20, "Mona", 3, 10, "Cards", "Pending"};
  Order o5 = {40, "Kareem", 2, 3, "Poster", "Pending"};
  Order o6 = {60, "Nour", 1, 4, "Sticker", "Done"};
  Order o7 = {80, "Youssef", 3, 2, "Menu", "Pending"};

  insertOrder(o1);
  insertOrder(o2);
  insertOrder(o3);
  insertOrder(o4);
  insertOrder(o5);
  insertOrder(o6);
  insertOrder(o7);

  cout << "Count after insert: " << countOrders() << " (expected 7)" << endl;

  cout << "Inorder (expected 20 30 40 50 60 70 80):" << endl;
  inorderOrders();

  cout << "Preorder (expected 50 30 20 40 70 60 80):" << endl;
  preorderOrders();

  cout << "Postorder (expected 20 40 30 60 80 70 50):" << endl;
  postorderOrders();

  // 3. Test duplicate ID
  cout << "\n--- Test 3: Duplicate ID ---" << endl;
  Order dup = {50, "Ahmed", 1, 1, "Duplicate Design", "Pending"};
  if (insertOrder(dup))
  {
    cout << "Inserted duplicate (WRONG)" << endl;
  }
  else
  {
    cout << "Duplicate ID 50 not inserted" << endl;
  }
  cout << "Count: " << countOrders() << " (expected 7)" << endl;

  // 4. Test invalid IDs
  cout << "\n--- Test 4: Invalid ID ---" << endl;
  Order zero = {0, "Zero", 1, 1, "Design", "Pending"};
  Order neg = {-3, "Negative", 1, 1, "Design", "Pending"};

  if (!insertOrder(zero))
  {
    cout << "ID 0 rejected" << endl;
  }
  if (!insertOrder(neg))
  {
    cout << "ID -3 rejected" << endl;
  }
  cout << "Count: " << countOrders() << " (expected 7)" << endl;

  // 5. Search for existing and non-existing orders
  cout << "\n--- Test 5: Search ---" << endl;
  Order* found = searchOrder(40);
  if (found != NULL)
  {
    cout << "Order 40 found -> Customer: " << found->customer << ", Design: " << found->design << endl;
  }
  else
  {
    cout << "Order 40 not found" << endl;
  }

  Order* notFound = searchOrder(99);
  if (notFound != NULL)
  {
    cout << "Order 99 found" << endl;
  }
  else
  {
    cout << "Order 99 not found" << endl;
  }

  // 6. Delete cases (leaf, 1 child, 2 children)
  cout << "\n--- Test 6: Delete ---" << endl;

  // Case A: Delete leaf node (20)
  if (deleteOrder(20))
  {
    cout << "Deleted 20 (leaf)" << endl;
  }
  else
  {
    cout << "Delete 20 failed" << endl;
  }

  // Case B: Delete node with 1 child (30 now has only 40)
  if (deleteOrder(30))
  {
    cout << "Deleted 30 (one child)" << endl;
  }
  else
  {
    cout << "Delete 30 failed" << endl;
  }

  // Case C: Delete node with 2 children (50 has left = 40, right = 70)
  if (deleteOrder(50))
  {
    cout << "Deleted 50 (two children)" << endl;
  }
  else
  {
    cout << "Delete 50 failed" << endl;
  }

  cout << "Count after delete: " << countOrders() << " (expected 4)" << endl;
  cout << "Inorder after delete (expected 40 60 70 80):" << endl;
  inorderOrders();

  // 7. Delete an order that does not exist
  cout << "\n--- Test 7: Delete Missing ID ---" << endl;
  if (!deleteOrder(99))
  {
    cout << "Delete 99 failed (not found)" << endl;
  }
  cout << "Count: " << countOrders() << " (expected 4)" << endl;

  return 0;
}
