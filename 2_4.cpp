#include <iostream>
#include <fstream>
#include <chrono>
#include <cstdlib>

using namespace std;
using namespace std::chrono;

// Merge and count inversions
long long mergeAndCount(int arr[], int low, int mid, int high) {

    int n1 = mid - low + 1;
    int n2 = high - mid;

    int *left = new int[n1];
    int *right = new int[n2];

    for (int i = 0; i < n1; i++)
        left[i] = arr[low + i];

    for (int i = 0; i < n2; i++)
        right[i] = arr[mid + 1 + i];

    int i = 0, j = 0, k = low;
    long long count = 0;

    while (i < n1 && j < n2) {

        if (left[i] <= right[j])
            arr[k++] = left[i++];

        else {
            arr[k++] = right[j++];
            count += n1 - i;
        }
    }

    while (i < n1)
        arr[k++] = left[i++];

    while (j < n2)
        arr[k++] = right[j++];

    delete[] left;
    delete[] right;

    return count;
}

// Merge Sort and count inversions
long long mergeSort(int arr[], int low, int high) {

    if (low >= high)
        return 0;

    int mid = low + (high - low) / 2;

    long long count = 0;

    count += mergeSort(arr, low, mid);
    count += mergeSort(arr, mid + 1, high);
    count += mergeAndCount(arr, low, mid, high);

    return count;
}

int main() {

    int sizes[] = {10, 100, 1000, 10000, 100000};

    ofstream file("data.txt");

    if (!file) {
        cout << "Error opening data.txt";
        return 1;
    }

    cout << "Input Size\tInversions\tTime (microseconds)\n";

    for (int t = 0; t < 5; t++) {

        int n = sizes[t];

        int *arr = new int[n];

        // Reverse sorted array
        for (int i = 0; i < n; i++)
            arr[i] = n - i;

        auto start = high_resolution_clock::now();

        long long inversions = mergeSort(arr, 0, n - 1);

        auto stop = high_resolution_clock::now();

        auto time = duration_cast<microseconds>(stop - start);

        cout << n << "\t\t"
             << inversions << "\t\t"
             << time.count() << endl;

        file << n << " " << time.count() << endl;

        delete[] arr;
    }

    file.close();

    // GNUPlot
    ofstream plot("plot.gnu");

    plot << "set title 'Count Inversions using Merge Sort'\n";
    plot << "set xlabel 'Input Size (n)'\n";
    plot << "set ylabel 'Time (microseconds)'\n";
    plot << "set logscale x 10\n";
    plot << "set grid\n";
    plot << "plot 'data.txt' with linespoints title 'Inversion Count'\n";

    plot.close();

    system("gnuplot -persist plot.gnu");

    return 0;
}