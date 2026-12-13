#ifndef STOCKALERT_H
#define STOCKALERT_H

#include <iostream>
#include <string>
#include "Product.h"
#include "Batch.h"

using namespace std;

class StockAlert {
private:
    string alertType;
    string sku;
    int currentQty;
    string thresholdOrExpiry;

public:
    StockAlert(string type, string sku, int qty, string info);

    static StockAlert createLowStockAlert(Product* p);
    static void quarantineExpiredBatch(Batch* b);
    void displayAlert() const;
};

#endif