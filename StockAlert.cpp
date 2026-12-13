#include "StockAlert.h"

StockAlert::StockAlert(string type, string sku, int qty, string info)
    : alertType(type), sku(sku), currentQty(qty), thresholdOrExpiry(info) {}

StockAlert StockAlert::createLowStockAlert(Product* p) {
    string info = "Minimum Required: " + to_string(p->getMinimumStock());
    return StockAlert("LOW_STOCK", p->getSku(), p->getTotalQuantity(), info);
}

void StockAlert::quarantineExpiredBatch(Batch* b) {
    if (b != nullptr) {
        b->setQuarantined(true);
    }
}

void StockAlert::displayAlert() const {
    cout << "[ALERT: " << alertType << "] SKU: " << sku
         << " | Qty: " << currentQty
         << " | " << thresholdOrExpiry << endl;
}