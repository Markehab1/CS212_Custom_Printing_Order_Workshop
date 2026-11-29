#include <iostream>
#include "../Source_Code/ProductionQueue.h"
using namespace std;
// prints PASS or FAIL
void check(bool ok) {
  if (ok)
    cout << "PASS" << endl;
  else
    cout << "FAIL" << endl;
}
int main() {
    cout << "Test 1 - new queue is empty: ";
  if (isQueueEmpty())
   cout << "PASS" << endl;
  else
    cout << "FAIL" << endl;

    cout << "Test 2 - new queue is NOT full: ";
  if (!isQueueFull())
   cout << "PASS" << endl;
  else
    cout << "FAIL" << endl;


    cout << "Test 3 - add order 101: ";
  if (enqueueOrder(101))
    cout << "PASS" << endl;
  else
    cout << "FAIL" << endl;

  cout << "Test 4 - queue is NOT empty after adding: ";
  if (!isQueueEmpty())
    cout << "PASS" << endl;
  else
    cout << "FAIL" << endl;

  cout << "Test 5 - reject invalid ID -5: ";
  if (!enqueueOrder(-5))
    cout << "PASS" << endl;
  else
    cout << "FAIL" << endl;

  // ===== Empty queue =====
  cout << "Test 1 - new queue is empty: ";
  check(isQueueEmpty());

  cout << "Test 2 - new queue is NOT full: ";
  check(!isQueueFull());

  // ===== Normal + invalid =====
  cout << "Test 3 - add order 101: ";
  check(enqueueOrder(101));

  cout << "Test 4 - queue is NOT empty after adding: ";
  check(!isQueueEmpty());

  cout << "Test 5 - reject invalid ID -5: ";
  check(!enqueueOrder(-5));

  // ===== One item =====
  cout << "Test 6 - size is 1: ";
  check(queueSize() == 1);

  cout << "Test 7 - front is 101: ";
  check(frontOrder() == 101);

  // ===== FIFO order =====
  enqueueOrder(102);
  enqueueOrder(103);
  cout << "Test 8 - size is 3: ";
  check(queueSize() == 3);

  displayQueue();

  cout << "Test 9 - first out is 101 (FIFO): ";
  check(dequeueOrder() == 101);

  cout << "Test 10 - front is now 102: ";
  check(frontOrder() == 102);

  dequeueOrder();
  dequeueOrder();
  cout << "Test 11 - queue is empty again: ";
  check(isQueueEmpty());

  // ===== Operations on empty queue =====
  cout << "Test 12 - dequeue on empty returns -1: ";
  check(dequeueOrder() == -1);

  cout << "Test 13 - front on empty returns -1: ";
  check(frontOrder() == -1);

  cout << "Test 14 - display on empty: ";
  displayQueue();

  // ===== Full queue (50) =====
  for (int i = 1; i <= QUEUE_SIZE; i++)
    enqueueOrder(200 + i);

  cout << "Test 15 - queue is full after 50 orders: ";
  check(isQueueFull());

  cout << "Test 16 - order 51 is refused: ";
  check(!enqueueOrder(999));

  cout << "Test 17 - size is 50: ";
  check(queueSize() == QUEUE_SIZE);

  // ===== Wrap-around (circular) =====
  dequeueOrder();
  dequeueOrder();
  dequeueOrder();
  cout << "Test 18 - size is 47 after 3 removes: ";
  check(queueSize() == 47);

  cout << "Test 19 - can add again after removing (wrap): ";
  check(enqueueOrder(301));

  enqueueOrder(302);
  enqueueOrder(303);
  cout << "Test 20 - full again, size 50: ";
  check(isQueueFull() && queueSize() == QUEUE_SIZE);

  cout << "Test 21 - front is 204 (oldest order): ";
  check(frontOrder() == 204);

  displayQueue();

  return 0;
}
