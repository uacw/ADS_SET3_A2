#pragma once
#include <vector>

// АЛГОРИТМ 1: INSERTION SORT
// Используется для гибридной версии на малых подмассивах.
void insertionSort(std::vector<int>& arr, int left, int right) {
    for (int i = left + 1; i <= right; ++i) {
        int key = arr[i];
        int j = i - 1;
        while (j >= left && arr[j] > key) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}

// АЛГОРИТМ 2: СТАНДАРТНЫЙ MERGE SORT
// Вспомогательная функция слияния
void merge(std::vector<int>& arr, int left, int mid, int right, std::vector<int>& temp) {
    // Копируем во временный буфер
    for (int i = left; i <= right; ++i) {
        temp[i] = arr[i];
    }

    int i = left;
    int j = mid + 1;
    int k = left;

    // Сливаем два подмассива [left..mid] и [mid+1..right]
    while (i <= mid && j <= right) {
        if (temp[i] <= temp[j]) {
            arr[k++] = temp[i++];
        } else {
            arr[k++] = temp[j++];
        }
    }
    
    // Копируем остатки из левого подмассива (если есть)
    while (i <= mid) {
        arr[k++] = temp[i++];
    }
}

void standardMergeSortRecursive(std::vector<int>& arr, int left, int right, std::vector<int>& temp) {
    if (left >= right) return;
    int mid = left + (right - left) / 2;
    standardMergeSortRecursive(arr, left, mid, temp);
    standardMergeSortRecursive(arr, mid + 1, right, temp);
    merge(arr, left, mid, right, temp);
}

void standardMergeSort(std::vector<int>& arr) {
    if (arr.empty()) return;
    std::vector<int> temp(arr.size()); // Выделяем доп. память один раз
    standardMergeSortRecursive(arr, 0, arr.size() - 1, temp);
}

// АЛГОРИТМ 3: ГИБРИДНЫЙ MERGE+INSERTION SORT
void hybridMergeSortRecursive(std::vector<int>& arr, int left, int right, std::vector<int>& temp, int k) {
    if (left >= right) return;

    // Главное отличие: переключение на Insertion Sort
    if (right - left + 1 <= k) {
        insertionSort(arr, left, right);
    } else {
        int mid = left + (right - left) / 2;
        hybridMergeSortRecursive(arr, left, mid, temp, k);
        hybridMergeSortRecursive(arr, mid + 1, right, temp, k);
        merge(arr, left, mid, right, temp);
    }
}

// "Обёртка" для гибридного Merge Sort
void hybridMergeSort(std::vector<int>& arr, int k) {
    if (arr.empty()) return;
    std::vector<int> temp(arr.size());
    hybridMergeSortRecursive(arr, 0, arr.size() - 1, temp, k);
}