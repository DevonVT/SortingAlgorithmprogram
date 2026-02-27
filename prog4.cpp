/*  prog4.cpp
 *  Devon Van Tussenbrook 11/12/2024
 *  This is program 4 for CS2420 and it works with sorting algorithms
 *  It tests thier speed and given a file of binary integer values
 */

#include <iostream>
#include <fstream>
#include <ctime>
#include <string>
#include <memory>

// Insertion Sort (O(n^2))
void insertionSort(int arr[], size_t size) {
    for (size_t j = 1; j < size; j++) {
        int key = arr[j];
        int i = j - 1;
        while (i >= 0 && arr[i] > key) {
            arr[i + 1] = arr[i];
            i--;
        }
        arr[i + 1] = key;
    }
}

// Heapify function used in Heap Sort
void heapify(int arr[], size_t size, size_t i) {
    size_t largest = i;
    size_t left = 2 * i + 1;
    size_t right = 2 * i + 2;

    if (left < size && arr[left] > arr[largest])
        largest = left;

    if (right < size && arr[right] > arr[largest])
        largest = right;

    if (largest != i) {
        std::swap(arr[i], arr[largest]);
        heapify(arr, size, largest);
    }
}

// Heap Sort (O(n log n))
void heapSort(int arr[], size_t size) {
    for (int i = size / 2 - 1; i >= 0; i--)
        heapify(arr, size, i);

    for (int i = size - 1; i > 0; i--) {
        std::swap(arr[0], arr[i]);
        heapify(arr, i, 0);
    }
}

// Function to measure and print sorting time
void timeSort(void (*sortFunc)(int[], size_t), int arr[], size_t size, const std::string& sortName) {
    std::cout << "Starting " << sortName << "...\n";

    // Copy data to avoid modifying original array
    std::unique_ptr<int[]> dataCopy(new int[size]);
    std::copy(arr, arr + size, dataCopy.get());

    std::clock_t start = std::clock();
    sortFunc(dataCopy.get(), size);
    std::clock_t end = std::clock();

    long double timeElapsedSec = static_cast<long double>(end - start) / CLOCKS_PER_SEC;
    std::cout << sortName << " completed in " << timeElapsedSec << " seconds.\n";
}

int main() {
    const size_t size = 1000000;
    std::unique_ptr<int[]> data(new int[size]);

    // Open the binary file and read data
    std::ifstream inputFile("onemil", std::ios::binary);
    if (!inputFile) {
        std::cerr << "Error opening file.\n";
        return 1;
    }

    std::cout << "Reading data from file...\n";
    inputFile.read(reinterpret_cast<char*>(data.get()), size * sizeof(int));
    if (!inputFile) {
        std::cerr << "Error reading data from file.\n";
        return 1;
    }
    inputFile.close();
    std::cout << "Data read successfully.\n";

    // Timing and running insertion sort
    timeSort(insertionSort, data.get(), size, "Insertion Sort");

    // Timing and running heap sort
    timeSort(heapSort, data.get(), size, "Heap Sort");

    std::cout << "All sorting algorithms have completed.\n";
    return 0;
}
