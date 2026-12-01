// test_zeina.cpp - tests for RevisionStack.cpp
// Each check prints PASS or FAIL.

#include <iostream>
#include "../Source_Code/RevisionStack.h"
using namespace std;

// Prints PASS or FAIL
void check(bool ok) {
  if (ok)
    cout << "PASS" << endl;
  else
    cout << "FAIL" << endl;
}

// Builds a revision from an order ID and an old design
Revision makeRevision(int orderId, string oldDesign) {
  Revision r;
  r.orderId = orderId;
  r.oldDesign = oldDesign;
  return r;
}

int main() {
  Revision r;  // receives the revision from pop and peek

  // ===== Empty stack =====
  cout << "Test 1 - new stack is empty: ";
  check(isStackEmpty());

  cout << "Test 2 - new stack is NOT full: ";
  check(!isStackFull());

  cout << "Test 3 - size of a new stack is 0: ";
  check(stackSize() == 0);

  cout << "Test 4 - pop on empty returns false: ";
  check(!popRevision(r));

  cout << "Test 5 - peek on empty returns false: ";
  check(!peekRevision(r));

  cout << "Test 6 - display on empty: ";
  displayRevisions();

  // ===== One revision =====
  cout << "Test 7 - push a revision: ";
  check(pushRevision(makeRevision(101, "Logo A")));

  cout << "Test 8 - stack is NOT empty after push: ";
  check(!isStackEmpty());

  cout << "Test 9 - size is 1: ";
  check(stackSize() == 1);

  cout << "Test 10 - peek returns Logo A: ";
  check(peekRevision(r) && r.orderId == 101 && r.oldDesign == "Logo A");

  cout << "Test 11 - peek does not remove (size still 1): ";
  check(stackSize() == 1);

  // ===== LIFO order =====
  pushRevision(makeRevision(101, "Logo B"));
  pushRevision(makeRevision(102, "Text C"));

  cout << "Test 12 - size is 3: ";
  check(stackSize() == 3);

  cout << "Test 13 - display shows newest first:" << endl;
  displayRevisions();

  cout << "Test 14 - first pop is Text C (last in, first out): ";
  check(popRevision(r) && r.oldDesign == "Text C");

  cout << "Test 15 - second pop is Logo B: ";
  check(popRevision(r) && r.oldDesign == "Logo B");

  cout << "Test 16 - third pop is Logo A: ";
  check(popRevision(r) && r.oldDesign == "Logo A");

  cout << "Test 17 - stack is empty again: ";
  check(isStackEmpty());

  // ===== Full stack (100) =====
  for (int i = 1; i <= STACK_SIZE; i++)
    pushRevision(makeRevision(i, "Design"));

  cout << "Test 18 - stack is full after 100 pushes: ";
  check(isStackFull());

  cout << "Test 19 - size is 100: ";
  check(stackSize() == STACK_SIZE);

  cout << "Test 20 - push number 101 is refused: ";
  check(!pushRevision(makeRevision(999, "Extra")));

  cout << "Test 21 - top is still order 100: ";
  check(peekRevision(r) && r.orderId == 100);

  cout << "Test 22 - after one pop the stack is NOT full: ";
  popRevision(r);
  check(!isStackFull() && stackSize() == 99);

  return 0;
}