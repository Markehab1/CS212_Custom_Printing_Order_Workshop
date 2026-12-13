#include "Search.h"
// This function converts uppercase letters to lowercase
string tolowercase(string name){
  // Loop through all characters in the string
  for(int i=0; i< name.length(); i++){
    // Check if the character is uppercase
  if  (name[i]>= 'A' && name[i]<= 'Z')
  {
    name[i]= name[i]+32;
  }
    }
    // Return the converted string
  return name;
}
//Search for a material by its name in the linked list
Material  *searchMaterialByName(string name){
  // Convert the searched name to lowercase
  name= tolowercase(name);
  // Start searching from the first node
  MaterialNode* current= materialHead;
  // Continue searching until the end of the linked list
  while(current !=NULL)
  {
    // Get a copy of the current material name
    string materialname= current->data.name;
   materialname= tolowercase(materialname);
   // Compare the two material names
   if(materialname== name)
   {
   // Return the address of the found material
    return&current->data;
   }
   // Move to the next node
   current = current->next;
}
// Return NULL if the material is not found
return NULL;
}
