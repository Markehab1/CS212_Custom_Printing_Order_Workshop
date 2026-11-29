#include "Search.h"
#include <cctype>

// Function to search for a material by its name
Material* searchMaterialByName(string name) {

    // Convert the searched name to lowercase
    for (char &c : name) {
        c = tolower(static_cast<unsigned char>(c));
    }

    // Start searching from the first node
    MaterialNode* current = materialHead;

    // Continue searching until the end of the linked list
    while (current != NULL) {

        // Copy the current material name
        string materialName = current->data.name;

        // Convert the material name to lowercase
        for (char &c : materialName) {
            c = tolower(static_cast<unsigned char>(c));
        }

        // Compare the two names
        if (materialName == name) {
            return &(current->data);
        }

        // Move to the next node
        current = current->next;
    }

    // Return NULL if the material was not found
    return NULL;
}
