#include "Sorting.h"

// Selection sort puts the cheapest remaining material in the current position.
void sortMaterialsByPrice()
{
  MaterialNode *current = materialHead;

  // Work through the positions that still need sorting.
  while (current != NULL && current->next != NULL)
  {
    MaterialNode *cheapest = current;
    MaterialNode *ptr = current->next;

    // Find the cheapest material in the remaining nodes.
    while (ptr != NULL)
    {
      if (ptr->data.price < cheapest->data.price)
      {
        cheapest = ptr;
      }
      ptr = ptr->next;
    }

    // Swap whole records. A swap can change the order of equal-priced materials.
    if (cheapest != current)
    {
      Material temp = current->data;
      current->data = cheapest->data;
      cheapest->data = temp;
    }
    current = current->next;
  }
}

// Bubble sort swaps neighboring materials that are out of order.
void bubbleSortMaterialsByPrice()
{
  int n = 0;
  // Count the nodes to set the pass limits.
  for (MaterialNode *p = materialHead; p != NULL; p = p->next)
  {n++;}

  // Each pass moves the highest price to the end of the unsorted part.
  for (int i = 0; i < n - 1; i++)
  {
    MaterialNode *ptr = materialHead;

    // Compare neighbors in the unsorted part.
    for (int j = 0; j < n - i - 1; j++)
    {
      // Swap only when the left price is higher to keep equal prices in order.
      if (ptr->data.price > ptr->next->data.price)
      {
        Material temp = ptr->data;
        ptr->data = ptr->next->data;
        ptr->next->data = temp;
      }
      ptr = ptr->next;
    }
  }
}

// Insertion sort places each material in the sorted part of the list.
void insertionSortMaterialsByPrice()
{
  MaterialNode *current = materialHead;

  // Start with the second material and insert one per pass.
  while (current != NULL && current->next != NULL)
  {
    current = current->next;
    Material key = current->data;
    MaterialNode *ptr = materialHead;

    // Skip cheaper materials and those with the same price.
    while (ptr != current && ptr->data.price <= key.price)
    {
      ptr = ptr->next;
    }

    // Shift records to make room for the current material.
    while (ptr != current)
    {
      Material temp = ptr->data;
      ptr->data = key;
      key = temp;
      ptr = ptr->next;
    }
    // Store the last carried record in the current node to finish the shift.
    current->data = key;
  }
}
