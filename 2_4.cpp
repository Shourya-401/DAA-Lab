#include <iostream>
#include <fstream>
#include <chrono>
#include <cstdlib>

using namespace std;
using namespace std::chrono;


// Merge two sorted parts and count inversions
long long mergeAndCount(int arr[], int low, int mid, int high) {

    int n1 = mid - low + 1;
    int n2 = high - mid;

    int *left = new int[n1];
    int *right = new int[n2];


    // Copy elements into temporary arrays
    for (int i = 0; i < n1; i++)
        left[i] = arr[low + i];

    for (int j = 0; j < n2; j++)
        right[j] = arr[mid + 1 + j];


    int i = 0;
    int j = 0;
    int k = low;

    long long inversions = 0;


    // Merge and count inversions
    while (i < n1 && j < n2) {

        if (left[i] <= right[j]) {

            arr[k] = left[i];
            i++;
        }

        else {

            arr[k] = right[j];
            j++;

            /*
               Every remaining element in left[]
               forms an inversion with right[j].
            */
            inversions += (n1 - i);
        }

        k++;
    }


    // Remaining elements of left[]
    while (i < n1) {
        arr[k] = left[i];
        i++;
        k++;
    }


    // Remaining elements of right[]
    while (j < n2) {
        arr[k] = right[j];
        j++;
        k++;
    }


    delete[] left;
    delete[] right;


    return inversions;
}


// Merge Sort with inversion counting
long long mergeSortAndCount(int arr[], int low, int high) {

    if (low >= high)
        return 0;


    int mid = low + (high - low) / 2;


    // Count inversions in left half
    long long leftInversions =
        mergeSortAndCount(arr, low, mid);


    // Count inversions in right half
    long long rightInversions =
        mergeSortAndCount(arr, mid + 1, high);


    // Count split inversions while merging
    long long splitInversions =
        mergeAndCount(arr, low, mid, high);


    return leftInversions +
           rightInversions +
           splitInversions;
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


    // Create file for GNUPlot
    ofstream file("data.txt");

    if (!file) {
        cout << "Error opening data.txt";
        return 1;
    }


    file << "# InputSize AverageTimeMicroseconds\n";


    cout << "Input Size\tInversions\t\tAverage Time (microseconds)"
         << endl;

    cout << "------------------------------------------------------------"
         << endl;


    for (int t = 0; t < numberOfTests; t++) {

        int n = sizes[t];


        int *arr = new int[n];


        /*
           Generate a reverse-sorted array.

           Example for n = 5:

           5 4 3 2 1

           This produces the maximum number
           of inversions.
        */

        for (int i = 0; i < n; i++) {
            arr[i] = n - i;
        }


        /*
           Number of repetitions.

           Smaller arrays are repeated more times
           so that execution time is measurable.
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


        long long inversionCount = 0;


        // Start timer
        auto start = high_resolution_clock::now();


        for (int r = 0; r < repetitions; r++) {

            // Generate reverse-sorted array again
            for (int i = 0; i < n; i++) {
                arr[i] = n - i;
            }


            inversionCount =
                mergeSortAndCount(arr, 0, n - 1);
        }


        // Stop timer
        auto stop = high_resolution_clock::now();


        auto duration =
            duration_cast<microseconds>(stop - start);


        // Average execution time
        double averageTime =
            (double)duration.count() / repetitions;


        cout << n << "\t\t"
             << inversionCount << "\t\t"
             << averageTime << endl;


        // Store input size and time for GNUPlot
        file << n << " "
             << averageTime << endl;


        delete[] arr;
    }


    file.close();


    // Create GNUPlot script
    ofstream plotFile("plot.gnu");


    plotFile << "set title 'Count Inversions using Merge Sort - Time Complexity'\n";

    plotFile << "set xlabel 'Input Size (n)'\n";

    plotFile << "set ylabel 'Average Time (microseconds)'\n";

    // X-axis in powers of 10
    plotFile << "set logscale x 10\n";

    plotFile << "set grid\n";

    plotFile << "plot 'data.txt' using 1:2 "
             << "with linespoints "
             << "title 'Merge Sort Inversion Count'\n";


    plotFile.close();


    // Open GNUPlot
    system("gnuplot -persist plot.gnu");


    return 0;
}