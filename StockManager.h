#ifndef STOCKMANAGER_H
#define STOCKMANAGER_H

#include <string>
#include "DomainTypes.h"
#include "Batch.h"
#include "HashTable.h"
#include "Queue.h"
#include "Stack.h"
#include "StockAlert.h"

using namespace std;

class StockManager {
private:
    HashTable<string, Queue<Batch*>*> skuQueues;
    HashTable<string, Stack<Batch*>*> skuStacks;

public:
    StockManager();
    ~StockManager();

    StorageMode selectStorageMode(ProductType type) const;
    void registerProductStorage(const string& sku, ProductType type);
    void removeProductStorage(const string& sku);

    void enqueueBatch(const string& sku, Batch* b);
    void pushBatch(const string& sku, Batch* b);

    int dispatchFIFO(const string& sku, int qty, const Date& currentDate, int& expiredDiscarded);
    int dispatchLIFO(const string& sku, int qty, const Date& currentDate, int& expiredDiscarded);

    void displayProductBatches(const string& sku, ProductType type) const;
    void clearAll();
};

#endif