#include "MaterialList.h"
#include <iostream>
using namespace std;

MaterialNode* materialHead = nullptr;

bool addMaterial(Material m) {
  if (m.price < 0 || m.stock < 0) {
    return false;
  }
//-------------------------------------------------------//
  MaterialNode* last = nullptr;
  MaterialNode* current = materialHead;
  while (current != nullptr) {
    if (current->data.id == m.id) {
      return false;
    }
    last = current;
    current = current->next;
  }
//-------------------------------------------------------//
  MaterialNode* node = new MaterialNode{m, nullptr};
  if (last == nullptr) {
    materialHead = node;
  } else {
    last->next = node;
  }
  return true;
}
//-------------------------------------------------------//
bool deleteMaterial(int id) {
  MaterialNode* previous = nullptr;
  MaterialNode* current = materialHead;
  while (current != nullptr && current->data.id != id) {
    previous = current;
    current = current->next;
  }

  if (current == nullptr) {
    return false;
  }

  // keep the rest of the list connected before deleting this node.
  if (previous == nullptr) {
    materialHead = current->next;
  } else {
    previous->next = current->next;
  }
  delete current;
  return true;
}
//-------------------------------------------------------//
Material* findMaterial(int id) {
  MaterialNode* current = materialHead;
  while (current != nullptr) {
    if (current->data.id == id) {
      return &current->data;
    }
    current = current->next;
  }
  return nullptr;
}
//-------------------------------------------------------//
bool updateMaterial(int id, double price, int stock) {
  if (price < 0 || stock < 0) {
    return false;
  }

  Material* material = findMaterial(id);
  if (material == nullptr) {
    return false;
  }

  material->price = price;
  material->stock = stock;
  return true;
}
//-------------------------------------------------------//
void displayMaterials() {
  if (isMaterialListEmpty()) {
    cout << "No materials" << endl;
    return;
  }

  string line = "----------------------------------------";
  cout << "ID | Name | Price | Stock" << endl;
  cout << line << endl;

  MaterialNode* current = materialHead;
  while (current != nullptr) {
    cout << current->data.id << " | "
         << current->data.name << " | "
         << current->data.price << " | "
         << current->data.stock << endl;
    current = current->next;
  }

  cout << line << endl;
}
//-------------------------------------------------------//
int countMaterials() {
  int count = 0;
  const MaterialNode* current = materialHead;
  while (current != nullptr) {
    ++count;
    current = current->next;
  }
  return count;
}
bool isMaterialListEmpty() {
  return materialHead == nullptr;
}
//------------------------------------------------------//
