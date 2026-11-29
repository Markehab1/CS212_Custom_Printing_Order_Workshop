 #include <iostream>
#include "../Source_Code/Search.h"

using namespace std;

// Define the head of the linked list
MaterialNode* materialHead = NULL;

int main() {

  // Create three materials
  MaterialNode* first = new MaterialNode;
  MaterialNode* second = new MaterialNode;
  MaterialNode* third = new MaterialNode;

  // Store material information
  first->data.id = 1;
  first->data.name = "T-shirt";

  second->data.id = 2;
  second->data.name = "Mug";

  third->data.id = 3;
  third->data.name = "Paper";

  // Connect the linked list nodes
  materialHead = first;
  first->next = second;
  second->next = third;
  third->next = NULL;

  // Test 1: Search for an existing material
  Material* result = searchMaterialByName("Mug");

  if (result != NULL)
    cout << "Material found: " << result->name << endl;
  else
    cout << "Material not found" << endl;
      // Test 2: Search using lowercase letters
  result = searchMaterialByName("mug");
  if (result != NULL) cout << "Material found: " << result->name << endl;
  else cout << "Material not found" << endl;

  // Test 3: Search using uppercase letters
  result = searchMaterialByName("MUG");
  if (result != NULL) cout << "Material found: " << result->name << endl;
  else cout << "Material not found" << endl;

  // Test 4: Search for a non-existing material
  result = searchMaterialByName("Shoes");

  if (result != NULL)
    cout << "Material found: " << result->name << endl;
  else
    cout << "Material not found" << endl;
      // Test 5: Search in a linked list with one node
  first->next = NULL;
  materialHead = first;

  result = searchMaterialByName("T-shirt");

  if (result != NULL)
    cout << "Material found: " << result->name << endl;
  else
    cout << "Material not found" << endl;
      // Test 6: Search using an empty name
  result = searchMaterialByName("");

  if (result != NULL)
    cout << "Material found: " << result->name << endl;
  else
    cout << "Material not found" << endl;

  // Test 7: Search in an empty linked list
  materialHead = NULL;

  result = searchMaterialByName("Mug");

  if (result != NULL)
    cout << "Material found: " << result->name << endl;
  else
    cout << "Material not found" << endl;

  // Release allocated memory
  delete first;
  delete second;
  delete third;

  return 0;
}
