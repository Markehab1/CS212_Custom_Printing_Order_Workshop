// OrderBST.cpp
// BST that stores all printing orders, searched by orderId.
// Rule: smaller orderId goes LEFT, bigger orderId goes RIGHT (no duplicates).

#include <iostream>
#include "Models.h"
#include "OrderBST.h"
using namespace std;

// The root of the tree. NULL means the tree is empty.
OrderNode* orderRoot = NULL;

// ---------------------------------------------------------
// Helper functions (names start with "bst" to avoid clashes
// with functions written by other team members)
// ---------------------------------------------------------

// Print one order on one line.
void bstPrintOrder(Order o) {
  cout << "Order #" << o.orderId
       << " | Customer: " << o.customer
       << " | Material: " << o.materialId
       << " | Qty: " << o.qty
       << " | Design: " << o.design
       << " | Status: " << o.status << endl;
}

// Create a new node that holds a copy of the order.
OrderNode* bstCreateNode(Order o) {
  OrderNode* node = new OrderNode;
  node->data = o;
  node->left = NULL;
  node->right = NULL;
  return node;
}

// Recursive insert (same idea as Lab 6, Example 8).
OrderNode* bstInsert(OrderNode* root, Order o) {
  if (root == NULL)
    return bstCreateNode(o);

  if (o.orderId < root->data.orderId)
    root->left = bstInsert(root->left, o);
  else
    root->right = bstInsert(root->right, o);

  return root;
}

// Recursive search (same idea as Lab 6, Example 7), but returns the node.
OrderNode* bstSearch(OrderNode* root, int id) {
  if (root == NULL)
    return NULL;

  if (id == root->data.orderId)
    return root;

  if (id < root->data.orderId)
    return bstSearch(root->left, id);
  else
    return bstSearch(root->right, id);
}

// Count nodes: 1 (this node) + nodes in left + nodes in right.
int bstCount(OrderNode* root) {
  if (root == NULL)
    return 0;
  return 1 + bstCount(root->left) + bstCount(root->right);
}

// Traversals (same idea as Lab 6, Examples 3, 4, 5).
void bstInorder(OrderNode* root) {
  if (root == NULL)
    return;
  bstInorder(root->left);
  bstPrintOrder(root->data);
  bstInorder(root->right);
}

void bstPreorder(OrderNode* root) {
  if (root == NULL)
    return;
  bstPrintOrder(root->data);
  bstPreorder(root->left);
  bstPreorder(root->right);
}

void bstPostorder(OrderNode* root) {
  if (root == NULL)
    return;
  bstPostorder(root->left);
  bstPostorder(root->right);
  bstPrintOrder(root->data);
}

// Smallest node in a subtree = keep going left.
// (Used to find the inorder successor.)
OrderNode* bstMinNode(OrderNode* root) {
  while (root->left != NULL)
    root = root->left;
  return root;
}

// Recursive delete (same idea as Lab 6, Example 9).
OrderNode* bstDelete(OrderNode* root, int id) {
  if (root == NULL)
    return NULL;

  if (id < root->data.orderId) {
    root->left = bstDelete(root->left, id);
  }
  else if (id > root->data.orderId) {
    root->right = bstDelete(root->right, id);
  }
  else {
    // Found the node. Case 1 and 2: 0 or 1 child.
    if (root->left == NULL) {
      OrderNode* temp = root->right;
      delete root;
      return temp;
    }
    if (root->right == NULL) {
      OrderNode* temp = root->left;
      delete root;
      return temp;
    }

    // Case 3: 2 children. Copy the successor's data here,
    // then delete the successor from the right subtree.
    OrderNode* succ = bstMinNode(root->right);
    root->data = succ->data;
    root->right = bstDelete(root->right, succ->data.orderId);
  }
  return root;
}

// ---------------------------------------------------------
// Functions declared in OrderBST.h
// ---------------------------------------------------------

bool isTreeEmpty() {
  return orderRoot == NULL;
}

int countOrders() {
  return bstCount(orderRoot);
}

// Returns false if the id is invalid or already exists.
bool insertOrder(Order o) {
  if (o.orderId <= 0) {
    cout << "Invalid order id: " << o.orderId << endl;
    return false;
  }
  if (searchOrder(o.orderId) != NULL)
    return false;  // duplicate id

  orderRoot = bstInsert(orderRoot, o);
  return true;
}

// Returns a pointer to the order inside the tree, or NULL if not found.
Order* searchOrder(int id) {
  OrderNode* node = bstSearch(orderRoot, id);
  if (node == NULL)
    return NULL;
  return &(node->data);
}

// Returns false if the id is not in the tree (also when the tree is empty).
bool deleteOrder(int id) {
  if (searchOrder(id) == NULL)
    return false;

  orderRoot = bstDelete(orderRoot, id);
  return true;
}

void inorderOrders() {
  if (orderRoot == NULL) {
    cout << "No orders in the tree." << endl;
    return;
  }
  bstInorder(orderRoot);
}

void preorderOrders() {
  if (orderRoot == NULL) {
    cout << "No orders in the tree." << endl;
    return;
  }
  bstPreorder(orderRoot);
}

void postorderOrders() {
  if (orderRoot == NULL) {
    cout << "No orders in the tree." << endl;
    return;
  }
  bstPostorder(orderRoot);
}
