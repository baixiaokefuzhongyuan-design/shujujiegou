#ifndef SORT_H
#define SORT_H

template <class Record>
void InsertSort(Record Array[], int n) {
    for (int i = 1; i < n; ++i) {
        Record temp = Array[i];
        int j = i - 1;
        while (j >= 0 && temp < Array[j]) {
            Array[j + 1] = Array[j];
            --j;
        }
        Array[j + 1] = temp;
    }
}

template <class Record>
void SelectionSort(Record Array[], int n) {
    for (int i = 0; i < n - 1; ++i) {
        int minIndex = i;
        for (int j = i + 1; j < n; ++j) {
            if (Array[j] < Array[minIndex]) minIndex = j;
        }
        if (minIndex != i) {
            Record tmp = Array[i];
            Array[i] = Array[minIndex];
            Array[minIndex] = tmp;
        }
    }
}

template <class Record>
void QuickSort(Record Array[], int left, int right) {
    if (left >= right) return;
    int i = left, j = right;
    Record pivot = Array[left];
    while (i < j) {
        while (i < j && Array[j] >= pivot) --j;
        if (i < j) Array[i++] = Array[j];
        while (i < j && Array[i] <= pivot) ++i;
        if (i < j) Array[j--] = Array[i];
    }
    Array[i] = pivot;
    QuickSort(Array, left, i - 1);
    QuickSort(Array, i + 1, right);
}

template <class Record>
void QuickSort(Record Array[], int n) {
    if (n > 0) QuickSort(Array, 0, n - 1);
}

#endif // SORT_H
