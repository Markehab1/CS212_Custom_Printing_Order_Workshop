#include <iostream>
#include "RevisionStack.h"
using namespace std;

//we are using a stack to store the rivisions of the designs, so that we can go back to the previous design if needed. the stack uses the LIFO (Last In First Out) principle.

Revision stackArr[STACK_SIZE];//this is an array called stackArr, it will be storing the design revisions,and the size of the array is set to 100, which is defined by the constant STACK_SIZE.
int top = -1;//the top =-1 means the top is empty, (we start at 0).

bool isStackEmpty() {    //here we are using boolean function to check if the stack is empty or not.
  return (top == -1);  //if the top is -1, it means that the stack is empty, so it returns true, otherwise it will return false.
}

bool isStackFull() {  //we ues the boolean function to check if the stack is full.
  return (top == STACK_SIZE - 1);  //if the top is equal to the size of the stack -1, it means that the stack is full, so it returns true, otherwise it will return false.
}

                            //the 'r' in the function is a reference to a Revision object.
bool pushRevision(Revision r) {  //here we are using the boolean function to push a revision into the stack, it takes a Revision object as an argument.
  if (isStackFull()) {  //we called the isStackFull() function  to check if the stack is full fist before pushing the new revision into the stack,if its full, it will return true, and if its empty it will return false.
    cout << "Stack is Full (Overflow)" << endl;
    return false;
  }
  top++; //here if the stack is not full, we increment the top by 1, and then we add the new revision.
  stackArr[top] = r; //we add the new revision to the stackArr at the index of top.
  return true;
}
bool popRevision(Revision &r) {  //here the pop function is used to remove the top revision from the stack and pass it to the reference variable 'r'.
  
  if (isStackEmpty()) { //we call the isStackEmpty() function to check if the stack is empty before popping the top revision from the stack, if its empty, it will return true, and if its not empty it will return false.
    cout << "Stack is Empty (Underflow)" << endl; //we can not pop from an empty stack, its called underflow.
    return false;
  }
  r = stackArr[top];   //if the stack is not empty, we assign the top revision to the reference variable 'r'.
  top--; //we decrement the top by 1, to remove the top revision from the stack. (thats how popping works)
  return true;
}

bool peekRevision(Revision &r) {  //here the peek function is used to only look at the top revision of the stack without removing anything.
  if (isStackEmpty()) {  //fisrt we check if the stack is empty, if it is, we can not peek, so we return false.
    cout << "Stack is Empty" << endl;
    return false;
  }
  r = stackArr[top];  //if the stack is not empty, we assign the top revision to the reference variable 'r', and we do not remove it from the stack.
  return true;
}

int stackSize() {  //this function is uesd to return the size of the stack, which is the number of revisions in the stack.(we didnt used a boolean function here because we want to return the size of the stack, not just true or false.)
  return top + 1; //we return top + 1 because the top is the index of the last revision in the stack, and the size of the stack is the number of revisions in the stack, which is top + 1.
}

void displayRevisions() {  //we use void function to display the revisions in the stack, it does not return anything, it just prints the revisions in the stack. 
  if (isStackEmpty()) {  //we check if the stack is empty, if it is, we print "No design revisions" and return.
    cout << "No design revisions" << endl;
    return;
  }
  for (int i = top; i >= 0; i--) {  //here we use a for loop to go throuh the stack from top to bottom.
    cout << "Order #" << stackArr[i].orderId  //this is to print the order id of each revision in the stack.
         << " | Old design: " << stackArr[i].oldDesign << endl;  //and this is to print the old design of each revision in the stack.
  }
}