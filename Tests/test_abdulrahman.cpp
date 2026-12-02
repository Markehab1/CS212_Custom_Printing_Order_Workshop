#include "Sorting.h"
#include <iostream>
using namespace std;

int main() {
  cout << "empty list" << endl;
  sortMaterialsByPrice();
  displayMaterials();

  if (deleteMaterial(1) || findMaterial(1) != nullptr) {
    cout << "empty list test failed" << endl;
  }

  cout << endl << "one material" << endl;
  if (!addMaterial({1, "T-shirt", 120, 5}) || countMaterials() != 1) {
    cout << "first material was not added correctly" << endl;
  }

  sortMaterialsByPrice();
  displayMaterials();

//---------------------------------------------------------------------//
  cout << endl << "invalid inputs" << endl;
  if (addMaterial({1, "Duplicate", 20, 1}) ||
      addMaterial({4, "Invalid", -1, 1}) ||
      addMaterial({4, "Invalid", 1, -1}) ||
      updateMaterial(1, -1, 5) ||
      updateMaterial(1, 120, -1) ||
      updateMaterial(99, 10, 5)) {
    cout << "an invalid input was accepted" << endl;
  } else {
    cout << "duplicate id, negative values and missing id rejected" << endl;
  }

  if (!addMaterial({2, "Mug", 60, 8}) ||
      !addMaterial({3, "Paper", 10, 20}) ||
      countMaterials() != 3) {
    cout << "adding materials failed" << endl;
  }

  Material* found = findMaterial(2);
  if (found == nullptr) {
    cout << "search for mug failed" << endl;
  } else {
    cout << endl << "found: " << found->name << endl;
  }

  //----------------------------------------------------------------------//
  cout << endl << "first sort - expected: Paper, Mug, T-shirt" << endl;
  sortMaterialsByPrice();
  displayMaterials();

  if (!updateMaterial(1, 5, 5)) {
    cout << "updating t-shirt failed" << endl;
  }

  cout << endl << "after update and sort - expected: T-shirt, Paper, Mug" << endl;
  sortMaterialsByPrice();
  displayMaterials();

  if (!deleteMaterial(2) || !deleteMaterial(1) ||
      !deleteMaterial(3) || !isMaterialListEmpty()) {
    cout << "deleting materials failed" << endl;
  }

  cout << endl << "after deleting all materials" << endl;
  displayMaterials();

  return 0;
}
