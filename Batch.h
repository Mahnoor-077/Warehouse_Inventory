#ifndef BATCH_H
#define BATCH_H

#include <iostream>
#include <string>
#include "DomainTypes.h"

using namespace std;

class Batch {
private:
    int batchID;
    string sku;
    int quantity;
    Date expiryDate;
    Date receivedDate;
    StorageMode storageMode;
    bool quarantined;

public:
    Batch();
    Batch(int id, string sku, int qty, Date expiry, Date received, StorageMode mode);

    int getBatchID() const;
    string getSku() const;
    int getQuantity() const;
    Date getExpiryDate() const;
    Date getReceivedDate() const;
    StorageMode getStorageMode() const;
    bool isQuarantined() const;
    void setQuarantined(bool status);

    bool isExpired(const Date& currentDate) const;
    int daysUntilExpiry(const Date& currentDate) const;
    int reduceQuantity(int amount);
    void displayBatch() const;
};

#endif