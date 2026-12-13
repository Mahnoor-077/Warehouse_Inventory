#ifndef PRODUCT_H
#define PRODUCT_H

#include <iostream>
#include <string>
#include "DomainTypes.h"

using namespace std;

class Product {
private:
    string sku;
    string barcode;
    string name;
    ProductType productType;
    int totalQuantity;
    int minimumStock;

public:
    Product();
    Product(string sku, string barcode, string name, ProductType type, int minStock, int qty = 0);

    string getSku() const;
    string getBarcode() const;
    string getName() const;
    ProductType getProductType() const;
    int getTotalQuantity() const;
    int getMinimumStock() const;

    void addQuantity(int amount);
    void deductQuantity(int amount);
    void setTotalQuantity(int qty);

    void updateDetails(string newName, int newMinStock);
    bool checkLowStock() const;
    void displayProduct() const;
};

#endif