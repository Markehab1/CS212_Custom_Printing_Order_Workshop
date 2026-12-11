// Checks for the material list and its three sorting functions.
// Compile from the project folder:
// g++ Tests/test_abdulrahman.cpp Source_Code/MaterialList.cpp Source_Code/Sorting.cpp -o test_abdulrahman.exe

#include <iostream>
#include "../Source_Code/MaterialList.h"
#include "../Source_Code/Sorting.h"
using namespace std;

Material canvas = {10, "Canvas", 15.75, 7};
Material paper = {20, "Paper", 3.25, 38};
Material cotton = {30, "Cotton", 11.5, 14};
Material vinyl = {40, "Vinyl", 21.9, 0};
Material card = {50, "Card", 3.25, 5}; // Paper and Card have the same price.

// Show the result of each check.
void check(bool result, string message)
{
  if (result)
    cout << "[PASS] " << message << endl;
  else
    cout << "[FAIL] " << message << endl;
}

// Start each sort with the same unsorted list.
void loadMaterials()
{
  while (!isMaterialListEmpty())
  {
    deleteMaterial(materialHead->data.id);
  }
  addMaterial(vinyl);
  addMaterial(canvas);
  addMaterial(paper);
  addMaterial(cotton);
  addMaterial(card);
}

int main()
{
  cout << "1. Empty list" << endl;
  sortMaterialsByPrice();
  bubbleSortMaterialsByPrice();
  insertionSortMaterialsByPrice();
  check(isMaterialListEmpty(), "The list is still empty after sorting");
  check(findMaterial(10) == NULL, "Find returns NULL on an empty list");
  check(!deleteMaterial(10), "Delete returns false on an empty list");

  cout << "\n2. One material" << endl;
  check(addMaterial(canvas), "Add Canvas");
  sortMaterialsByPrice();
  bubbleSortMaterialsByPrice();
  insertionSortMaterialsByPrice();
  check(countMaterials() == 1, "There is still one material after sorting");

  cout << "\n3. Add, find and update" << endl;
  Material badPrice = {60, "Bad", -1, 5};
  Material badStock = {70, "Bad", 5, -1};
  check(addMaterial(paper), "Add Paper");
  check(addMaterial(vinyl), "Add Vinyl");
  check(addMaterial(cotton), "Add Cotton");
  check(!addMaterial(canvas), "Reject a duplicate ID");
  check(!addMaterial(badPrice), "Reject a negative price");
  check(!addMaterial(badStock), "Reject a negative stock quantity");
  check(findMaterial(20) != NULL, "Find Paper");
  check(updateMaterial(40, 25, 3), "Update Vinyl");
  check(!updateMaterial(999, 25, 3), "Reject an update for a missing ID");

  cout << "\n4. Delete materials" << endl;
  // Current order: Canvas, Paper, Vinyl, Cotton.
  check(deleteMaterial(20), "Delete Paper from the middle");
  check(deleteMaterial(10), "Delete Canvas from the front");
  check(deleteMaterial(30), "Delete Cotton from the end");
  check(!deleteMaterial(999), "Reject a delete for a missing ID");
  displayMaterials(); // Should show only Vinyl.

  cout << "\n5. List before sorting" << endl;
  loadMaterials();
  displayMaterials();
  cout << "Expected price order: Paper and Card first, then Cotton, Canvas, Vinyl" << endl;

  cout << "\n6. Selection sort" << endl;
  loadMaterials();
  sortMaterialsByPrice();
  displayMaterials();

  cout << "\n7. Bubble sort" << endl;
  loadMaterials();
  bubbleSortMaterialsByPrice();
  displayMaterials();

  cout << "\n8. Insertion sort" << endl;
  loadMaterials();
  insertionSortMaterialsByPrice();
  displayMaterials();

  return 0;
}
