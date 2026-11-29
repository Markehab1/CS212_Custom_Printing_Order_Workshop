 #ifndef MATERIALLIST_H
#define MATERIALLIST_H

#include "Models.h"

// Structure representing one node in the linked list
struct MaterialNode {
  Material data;
  MaterialNode* next;
};

// Pointer to the first node
extern MaterialNode* materialHead;

// Linked List operations
bool addMaterial(Material m);

bool deleteMaterial(int id);

Material* findMaterial(int id);

bool updateMaterial(int id, double newPrice, int newStock);

void displayMaterials();

int countMaterials();

bool isMaterialListEmpty();

#endif