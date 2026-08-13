#include<bits/stdc++.h>
using namespace std;
using namespace std::chrono;

// Function to find Union and Intersection
void unionIntersection(int a[], int b[], int n, int m,
                        int uni[], int inter[],
                        int &u, int &in) {

    int i = 0, j = 0;
    u = 0;
    in = 0;

    while (i < n && j < m) {

        if (a[i] < b[j]) {

            if (u == 0 || uni[u - 1] != a[i])
                uni[u++] = a[i];

            i++;
        }

        else if (a[i] > b[j]) {

            if (u == 0 || uni[u - 1] != b[j])
                uni[u++] = b[j];

            j++;
        }

        else {

            // Common element
            if (u == 0 || uni[u - 1] != a[i])
                uni[u++] = a[i];

            if (in == 0 || inter[in - 1] != a[i])
                inter[in++] = a[i];

            i++;
            j++;
        }
    }

    // Remaining elements of first array
    while (i < n) {

        if (u == 0 || uni[u - 1] != a[i])
            uni[u++] = a[i];

        i++;
    }

    // Remaining elements of second array
    while (j < m) {

        if (u == 0 || uni[u - 1] != b[j])
            uni[u++] = b[j];

        j++;
    }
}


int main() {

    // Input sizes: 10^1, 10^2, 10^3, 10^4, 10^5
    int sizes[] = {10, 100, 1000, 10000, 100000};

    int numberOfTests = 5;


    // File to store input size and execution time
    ofstream file("data.txt");

    if (!file) {
        cout << "Error opening data.txt";
        return 1;
    }

    file << "# InputSize TimeMicroseconds\n";


    cout << "Input Size\tTime (microseconds)" << endl;
    cout << "-----------------------------------" << endl;


    for (int t = 0; t < numberOfTests; t++) {

        int n = sizes[t];
        int m = sizes[t];


        // Dynamic arrays
        int *a = new int[n];
        int *b = new int[m];

        int *uni = new int[n + m];
        int *inter = new int[min(n, m)];


        // Generate sorted arrays
        for (int i = 0; i < n; i++)
            a[i] = 2 * i;

        for (int i = 0; i < m; i++)
            b[i] = 2 * i + 1;


        int u, in;


        // Start timer
        auto start = high_resolution_clock::now();


        // Run algorithm
        unionIntersection(a, b, n, m, uni, inter, u, in);


        // Stop timer
        auto stop = high_resolution_clock::now();


        // Calculate execution time
        auto duration =
            duration_cast<microseconds>(stop - start);


        // Display result
        cout << n << "\t\t"
             << duration.count() << endl;


        // Save data for GNUPlot
        file << n << " "
             << duration.count() << endl;


        // Free memory
        delete[] a;
        delete[] b;
        delete[] uni;
        delete[] inter;
    }


    file.close();


  // GNUPlot commands
ofstream plotFile("plot.gnu");

plotFile << "set title 'Union and Intersection - Time Complexity'\n";
plotFile << "set xlabel 'Input Size (n)'\n";
plotFile << "set ylabel 'Time (microseconds)'\n";

// Logarithmic scale for X-axis
plotFile << "set logscale x 10\n";

plotFile << "set grid\n";

// Plot line + data point labels
plotFile << "plot 'data.txt' using 1:2 "
         << "with linespoints "
         << "title 'Execution Time', "
         << "'data.txt' using 1:2:(sprintf('%.0f', $2)) "
         << "with labels offset 1,1 notitle\n";

plotFile.close();

// Open GNUPlot
system("gnuplot -persist plot.gnu");

    return 0;
}