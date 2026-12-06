#include <iostream>
#include "OrderBST.h"
#include "Models.h"
using namespace std;

// Global Root
OrderNode* orderRoot = NULL;

// Create a new node
OrderNode* orderBST_createNode(Order order)
{
    OrderNode* newNode = new OrderNode;

    newNode->data = order;
    newNode->left = NULL;
    newNode->right = NULL;

    return newNode;
}

// Recursive Insert Helper
OrderNode* orderBST_recursiveInsert(OrderNode* root, Order order)
{
    if (root == NULL)
    {
        return orderBST_createNode(order);
    }

    if (order.orderId < root->data.orderId)
    {
        root->left = orderBST_recursiveInsert(root->left, order);
    }
    else if (order.orderId > root->data.orderId)
    {
        root->right = orderBST_recursiveInsert(root->right, order);
    }

    return root;
}

// Recursive Search Helper (Slide 21)
OrderNode* orderBST_search(OrderNode* root, int id)
{
    if (root == NULL)
    {
        return NULL;
    }

    if (id == root->data.orderId)
    {
        return root;
    }

    if (id < root->data.orderId)
    {
        return orderBST_search(root->left, id);
    }
    else
    {
        return orderBST_search(root->right, id);
    }
}

// Search Order (returns pointer to order inside the tree, or NULL if not found)
Order* searchOrder(int id)
{
    OrderNode* found = orderBST_search(orderRoot, id);

    if (found == NULL)
    {
        return NULL;
    }
    else
    {
        return &(found->data);
    }
}

// Insert Order
bool insertOrder(Order o)
{
    if (o.orderId <= 0)
    {
        return false;
    }

    if (searchOrder(o.orderId) != NULL)
    {
        return false;
    }

    orderRoot = orderBST_recursiveInsert(orderRoot, o);

    return true;
}

// Get Inorder Successor Helper (Slide 27)
OrderNode* orderBST_getSuccessor(OrderNode* curr)
{
    curr = curr->right;
    while (curr != NULL && curr->left != NULL)
    {
        curr = curr->left;
    }
    return curr;
}

// Recursive Delete Helper (Slide 27)
OrderNode* orderBST_recursiveDelete(OrderNode* root, int id)
{
    if (root == NULL)
    {
        return root;
    }

    if (id < root->data.orderId)
    {
        root->left = orderBST_recursiveDelete(root->left, id);
    }
    else if (id > root->data.orderId)
    {
        root->right = orderBST_recursiveDelete(root->right, id);
    }
    else
    {
        // Node with 0 or 1 child
        if (root->left == NULL)
        {
            OrderNode* temp = root->right;
            delete root;
            return temp;
        }
        if (root->right == NULL)
        {
            OrderNode* temp = root->left;
            delete root;
            return temp;
        }

        // Node with 2 children
        OrderNode* succ = orderBST_getSuccessor(root);
        root->data = succ->data;
        root->right = orderBST_recursiveDelete(root->right, succ->data.orderId);
    }

    return root;
}

// Delete Order
bool deleteOrder(int id)
{
    if (searchOrder(id) == NULL)
    {
        return false;
    }

    orderRoot = orderBST_recursiveDelete(orderRoot, id);
    return true;
}

// Check if Tree is Empty
bool isTreeEmpty()
{
    return orderRoot == NULL;
}

// Recursive Count Helper
int orderBST_count(OrderNode* root)
{
    if (root == NULL)
    {
        return 0;
    }

    return 1 + orderBST_count(root->left)
             + orderBST_count(root->right);
}

// Count Orders
int countOrders()
{
    return orderBST_count(orderRoot);
}

// Print Single Order Helper
void orderBST_printOrder(Order order)
{
    cout << "Order ID: " << order.orderId
         << " | Customer: " << order.customer
         << " | Material ID: " << order.materialId
         << " | Qty: " << order.qty
         << " | Design: " << order.design
         << " | Status: " << order.status << endl;
}

// Recursive Inorder Helper (Left -> Root -> Right)
void orderBST_inorder(OrderNode* root)
{
    if (root == NULL)
    {
        return;
    }

    orderBST_inorder(root->left);
    orderBST_printOrder(root->data);
    orderBST_inorder(root->right);
}

// Inorder Traversal Wrapper
void inorderOrders()
{
    if (isTreeEmpty())
    {
        cout << "No orders available in the system." << endl;
        return;
    }

    orderBST_inorder(orderRoot);
}

// Recursive Preorder Helper (Root -> Left -> Right)
void orderBST_preorder(OrderNode* root)
{
    if (root == NULL)
    {
        return;
    }

    orderBST_printOrder(root->data);
    orderBST_preorder(root->left);
    orderBST_preorder(root->right);
}

// Preorder Traversal Wrapper
void preorderOrders()
{
    if (isTreeEmpty())
    {
        cout << "No orders available in the system." << endl;
        return;
    }

    orderBST_preorder(orderRoot);
}

// Recursive Postorder Helper (Left -> Right -> Root)
void orderBST_postorder(OrderNode* root)
{
    if (root == NULL)
    {
        return;
    }

    orderBST_postorder(root->left);
    orderBST_postorder(root->right);
    orderBST_printOrder(root->data);
}

// Postorder Traversal Wrapper
void postorderOrders()
{
    if (isTreeEmpty())
    {
        cout << "No orders available in the system." << endl;
        return;
    }

    orderBST_postorder(orderRoot);
}
