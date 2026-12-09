#include "Sorting.h"
void sortMaterialsByPrice()
{
  MaterialNode *current = materialHead;

  while (current != NULL)
  {
    MaterialNode *index = current->next;
    while (index != NULL)
    {
      if (current->data.price > index->data.price)
      {
        Material temp = current->data;
        current->data = index->data;
        index->data = temp;
      }
      index = index->next;
    }
    current = current->next;
  }
}
