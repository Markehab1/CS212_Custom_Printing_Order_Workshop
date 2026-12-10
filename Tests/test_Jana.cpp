#include <iostream>
#include"../Source_Code/Search.h"
using namespace std;
// Initialize the head pointer of the linked list
MaterialNode* materialHead = NULL;
int main(){
// Create three nodes for testing the search function
  MaterialNode* first = new MaterialNode;
  MaterialNode* second = new MaterialNode;
  MaterialNode* third = new MaterialNode;
  // Store material information in each node
first->data.id = 1;
first->data.name = "cotton";
second->data.id = 2;
second->data.name = "Leather";
third->data.id = 3;
third->data.name = "Wood";
// Connect the nodes to form a linked list
materialHead = first;
first->next = second;
second->next = third;
third->next = NULL;
// Test 1: searching for an existing material
Material* result = searchMaterialByName("Leather");

if(result != NULL){
    cout<<"Material found: "<<result->name<<endl;
}
else{
    cout<<"Material not found"<<endl;
}

  // Test 2: searching using lowercase letters
result = searchMaterialByName("leather");

if(result != NULL){
    cout<<"Material found: "<<result->name<<endl;
}
else{
    cout<<"Material not found"<<endl;
}
// Test 3: searching using uppercase letters
result = searchMaterialByName("LEATHER");
if (result != NULL){
  cout<<"Material found: "<<result->name<<endl;
} else {
  cout<<"Material not found"<<endl;
}
// Test 4: searching for a non-existing material
result = searchMaterialByName("silk");
if (result !=NULL){
  cout<<"Material found: "<<result->name<<endl;
} else {
  cout<<"Material not found"<<endl;
}
// Test 5: searching in a linked list with only one node
first->next = NULL; // disconnecting the second and third nodes
materialHead = first; // only one node in the linked list
result = searchMaterialByName("cotton");
if(result != NULL){
  cout<<"Material found: "<<result->name<<endl;
} else {
  cout<<"Material not found"<<endl;
}
// Test 6: searching in an empty linked list
materialHead = NULL; // Set the head to NULL to make the linked list empty
result = searchMaterialByName("Leather");
if(result != NULL){
  cout<<"Material found: "<<result->name<<endl;
} else {
  cout<<"Material not found"<<endl;
}
// Test 7: searching with an empty name
materialHead = first;
result = searchMaterialByName("");

if(result != NULL){
    cout << "Material found: " << result->name << endl;
}
else{
    cout << "Material not found" << endl;
}
// Test 8: searching for the last material in the linked list
first->next = second;
second->next = third;
third->next = NULL;
materialHead = first;

result = searchMaterialByName("Wood");

if(result != NULL){
    cout << "Material found: " << result->name << endl;
}
else{
    cout << "Material not found" << endl;
}
// Release the allocated memory
delete first;
delete second;
delete third;
return 0;
}

