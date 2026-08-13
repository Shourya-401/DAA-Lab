#include <iostream>
#include <fstream>
#include <chrono>
#include <cstdlib>

using namespace std;
using namespace std::chrono;


// Merge two sorted subarrays
void merge(int arr[], int low, int mid, int high) {

    int n1 = mid - low + 1;
    int n2 = high - mid;

    int *left = new int[n1];
    int *right = new int[n2];

    // Copy elements
    for (int i = 0; i < n1; i++)
        left[i] = arr[low + i];

    for (int j = 0; j < n2; j++)
        right[j] = arr[mid + 1 + j];


    int i = 0;
    int j = 0;
    int k = low;


    // Merge the two arrays
    while (i < n1 && j < n2) {

        if (left[i] <= right[j]) {
            arr[k] = left[i];
            i++;
        }
        else {
            arr[k] = right[j];
            j++;
        }

        k++;
    }


    // Copy remaining elements of left array
    while (i < n1) {
        arr[k] = left[i];
        i++;
        k++;
    }


    // Copy remaining elements of right array
    while (j < n2) {
        arr[k] = right[j];
        j++;
        k++;
    }


    delete[] left;
    delete[] right;
}


// Merge Sort
void mergeSort(int arr[], int low, int high) {

    if (low < high) {

        int mid = low + (high - low) / 2;

        // Divide
        mergeSort(arr, low, mid);
        mergeSort(arr, mid + 1, high);

        // Merge
        merge(arr, low, mid, high);
    }
}


int main() {

    // Input sizes: 10^1 to 10^6
    int sizes[] = {
        10,
        100,
        1000,
        10000,
        100000,
        1000000
    };

    int numberOfTests = 6;


    // Create data file for GNUPlot
    ofstream file("data.txt");

    if (!file) {
        cout << "Error opening data.txt";
        return 1;
    }

    file << "# InputSize AverageTimeMicroseconds\n";


    cout << "Input Size\tAverage Time (microseconds)" << endl;
    cout << "-------------------------------------------" << endl;


    for (int t = 0; t < numberOfTests; t++) {

        int n = sizes[t];

        int *arr = new int[n];


        // Generate unsorted array
        // Using a deterministic pattern
        for (int i = 0; i < n; i++) {
            arr[i] = (n - i) % n;
        }


        /*
           Number of repetitions.

           Small arrays are sorted multiple times so that
           the execution time is measurable.

           Large arrays are sorted fewer times because
           Merge Sort takes more time.
        */

        int repetitions;

        if (n <= 10)
            repetitions = 100000;

        else if (n <= 100)
            repetitions = 10000;

        else if (n <= 1000)
            repetitions = 1000;

        else if (n <= 10000)
            repetitions = 100;

        else if (n <= 100000)
            repetitions = 10;

        else
            repetitions = 1;


        // Start timer
        auto start = high_resolution_clock::now();


        for (int r = 0; r < repetitions; r++) {

            // Regenerate unsorted array before every sort
            for (int i = 0; i < n; i++) {
                arr[i] = (n - i) % n;
            }

            mergeSort(arr, 0, n - 1);
        }


        // Stop timer
        auto stop = high_resolution_clock::now();


        auto duration =
            duration_cast<microseconds>(stop - start);


        // Average execution time
        double averageTime =
            (double)duration.count() / repetitions;


        cout << n << "\t\t"
             << averageTime << endl;


        // Store data for GNUPlot
        file << n << " "
             << averageTime << endl;


        delete[] arr;
    }


    file.close();


    // Create GNUPlot script
    ofstream plotFile("plot.gnu");


    plotFile << "set title 'Merge Sort - Time Complexity'\n";

    plotFile << "set xlabel 'Input Size (n)'\n";

    plotFile << "set ylabel 'Average Time (microseconds)'\n";

    // X-axis in powers of 10
    plotFile << "set logscale x 10\n";

    plotFile << "set grid\n";

    plotFile << "plot 'data.txt' using 1:2 "
             << "with linespoints "
             << "title 'Merge Sort'\n";


    plotFile.close();


    // Open GNUPlot
    system("gnuplot -persist plot.gnu");


    return 0;
}