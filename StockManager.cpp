#include "StockManager.h"

StockManager::StockManager() : skuQueues(1009), skuStacks(1009) {}

StockManager::~StockManager() {
    clearAll();
}

void StockManager::clearAll() {
    int qCap = skuQueues.getCount();
    if (qCap > 0) {
        Queue<Batch*>** qArr = new Queue<Batch*>*[qCap];
        int qCount = 0;
        skuQueues.getAllValues(qArr, qCount);
        for (int i = 0; i < qCount; i++) {
            delete qArr[i];
        }
        delete[] qArr;
    }
    skuQueues.clear();

    int sCap = skuStacks.getCount();
    if (sCap > 0) {
        Stack<Batch*>** sArr = new Stack<Batch*>*[sCap];
        int sCount = 0;
        skuStacks.getAllValues(sArr, sCount);
        for (int i = 0; i < sCount; i++) {
            delete sArr[i];
        }
        delete[] sArr;
    }
    skuStacks.clear();
}

StorageMode StockManager::selectStorageMode(ProductType type) const {
    if (type == PERISHABLE) {
        return FIFO_QUEUE;
    }
    return LIFO_STACK;
}

void StockManager::registerProductStorage(const string& sku, ProductType type) {
    StorageMode mode = selectStorageMode(type);
    if (mode == FIFO_QUEUE) {
        if (skuQueues.search(sku) == nullptr) {
            skuQueues.insert(sku, new Queue<Batch*>());
        }
    } else {
        if (skuStacks.search(sku) == nullptr) {
            skuStacks.insert(sku, new Stack<Batch*>());
        }
    }
}

void StockManager::removeProductStorage(const string& sku) {
    Queue<Batch*>* q = skuQueues.search(sku);
    if (q != nullptr) {
        while (!q->isEmpty()) {
            Batch* b = q->dequeue();
            if (b != nullptr) {
                b->setQuarantined(true);
                b->reduceQuantity(b->getQuantity());
            }
        }
        skuQueues.remove(sku);
        delete q;
    }

    Stack<Batch*>* s = skuStacks.search(sku);
    if (s != nullptr) {
        while (!s->isEmpty()) {
            Batch* b = s->pop();
            if (b != nullptr) {
                b->setQuarantined(true);
                b->reduceQuantity(b->getQuantity());
            }
        }
        skuStacks.remove(sku);
        delete s;
    }
}

void StockManager::enqueueBatch(const string& sku, Batch* b) {
    Queue<Batch*>* q = skuQueues.search(sku);
    if (q == nullptr) {
        q = new Queue<Batch*>();
        skuQueues.insert(sku, q);
    }
    q->enqueue(b);
}

void StockManager::pushBatch(const string& sku, Batch* b) {
    Stack<Batch*>* s = skuStacks.search(sku);
    if (s == nullptr) {
        s = new Stack<Batch*>();
        skuStacks.insert(sku, s);
    }
    s->push(b);
}

int StockManager::dispatchFIFO(const string& sku, int qty, const Date& currentDate, int& expiredDiscarded) {
    expiredDiscarded = 0;
    Queue<Batch*>* q = skuQueues.search(sku);
    if (q == nullptr) return 0;

    int remaining = qty;
    int dispensed = 0;

    while (remaining > 0 && !q->isEmpty()) {
        Batch* frontBatch = q->peek();
        if (frontBatch->isQuarantined() || frontBatch->getQuantity() <= 0) {
            q->dequeue();
            continue;
        }
        if (frontBatch->isExpired(currentDate)) {
            int expQty = frontBatch->getQuantity();
            expiredDiscarded += expQty;
            StockAlert::quarantineExpiredBatch(frontBatch);
            frontBatch->reduceQuantity(expQty);
            q->dequeue();
            continue;
        }

        int taken = frontBatch->reduceQuantity(remaining);
        dispensed += taken;
        remaining -= taken;

        if (frontBatch->getQuantity() == 0) {
            q->dequeue();
        }
    }
    return dispensed;
}

int StockManager::dispatchLIFO(const string& sku, int qty, const Date& currentDate, int& expiredDiscarded) {
    expiredDiscarded = 0;
    Stack<Batch*>* s = skuStacks.search(sku);
    if (s == nullptr) return 0;

    int remaining = qty;
    int dispensed = 0;

    while (remaining > 0 && !s->isEmpty()) {
        Batch* topBatch = s->peek();
        if (topBatch->isQuarantined() || topBatch->getQuantity() <= 0) {
            s->pop();
            continue;
        }
        if (topBatch->isExpired(currentDate)) {
            int expQty = topBatch->getQuantity();
            expiredDiscarded += expQty;
            StockAlert::quarantineExpiredBatch(topBatch);
            topBatch->reduceQuantity(expQty);
            s->pop();
            continue;
        }

        int taken = topBatch->reduceQuantity(remaining);
        dispensed += taken;
        remaining -= taken;

        if (topBatch->getQuantity() == 0) {
            s->pop();
        }
    }
    return dispensed;
}

void StockManager::displayProductBatches(const string& sku, ProductType type) const {
    if (selectStorageMode(type) == FIFO_QUEUE) {
        Queue<Batch*>* q = skuQueues.search(sku);
        if (q != nullptr) {
            q->displayQueue();
        } else {
            cout << "  No FIFO queue found for SKU: " << sku << endl;
        }
    } else {
        Stack<Batch*>* s = skuStacks.search(sku);
        if (s != nullptr) {
            s->displayStack();
        } else {
            cout << "  No LIFO stack found for SKU: " << sku << endl;
        }
    }
}