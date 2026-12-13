#ifndef MERGESORT_H
#define MERGESORT_H

#include "Product.h"

class MergeSort {
private:
    static void merge(Product** arr, int leftIdx, int midIdx, int rightIdx, bool byQty);

public:
    static void sortBySKU(Product** arr, int leftIdx, int rightIdx);
    static void sortByQuantity(Product** arr, int leftIdx, int rightIdx);
};

#endif