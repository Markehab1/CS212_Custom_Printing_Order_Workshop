#include<iostream>
#include<string>
#include<cmath>
#include"MaterialList.h"
using namespace std;

MaterialNode *materialHead = NULL;
  //-------------------------------------------------------//
bool addMaterial(Material m)
{
  if (!isfinite(m.price)|| m.price<0 || m.stock<0)
                    {return false;}
  //-------------------------------------------------------//
  MaterialNode *last = NULL;

  MaterialNode *current = materialHead;
  while (current != NULL)
  {
    if (current->data.id == m.id)
    {
      return false;
    }
    last = current;
    current = current->next;
  }
  //-------------------------------------------------------//
  MaterialNode *node = new MaterialNode;
  node->data = m;
  node->next = NULL;
  if (last == NULL)
  {
    materialHead = node;
  }
  else
  {
    last->next = node;
  }
  return true;
}
  //-------------------------------------------------------//
bool deleteMaterial(int id)
{
  MaterialNode *previous = NULL;
  MaterialNode *current = materialHead;
  while (current != NULL && current->data.id != id)
  {previous = current;  current = current->next;}
  if (current == NULL)
      {return false; }

  if (previous == NULL)
  {materialHead = current->next;}
  else
  {previous->next = current->next;}
    delete current;
    return true;}
  //-------------------------------------------------------//
Material *findMaterial(int id)
{
  MaterialNode *current = materialHead;
  while (current != NULL)
  {if (current->data.id == id) { return &current->data;}  current = current->next;  } return NULL;
}
  //-------------------------------------------------------//
bool updateMaterial(int id, double price, int stock)
{
  if (!isfinite(price) || price < 0 || stock < 0)
                  {return false;}

  Material *material = findMaterial(id);
  if (material == NULL)
  {
    return false;
  }
  material->price = price;
  material->stock = stock;
  return true;
}
//-------------------------------------------------------//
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
  //-------------------------------------------------------//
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
//-------------------------------------------------------//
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
bool isMaterialListEmpty() {
  return materialHead == NULL;
}
