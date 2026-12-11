#include <iostream>
#include <string>
#include <cmath>
#include "MaterialList.h"
#include "Sorting.h"
using namespace std;

int passed = 0;
int failed = 0;

void check(bool result, string message)
{
  if (result)
  {
    cout << "[PASS] " << message << endl;
    passed++;
  }
  else
  {
    cout << "[FAIL] " << message << endl;
    failed++;
  }
}

Material makeMaterial(int id, string name, double price, int stock)
{
  Material material;
  material.id = id;
  material.name = name;
  material.price = price;
  material.stock = stock;
  return material;
}

void clearTestList()
{
  while (materialHead != NULL)
  {
    MaterialNode *oldHead = materialHead;
    materialHead = oldHead->next;
    delete oldHead;
  }
}

// Build the starting list without calling the function being tested.
void loadTestList(Material materials[], int count)
{
  clearTestList();
  for (int i = count - 1; i >= 0; i--)
  {
    MaterialNode *node = new MaterialNode;
    node->data = materials[i];
    node->next = materialHead;
    materialHead = node;
  }
}

bool sameMaterial(Material *actual, Material expected)
{
  return actual != NULL && actual->id == expected.id &&
         actual->name == expected.name && actual->price == expected.price &&
         actual->stock == expected.stock;
}

bool listMatches(Material expected[], int count)
{
  MaterialNode *current = materialHead;
  for (int i = 0; i < count; i++)
  {
    if (current == NULL || !sameMaterial(&current->data, expected[i]))
    {
      return false;
    }
    current = current->next;
  }
  return current == NULL;
}

int main()
{
  Material canvas = makeMaterial(10, "Canvas", 15.75, 7);
  Material paper = makeMaterial(20, "Paper", 3.25, 38);
  Material cotton = makeMaterial(30, "Cotton", 11.50, 14);
  Material vinyl = makeMaterial(40, "Vinyl", 21.90, 0);
  Material sample = makeMaterial(50, "Sample", 0.0, 0);
  Material swatch = makeMaterial(60, "Swatch", 0.0, 2);

  Material one[] = {canvas};
  Material two[] = {canvas, paper};
  Material three[] = {canvas, paper, cotton};

  // Empty list.
  check(isMaterialListEmpty() && countMaterials() == 0, "New list is empty");
  check(findMaterial(10) == NULL, "Find returns NULL on an empty list");
  check(!deleteMaterial(10), "Delete returns false on an empty list");
  sortMaterialsByPrice();
  check(isMaterialListEmpty(), "Sort leaves an empty list empty");

  cout << "\nEmpty display (expected: There Is No Materials To Display)" << endl;
  displayMaterials();
  cout << endl;

  // Add and find.
  check(addMaterial(canvas) && listMatches(one, 1), "Add creates the first node");
  loadTestList(one, 1);
  check(addMaterial(paper) && listMatches(two, 2), "Add appends at the end");

  loadTestList(two, 2);
  check(!isMaterialListEmpty() && countMaterials() == 2, "Count returns two materials");
  check(sameMaterial(findMaterial(20), paper), "Find returns the correct record");
  check(findMaterial(999) == NULL, "Find returns NULL for a missing ID");
  check(!addMaterial(makeMaterial(10, "Duplicate", 2.0, 1)) && listMatches(two, 2),
        "Add rejects a duplicate ID");
  loadTestList(two, 2);
  check(!addMaterial(makeMaterial(70, "Invalid", -1.0, 1)) && listMatches(two, 2),
        "Add rejects a negative price");
  loadTestList(two, 2);
  check(!addMaterial(makeMaterial(70, "Invalid", 1.0, -1)) && listMatches(two, 2),
        "Add rejects negative stock");

  // NAN represents a value that is not a number.
  loadTestList(two, 2);
  check(!addMaterial(makeMaterial(70, "Invalid", NAN, 1)) && listMatches(two, 2),
        "Add rejects NaN");
  clearTestList();
  check(addMaterial(sample) && sameMaterial(findMaterial(50), sample),
        "Add accepts zero price and stock");

  // Update.
  loadTestList(two, 2);
  Material updated[] = {makeMaterial(10, "Canvas", 18.25, 12), paper};
  check(updateMaterial(10, 18.25, 12) && listMatches(updated, 2),
        "Update changes only the selected price and stock");

  loadTestList(two, 2);
  Material zeroPrice[] = {makeMaterial(10, "Canvas", 0.0, 0), paper};
  check(updateMaterial(10, 0.0, 0) && listMatches(zeroPrice, 2),
        "Update accepts zero price and stock");
  loadTestList(two, 2);
  check(!updateMaterial(999, 2.0, 1) && listMatches(two, 2), "Update rejects a missing ID");
  loadTestList(two, 2);
  check(!updateMaterial(10, -1.0, 1) && listMatches(two, 2), "Update rejects a negative price");
  loadTestList(two, 2);
  check(!updateMaterial(10, 2.0, -1) && listMatches(two, 2), "Update rejects negative stock");

  // INFINITY represents positive infinity.
  loadTestList(two, 2);
  check(!updateMaterial(10, INFINITY, 1) && listMatches(two, 2), "Update rejects infinity");

  // Delete. Reset the list before each case.
  loadTestList(three, 3);
  check(!deleteMaterial(999) && listMatches(three, 3), "Delete rejects a missing ID");
  loadTestList(three, 3);
  Material afterHead[] = {paper, cotton};
  check(deleteMaterial(10) && listMatches(afterHead, 2), "Delete removes the head");
  loadTestList(three, 3);
  Material afterMiddle[] = {canvas, cotton};
  check(deleteMaterial(20) && listMatches(afterMiddle, 2), "Delete removes the middle node");
  loadTestList(three, 3);
  check(deleteMaterial(30) && listMatches(two, 2), "Delete removes the tail");
  loadTestList(one, 1);
  check(deleteMaterial(10) && isMaterialListEmpty() && countMaterials() == 0,
        "Delete removes the only node");

  // Sort. Compare all fields so that a price stays with its material.
  loadTestList(one, 1);
  sortMaterialsByPrice();
  check(listMatches(one, 1), "Sort preserves a one-item list");
  Material mixed[] = {canvas, vinyl, paper, cotton};
  Material sorted[] = {paper, cotton, canvas, vinyl};
  loadTestList(mixed, 4);
  sortMaterialsByPrice();
  check(listMatches(sorted, 4), "Sort orders complete records by price");

  Material equalPrices[] = {sample, paper, swatch};
  Material tiesFirst[] = {sample, swatch, paper};
  Material tiesSecond[] = {swatch, sample, paper};
  loadTestList(equalPrices, 3);
  sortMaterialsByPrice();
  check(listMatches(tiesFirst, 3) || listMatches(tiesSecond, 3),
        "Sort preserves both records with equal prices");

  // Check the column headings, order, and price text in the output.
  loadTestList(sorted, 4);
  cout << "\nTable display (expected prices: 3.25, 11.5, 15.75, 21.9)" << endl;
  displayMaterials();
  clearTestList();

  cout << "\nAutomatic checks: " << passed << " passed, " << failed << " failed." << endl;
  if (failed > 0)
  {
    return 1;
  }
  return 0;
}
