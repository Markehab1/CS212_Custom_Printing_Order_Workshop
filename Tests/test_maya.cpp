#include <iostream>
#include "../Source_Code/ProductionQueue.h"
using namespace std;
// prints PASS or FAIL
// This function checks if a test passes or fails
// It receives a Boolean value (true or false)
// If the condition is true print PASS
// Otherwise print FAIL
void check(bool ok) {
  if (ok)
    cout << "PASS" << endl;
  else
    cout << "FAIL" << endl;
}
int main() {
  // ===== Empty queue =====
  cout << "Test 1 - new queue is empty: "; //Check if the new queue is empty
  check(isQueueEmpty());

  cout << "Test 2 - new queue is NOT full: "; //Check if the new queue is not full
  check(!isQueueFull());

  // ===== Normal + invalid =====
  cout << "Test 3 - add order 101: ";// Test Add a valid order with ID 101
  check(enqueueOrder(101));

  cout << "Test 4 - queue is NOT empty after adding: "; //Check if the queue is not empty after adding an order
  check(!isQueueEmpty());

  cout << "Test 5 - reject invalid ID -5: ";// Test rejecting an invalid order with ID -5
  check(!enqueueOrder(-5));

  // ===== One item =====
  cout << "Test 6 - size is 1: ";// Test Check that the queue size is 1.
  check(queueSize() == 1);

  cout << "Test 7 - front is 101: ";// Test Check that the first element is 101.
  check(frontOrder() == 101);

  // ===== FIFO order =====
  enqueueOrder(102);
  enqueueOrder(103);
  // Add two more orders: 102 and 103
  cout << "Test 8 - size is 3: ";// Test Check that the queue contains 3 elements
  check(queueSize() == 3);

  displayQueue();// Display all queue elements

  cout << "Test 9 - first out is 101 (FIFO): ";// Remove the first element and check FIFO
  check(dequeueOrder() == 101);

  cout << "Test 10 - front is now 102: ";// Check that the new front is 102
  check(frontOrder() == 102);

  dequeueOrder();
  dequeueOrder();
  // Remove the remaining two elements
  cout << "Test 11 - queue is empty again: ";// Check that the queue is empty again
  check(isQueueEmpty());

  // ===== Operations on empty queue =====
  cout << "Test 12 - dequeue on empty returns -1: ";// Check that dequeue returns -1 when the queue is empty
  check(dequeueOrder() == -1);

  cout << "Test 13 - front on empty returns -1: ";// Check that front returns -1 when the queue is empty
  check(frontOrder() == -1);

  cout << "Test 14 - display on empty: ";// Display the empty queue
  displayQueue();

  // ===== Full queue (50) =====
  for (int i = 1; i <= QUEUE_SIZE; i++)// Add 50 orders using a for loop
    enqueueOrder(200 + i);

  cout << "Test 15 - queue is full after 50 orders: ";// Check that the queue is full
  check(isQueueFull());

  cout << "Test 16 - order 999 is refused: ";// Check that adding order 51 is refused
  check(!enqueueOrder(999));

  cout << "Test 17 - size is 50: ";// Check that the queue size is 50
  check(queueSize() == QUEUE_SIZE);

  // ===== Wrap-around (circular) =====
  dequeueOrder();
  dequeueOrder();
  dequeueOrder();
  // Remove the first three orders
  cout << "Test 18 - size is 47 after 3 removes: ";// Check that the queue size is now 47
  check(queueSize() == 47);

  cout << "Test 19 - can add again after removing (wrap): ";// Check that a new order can be added using wrap-around
  check(enqueueOrder(301));

  enqueueOrder(302);
  enqueueOrder(303);
  // Add two more orders
  cout << "Test 20 - full again, size 50: ";// Check that the queue is full again and its size is 50
  check(isQueueFull() && queueSize() == QUEUE_SIZE);

  cout << "Test 21 - front is 204 (oldest order): ";// Check that the front is still 204
  check(frontOrder() == 204);

  displayQueue();// Display the final queue

  return 0;// Return 0 to indicate that the program finished successfully
}
