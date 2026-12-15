#ifndef SELECTIONSORT_H
#define SELECTIONSORT_H

#include <cstring>
#include <iostream>

template <typename T>
void selectionSort(T arr[], int size, bool ascending = true) {
    for (int i = 0; i < size - 1; ++i) {
        int best = i;
        for (int j = i + 1; j < size; ++j) {
            if (ascending ? (arr[j] < arr[best]) : (arr[best] < arr[j]))
                best = j;
        }
        if (best != i) {
            T tmp = arr[i];
            arr[i] = arr[best];
            arr[best] = tmp;
        }
    }
}

template <>
inline void selectionSort<const char*>(const char* arr[], int size, bool ascending) {
    for (int i = 0; i < size - 1; ++i) {
        int best = i;
        for (int j = i + 1; j < size; ++j) {
            int cmp = std::strcmp(arr[j], arr[best]);
            if (ascending ? (cmp < 0) : (cmp > 0))
                best = j;
        }
        if (best != i) {
            const char* tmp = arr[i];
            arr[i] = arr[best];
            arr[best] = tmp;
        }
    }
}

template <typename T>
void printArray(const T arr[], int size) {
    for (int i = 0; i < size; ++i)
        std::cout << arr[i] << ' ';
    std::cout << '\n';
}

#endif