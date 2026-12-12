#ifndef MATERIALLIST_H
#define MATERIALLIST_H
#include "Models.h"
struct MaterialNode
{
  Material data;
  MaterialNode *next;
};

extern MaterialNode *materialHead;

bool addMaterial(Material m);
bool deleteMaterial(int id);
Material *findMaterial(int id);
bool updateMaterial(int id, double newPrice, int newStock);
void displayMaterials();
int countMaterials();
bool isMaterialListEmpty();

#endif
