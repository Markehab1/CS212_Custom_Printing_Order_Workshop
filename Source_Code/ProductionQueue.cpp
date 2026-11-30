#include <iostream>
#include "ProductionQueue.h"
using namespace std;

// ===== Circular Queue data (production line) =====
int queueArr[QUEUE_SIZE];  // stores order IDs waiting for production
int qFront = -1;           // index of the first order (-1 = empty)
int qRear = -1;            // index of the last order  (-1 = empty)

// ================= isQueueEmpty =================
bool isQueueEmpty() {
  return (qFront == -1);
}
// ================= isQueueFull =================
bool isQueueFull() {
  return ((qRear + 1) % QUEUE_SIZE == qFront);
}
// ================= enqueueOrder =================
bool enqueueOrder(int orderId) {
  // Check invalid ID
  if (orderId <= 0) {
    cout << "Invalid order ID" << endl;
    return false;
  }

  // Check if Full
  if (isQueueFull()) {
    cout << "Queue is Full (Overflow)" << endl;
    return false;
  }

  if (qFront == -1) {   // first order
    qFront = qRear = 0;
  }
  else {
    qRear = (qRear + 1) % QUEUE_SIZE;
  }

  queueArr[qRear] = orderId;
  cout << "Order " << orderId << " added to the production line" << endl;
  return true;
}
int queueSize() {

    if (isQueueEmpty())
        return 0;

    else if (qRear >= qFront)
        return (qRear - qFront + 1);

    else
        return (QUEUE_SIZE - qFront + qRear + 1);
}
int frontOrder() {

    if (isQueueEmpty()) {
        cout << "Queue is Empty" << endl;
        return -1;
    }

    return queueArr[qFront];
}

int dequeueOrder() {

    if (isQueueEmpty()) {
        cout << "Queue is Empty (Underflow)" << endl;
        return -1;
    }

    int orderId = queueArr[qFront];

    cout << "Order " << orderId
         << " removed from the production line" << endl;

    if (qFront == qRear) {
        qFront = qRear = -1;
    }
    else {
        qFront = (qFront + 1) % QUEUE_SIZE;
    }

    return orderId;
}
void displayQueue() {

    if (isQueueEmpty()) {
        cout << "Queue is Empty" << endl;
        return;
    }

    cout << "Orders waiting for production: ";

    int i = qFront;

    while (true) {

        cout << queueArr[i] << " ";

        if (i == qRear)
            break;

        i = (i + 1) % QUEUE_SIZE;
    }

    cout << endl;
}
