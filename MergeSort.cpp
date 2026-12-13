#include "MergeSort.h"

void MergeSort::merge(Product** arr, int leftIdx, int midIdx, int rightIdx, bool byQty) {
    int n1 = midIdx - leftIdx + 1;
    int n2 = rightIdx - midIdx;

    Product** leftArr = new Product*[n1];
    Product** rightArr = new Product*[n2];

    for (int i = 0; i < n1; i++) {
        leftArr[i] = arr[leftIdx + i];
    }
    for (int j = 0; j < n2; j++) {
        rightArr[j] = arr[midIdx + 1 + j];
    }

    int i = 0;
    int j = 0;
    int k = leftIdx;

    while (i < n1 && j < n2) {
        bool takeLeft = false;
        if (byQty) {
            takeLeft = (leftArr[i]->getTotalQuantity() <= rightArr[j]->getTotalQuantity());
        } else {
            takeLeft = (leftArr[i]->getSku() <= rightArr[j]->getSku());
        }

        if (takeLeft) {
            arr[k++] = leftArr[i++];
        } else {
            arr[k++] = rightArr[j++];
        }
    }

    while (i < n1) {
        arr[k++] = leftArr[i++];
    }
    while (j < n2) {
        arr[k++] = rightArr[j++];
    }

    delete[] leftArr;
    delete[] rightArr;
}

void MergeSort::sortBySKU(Product** arr, int leftIdx, int rightIdx) {
    if (leftIdx < rightIdx) {
        int midIdx = leftIdx + (rightIdx - leftIdx) / 2;
        sortBySKU(arr, leftIdx, midIdx);
        sortBySKU(arr, midIdx + 1, rightIdx);
        merge(arr, leftIdx, midIdx, rightIdx, false);
    }
}

void MergeSort::sortByQuantity(Product** arr, int leftIdx, int rightIdx) {
    if (leftIdx < rightIdx) {
        int midIdx = leftIdx + (rightIdx - leftIdx) / 2;
        sortByQuantity(arr, leftIdx, midIdx);
        sortByQuantity(arr, midIdx + 1, rightIdx);
        merge(arr, leftIdx, midIdx, rightIdx, true);
    }
}