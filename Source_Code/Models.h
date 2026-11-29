#ifndef MODELS_H
#define MODELS_H

#include <string>
using namespace std;

// Structure to store material information
struct Material {
    int id;
    string name;
    double price;
    int stock;
};

// Structure to store customer order information
struct Order {
    int orderId;
    string customer;
    int materialId;
    int qty;
    string design;
    string status;
};

// Structure to store design revision information
struct Revision {
    int orderId;
    string oldDesign;
};

#endif
