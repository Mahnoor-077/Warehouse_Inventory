#include "Product.h"

Product::Product()
    : sku(""), barcode(""), name(""), productType(NON_PERISHABLE), totalQuantity(0), minimumStock(10) {}

Product::Product(string sku, string barcode, string name, ProductType type, int minStock, int qty)
    : sku(sku), barcode(barcode), name(name), productType(type), totalQuantity(qty), minimumStock(minStock) {}

string Product::getSku() const {
    return sku;
}

string Product::getBarcode() const {
    return barcode;
}

string Product::getName() const {
    return name;
}

ProductType Product::getProductType() const {
    return productType;
}

int Product::getTotalQuantity() const {
    return totalQuantity;
}

int Product::getMinimumStock() const {
    return minimumStock;
}

void Product::addQuantity(int amount) {
    if (amount > 0) {
        totalQuantity += amount;
    }
}

void Product::deductQuantity(int amount) {
    if (amount > 0) {
        totalQuantity -= amount;
        if (totalQuantity < 0) {
            totalQuantity = 0;
        }
    }
}

void Product::setTotalQuantity(int qty) {
    totalQuantity = (qty < 0) ? 0 : qty;
}

void Product::updateDetails(string newName, int newMinStock) {
    if (!newName.empty()) {
        name = newName;
    }
    if (newMinStock >= 0) {
        minimumStock = newMinStock;
    }
}

bool Product::checkLowStock() const {
    return totalQuantity <= minimumStock;
}

void Product::displayProduct() const {
    cout << "SKU: " << sku
         << " | Barcode: " << barcode
         << " | Name: " << name
         << " | Type: " << productTypeToString(productType)
         << " | Qty: " << totalQuantity
         << " | MinStock: " << minimumStock
         << (checkLowStock() ? " [LOW STOCK]" : "") << endl;
}