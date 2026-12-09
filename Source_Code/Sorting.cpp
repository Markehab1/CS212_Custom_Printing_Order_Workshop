#include "Sorting.h"

void sortMaterialsByPrice()
{
  MaterialNode *current = materialHead;

  while (current != NULL && current->next != NULL)
  {
    MaterialNode *cheapest = current;
    MaterialNode *ptr = current->next;

    while (ptr != NULL)
    {
      if (ptr->data.price < cheapest->data.price)
      {
        cheapest = ptr;
      }
      ptr = ptr->next;
    }

    if (cheapest != current)
    {
      Material temp = current->data;
      current->data = cheapest->data;
      cheapest->data = temp;
    }
    current = current->next;
  }
}

void bubbleSortMaterialsByPrice()
{
  int n = 0;
  for (MaterialNode *p = materialHead; p != NULL; p = p->next)
  {n++;}

  for (int i = 0; i < n - 1; i++)
  {
    MaterialNode *ptr = materialHead;

    for (int j = 0; j < n - i - 1; j++)
    {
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

void insertionSortMaterialsByPrice()
{
  MaterialNode *current = materialHead;

  while (current != NULL && current->next != NULL)
  {
    current = current->next;
    Material key = current->data;
    MaterialNode *ptr = materialHead;

    while (ptr != current && ptr->data.price <= key.price)
    {ptr = ptr->next;}

    while (ptr != current)
    {
      Material temp = ptr->data;
      ptr->data = key;
      key = temp;
      ptr = ptr->next;
    }
    current->data = key;}
}
