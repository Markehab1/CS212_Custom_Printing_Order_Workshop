#include <iostream>
#include "ProductionQueue.h"
using namespace std;

//===== circular queue data (production line) =====
int queueArr[QUEUE_SIZE]; // this array stores order IDs waiting for production
int qFront = -1;  // we start with -1 bc the queue is empty
int qRear = -1;  // points to the last order in the queue (-1 also is empty)

//================= is Queue Empty =================
// check if the queue is empty
bool isQueueEmpty(){
  return( qFront == -1 ); // if front is -1 then the queue is empty
}


//================= is Queue Full =================
// check if the queue is full
bool isQueueFull(){
  return((qRear + 1) % QUEUE_SIZE == qFront); // if the next position of rear is front then the queue is full
}

//================= enqueue order =================
// add new order to the queue
bool enqueueOrder(int orderId){
// order ID must be positive number if not then return false
  if(orderId <= 0){ // check for invalid order ID
    cout<<"invalid order ID"<<"\n";
    return false; //the order was not added
}

//check if full
 if (isQueueFull()){
    cout<<"Queue is full"<<"\n";// we cannot add more orders
    return false;
 }

// if the queue is empty  this is the first order
if(qFront == -1){
  qFront = qRear = 0;// front and rear point to the same position
}
else{
 qRear =(qRear + 1) % QUEUE_SIZE;// move rear to the next position
 // % makes it go back to 0 when it reaches the end of the array
}

//store the new order ID at the rear position
queueArr[qRear] = orderId;
cout<< "Order "<< orderId << " added to the production line"<<"\n";// print the order ID that was added
return true;
}

//================= queue size =================
//return the number of orders
int queueSize(){

  if (isQueueEmpty())// if the queue is empty return 0 has no orders
    return 0;

    // if the rear is greater than or equal to front the queue did not wrap around the array
    else if (qRear >= qFront)
      return (qRear - qFront + 1);
// if the rear is less than front the queue wrapped around
      else
        return (QUEUE_SIZE - qFront + qRear + 1);
}

//================= front order =================
// return the first order without removing it
int frontOrder(){

  if(isQueueEmpty()){ // check if the queue is empty
    cout<<"Queue is empty"<<"\n";
    return -1; // -1 means there is no order to return

  }
  return queueArr[qFront]; // return the order at the front position
}

//================= dequeue order =================
// remove and return the first order
int dequeueOrder(){

// cannot remove anything from an empty queue
  if(isQueueEmpty()){
    cout<<"Queue is empty"<<"\n";
    return -1;
  }

  int orderId = queueArr[qFront]; // save the first order before moving front to next position

  cout<<"Order "<<orderId << " removed from the production line"<<"\n";

  // if front and rear are the same then there was only one order in the queue
  if(qFront == qRear){
    qFront = qRear = -1; // so after removing it the queue is empty
  }
  else{
    qFront = (qFront + 1) % QUEUE_SIZE; // move front to the next order
    // % makes it go back to 0 at the end of the array
  }
  return orderId; // return the order that was removed
}

//================= display queue =================
// display all the orders in the queue
void displayQueue(){

  // check if there are any orders to display
  if(isQueueEmpty()){
    cout<<"Queue is empty"<<"\n";
    return;
  }

  cout<<"orders in the production line:"<<"\n";

  int i = qFront; // start from the first order
  while(true){  // loop until we reach the rear order
    cout<<queueArr[i]<<" ";  // print the current order

    if(i == qRear) // stop when we reach the last order
      break;

      i = (i + 1) % QUEUE_SIZE; // move to the next position
      // % makes the index go back to 0 if needed
    }
    cout<<"\n";// print a new line after displaying the queue
}
