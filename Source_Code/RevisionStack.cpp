#include <iostream>
#include "RevisionStack.h"
using namespace std;

Revision stackArr[STACK_SIZE];
int top = -1;

bool isStackEmpty() {
  return (top == -1);
}

bool isStackFull() {
  return (top == STACK_SIZE - 1);
}

bool pushRevision(Revision r) {
  if (isStackFull()) {
    cout << "Stack is Full (Overflow)" << endl;
    return false;
  }
  top++;
  stackArr[top] = r;
  return true;
}

bool popRevision(Revision &r) {
  if (isStackEmpty()) {
    cout << "Stack is Empty (Underflow)" << endl;
    return false;
  }
  r = stackArr[top];
  top--;
  return true;
}

bool peekRevision(Revision &r) {
  if (isStackEmpty()) {
    cout << "Stack is Empty" << endl;
    return false;
  }
  r = stackArr[top];
  return true;
}

int stackSize() {
  return top + 1;
}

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