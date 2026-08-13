#include <iostream>
#include <fstream>
#include <chrono>
#include <cstdlib>

using namespace std;
using namespace std::chrono;


// Search in Rotated Sorted Array
int searchRotatedArray(int arr[], int n, int target) {

    int low = 0;
    int high = n - 1;

    while (low <= high) {

        int mid = low + (high - low) / 2;

        if (arr[mid] == target)
            return mid;

        // Left half is sorted
        if (arr[low] <= arr[mid]) {

            if (arr[low] <= target && target < arr[mid])
                high = mid - 1;
            else
                low = mid + 1;
        }

        // Right half is sorted
        else {

            if (arr[mid] < target && target <= arr[high])
                low = mid + 1;
            else
                high = mid - 1;
        }
    }

    return -1;
}


int main() {

    int sizes[] = {
        10,
        100,
        1000,
        10000,
        100000,
        1000000
    };

    int numberOfTests = 6;

    const int repetitions = 1000000;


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

        // Create rotated sorted array
        int rotation = n / 2;

        for (int i = 0; i < n; i++) {
            arr[i] = (i + rotation) % n;
        }


        // Target does not exist
        // This forces worst-case search
        int target = -1;


        volatile int result;


        // Start timer
        auto start = high_resolution_clock::now();


        // Repeat search many times
        for (int r = 0; r < repetitions; r++) {
            result = searchRotatedArray(arr, n, target);
        }


        // Stop timer
        auto stop = high_resolution_clock::now();


        auto duration =
            duration_cast<microseconds>(stop - start);


        // Calculate average time
        double averageTime =
            (double)duration.count() / repetitions;


        cout << n << "\t\t"
             << averageTime << endl;


        file << n << " "
             << averageTime << endl;


        delete[] arr;
    }


    file.close();


    // Create GNUPlot script
    ofstream plotFile("plot.gnu");

    plotFile << "set title 'Search in Rotated Sorted Array - Time Complexity'\n";

    plotFile << "set xlabel 'Input Size (n)'\n";

    plotFile << "set ylabel 'Average Time (microseconds)'\n";

    plotFile << "set logscale x 10\n";

    plotFile << "set grid\n";

    plotFile << "plot 'data.txt' using 1:2 "
             << "with linespoints "
             << "title 'Binary Search'\n";

    plotFile.close();


    // Open GNUPlot
    system("gnuplot -persist plot.gnu");


    return 0;
}