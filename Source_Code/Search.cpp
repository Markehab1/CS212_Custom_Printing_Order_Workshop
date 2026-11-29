#include "Search.h"

// Function to search for a material by its name
Material* searchMaterialByName(string name) {

  // Start searching from the first node
  MaterialNode* current = materialHead;

  // Continue searching until the end of the linked list
  while (current != NULL) {

    // Check if the current material name matches the searched name
    if (current->data.name == name) {

      // Return the address of the found material
      return &(current->data);
    }

    // Move to the next node
    current = current->next;
  }

  // Return NULL if the material was not found
  return NULL;
}