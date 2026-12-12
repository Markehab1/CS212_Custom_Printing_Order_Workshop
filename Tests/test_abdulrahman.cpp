#include "../Source_Code/MaterialList.h"
#include "../Source_Code/Sorting.h"
#include <iostream>
using namespace std;

// Print whether the current check passed or failed
void check(bool passed, const char *message)
{
  if (passed)
    cout << "[PASS] " << message << endl;
  else
    cout << "[FAIL] " << message << endl;
}

// Remove the old nodes and load the same unsorted materials before each sort
void loadMaterials()
{
  while (!isMaterialListEmpty())
  {
    deleteMaterial(materialHead->data.id);
  }

  addMaterial({10, "Canvas", 15.75, 7});
  addMaterial({40, "Vinyl", 21.90, 0});
  addMaterial({20, "Paper", 3.25, 38});
  addMaterial({30, "Cotton", 11.50, 14});
}

int main()
{
  // Each sample has an ID, a name, a price, and a stock quantity
  Material canvas = {10, "Canvas", 15.75, 7};
  Material paper = {20, "Paper", 3.25, 38};

  cout << "1-Empty list" << endl;
  check(isMaterialListEmpty() && countMaterials() == 0, "New list is empty");
  displayMaterials();
  check(findMaterial(10) == NULL, "Find on an empty list");
  check(!deleteMaterial(10), "Delete on an empty list");

  cout << "\n2-Add materials" << endl;
  check(addMaterial(canvas), "Add Canvas as the first material");
  check(addMaterial(paper), "Add Paper after Canvas");
  // Try an existing ID and make sure the list still holds two materials
  check(!addMaterial(canvas) && countMaterials() == 2, "Reject a duplicate ID");
  displayMaterials();

  cout << "\n3-Find materials" << endl;
  Material *found = findMaterial(20);
  // Check the pointer before reading the material it points to
  check(found != NULL && found->name == "Paper", "Find Paper by ID");
  check(findMaterial(999) == NULL, "Find a missing ID");

  cout << "\n4-Update Canvas" << endl;
  check(updateMaterial(10, 18.25, 12), "Update Canvas");
  // Read Canvas back to verify that the new price and stock were stored
  Material *updated = findMaterial(10);
  check(updated != NULL && updated->price == 18.25 && updated->stock == 12, "Check the new price and stock");

  // Add two more records so we can test deleting the head, middle, and tail
  cout << "\n5-Delete materials" << endl;
  addMaterial({30, "Cotton", 11.50, 14});
  addMaterial({40, "Vinyl", 21.90, 0});
  check(deleteMaterial(10) && findMaterial(10) == NULL, "Delete Canvas from the head");
  check(deleteMaterial(30) && findMaterial(30) == NULL, "Delete Cotton from the middle");
  check(deleteMaterial(40) && findMaterial(40) == NULL, "Delete Vinyl from the tail");
  check(countMaterials() == 1 && findMaterial(20) != NULL, "Only Paper is left");

  // Compare the printed lists before and after each sort
  cout << "\nExpected order: Paper, Cotton, Canvas, Vinyl" << endl;

  cout << "\n6-Selection Sort -> Before" << endl;
  loadMaterials();
  displayMaterials();
  sortMaterialsByPrice();
  cout << "After" << endl;
  displayMaterials();

  cout << "\n7. Bubble Sort -> Before" << endl;
  loadMaterials();
  displayMaterials();
  bubbleSortMaterialsByPrice();
  cout << "After" << endl;
  displayMaterials();

  cout << "\n8. Insertion Sort -> Before" << endl;
  loadMaterials();
  displayMaterials();
  insertionSortMaterialsByPrice();
  cout << "After" << endl;
  displayMaterials();

  return 0;
}
