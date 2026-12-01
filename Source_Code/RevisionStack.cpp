// RevisionStack.cpp
// Stack (array, LIFO) that stores old designs so the user can Undo a design change.
// The last design saved is the first one restored (Last In, First Out).

#include <iostream>
#include "RevisionStack.h"
using namespace std;

// ===== Stack data =====
Revision stackArr[STACK_SIZE];  // holds up to 100 old designs
int top = -1;                   // index of the newest revision; -1 means the stack is empty

// ================= isStackEmpty =================
// The stack is empty when top has not moved from -1
bool isStackEmpty() {
  return (top == -1);
}

// ================= isStackFull =================
// The stack is full when top is at the last index of the array (99)
bool isStackFull() {
  return (top == STACK_SIZE - 1);
}

// ================= pushRevision =================
// Saves an old design on top of the stack (called before changing a design)
// Returns false if there is no space left
bool pushRevision(Revision r) {
  if (isStackFull()) {
    cout << "Stack is Full (Overflow)" << endl;
    return false;
  }
  top++;              // move to the next free place
  stackArr[top] = r;  // store the revision there
  return true;
}

// ================= popRevision =================
// Removes the newest revision and gives it back through r (used by Undo)
// r is passed by reference (&), so the caller receives the removed revision
// Returns false if the stack is empty
bool popRevision(Revision &r) {
  if (isStackEmpty()) {
    cout << "Stack is Empty (Underflow)" << endl;
    return false;
  }
  r = stackArr[top];  // copy the newest revision to the caller
  top--;              // remove it from the stack
  return true;
}

// ================= peekRevision =================
// Gives back the newest revision through r WITHOUT removing it
// Returns false if the stack is empty
bool peekRevision(Revision &r) {
  if (isStackEmpty()) {
    cout << "Stack is Empty" << endl;
    return false;
  }
  r = stackArr[top];  // copy only, top does not change
  return true;
}

// ================= stackSize =================
// Number of revisions = top + 1 (because indexes start from 0)
int stackSize() {
  return top + 1;
}

// ================= displayRevisions =================
// Prints the revisions from the top (newest) down to the bottom (oldest)
void displayRevisions() {
  if (isStackEmpty()) {
    cout << "No design revisions" << endl;
    return;
  }
  for (int i = top; i >= 0; i--) {
    cout << "Order #" << stackArr[i].orderId
         << " | Old design: " << stackArr[i].oldDesign << endl;
  }
}