#include "Batch.h"

Batch::Batch()
    : batchID(0), sku(""), quantity(0), expiryDate(), receivedDate(), storageMode(FIFO_QUEUE), quarantined(false) {}

Batch::Batch(int id, string sku, int qty, Date expiry, Date received, StorageMode mode)
    : batchID(id), sku(sku), quantity(qty), expiryDate(expiry), receivedDate(received), storageMode(mode), quarantined(false) {}

int Batch::getBatchID() const {
    return batchID;
}

string Batch::getSku() const {
    return sku;
}

int Batch::getQuantity() const {
    return quantity;
}

Date Batch::getExpiryDate() const {
    return expiryDate;
}

Date Batch::getReceivedDate() const {
    return receivedDate;
}

StorageMode Batch::getStorageMode() const {
    return storageMode;
}

bool Batch::isQuarantined() const {
    return quarantined;
}

void Batch::setQuarantined(bool status) {
    quarantined = status;
}

bool Batch::isExpired(const Date& currentDate) const {
    return expiryDate < currentDate;
}

int Batch::daysUntilExpiry(const Date& currentDate) const {
    return currentDate.daysBetween(expiryDate);
}

int Batch::reduceQuantity(int amount) {
    if (amount <= 0 || quantity <= 0) return 0;
    int deducted = (amount <= quantity) ? amount : quantity;
    quantity -= deducted;
    return deducted;
}

void Batch::displayBatch() const {
    cout << "Batch #" << batchID
         << " | SKU: " << sku
         << " | Qty: " << quantity
         << " | Received: " << receivedDate.toString()
         << " | Expiry: " << expiryDate.toString()
         << " | Mode: " << storageModeToString(storageMode)
         << (quarantined ? " [QUARANTINED]" : "") << endl;
}