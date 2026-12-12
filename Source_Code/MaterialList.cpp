#include <iostream>
#include <string>
#include "MaterialList.h"
using namespace std;
//-------------------------------------------------------

// The head points to the first node. NULL means the list is empty.
MaterialNode *materialHead = NULL;
// Check the input, then add a new material at the end of the list.
bool addMaterial(Material m)
{
  if (m.price < 0 || m.stock < 0)
         {return false;}
  //-------------------------------------------------------
  // Check for a duplicate ID while looking for the last node.
  MaterialNode *last = NULL;

  MaterialNode *current = materialHead;
  while (current != NULL)
  {
    if (current->data.id == m.id)
         {return false;}
    last = current;
    current = current->next;
  }
  //-------------------------------------------------------
  MaterialNode *node = new MaterialNode;
  node->data = m;
  node->next = NULL;
  // Set the head for an empty list or link the new node after the last one.
  if (last == NULL)
  {materialHead = node; }
  else
   {last->next = node;}
  return true;
}
//-------------------------------------------------------
// Find the node by ID, unlink it, and free its memory.
bool deleteMaterial(int id)
{
  MaterialNode *previous = NULL;
  MaterialNode *current = materialHead;
  // Keep track of the previous node so we can update its next pointer.
  while (current != NULL && current->data.id != id)
  {previous = current;
    current = current->next;}
  if (current == NULL)
      {return false;}

  // Move the head forward or link the previous node to the next one.
  if (previous == NULL)
  {
    materialHead = current->next;
  }
  else
  {
    previous->next = current->next;
  }
  delete current;
  return true;
}
//-------------------------------------------------------
// Return the address of the stored material, or NULL if the ID is missing.
Material *findMaterial(int id)
{
  MaterialNode *current = materialHead;
  while (current != NULL)
  {
    if (current->data.id == id)
    {
      return &current->data;
    }
    current = current->next;
  }
  return NULL;
}
//-------------------------------------------------------
// Reject negative values, then update the stored price and stock by ID.
bool updateMaterial(int id, double price, int stock)
{
  if (price < 0 || stock < 0)
  {
    return false;
  }

  Material *material = findMaterial(id);
  if (material == NULL)
  {
    return false;
  }
  material->price = price;
  material->stock = stock;
  return true;
}
//-------------------------------------------------------
// Print one row per material, or a message if the list is empty.
void displayMaterials()
{
  if (isMaterialListEmpty())
  {
    cout << "There Is No Materials To Display" << endl;
    return;
  }

  string line = "----------------------------------------";
  cout << "ID | Name | Price | Stock" << endl;
  cout << line << endl;
  //-------------------------------------------------------
  MaterialNode *current = materialHead;
  while (current != NULL)
  {
    cout << current->data.id << " | "
         << current->data.name << " | "
         << current->data.price << " | "
         << current->data.stock << endl;
    current = current->next;
  }
  cout << line << endl;
}
//-------------------------------------------------------
// Visit each node once to count the materials.
int countMaterials()
{
  int count = 0;
  MaterialNode *current = materialHead;
  while (current != NULL)
  {
    ++count;
    current = current->next;
  }
  return count;
}
bool isMaterialListEmpty()
{
  return materialHead == NULL;
}
