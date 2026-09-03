#include <iostream>
#include <vector>
#include <fstream>
#include <chrono>
#include <cstdlib>
#include <ctime>

using namespace std;
using namespace std::chrono;

// Partition
int partition(vector<int>& a, int low, int high)
{
    // Choose random pivot
    int random = low + rand() % (high - low + 1);

    swap(a[random], a[high]);

    int pivot = a[high];

    int i = low - 1;

    for (int j = low; j < high; j++)
    {
        if (a[j] <= pivot)
        {
            i++;
            swap(a[i], a[j]);
        }
    }

    swap(a[i + 1], a[high]);

    return i + 1;
}

// Quick Sort
void quickSort(vector<int>& a, int low, int high)
{
    if (low < high)
    {
        int p = partition(a, low, high);

        quickSort(a, low, p - 1);
        quickSort(a, p + 1, high);
    }
}

int main()
{
    srand(time(0));

    ofstream data("quick.dat");

    for (int n = 1000; n <= 20000; n += 1000)
    {
        vector<int> a(n);

        // Generate random array
        for (int i = 0; i < n; i++)
            a[i] = rand();

        auto start = high_resolution_clock::now();

        quickSort(a, 0, n - 1);

        auto stop = high_resolution_clock::now();

        long long time =
            duration_cast<microseconds>(stop - start).count();

        cout << "n = " << n
             << "  Time = " << time
             << " microseconds" << endl;

        data << n << " " << time << endl;
    }

    data.close();

    // GNUplot
    ofstream plot("quick.plt");

    plot << "set title 'Randomized Quick Sort'\n";
    plot << "set xlabel 'Input Size'\n";
    plot << "set ylabel 'Time (microseconds)'\n";
    plot << "set grid\n";
    plot << "plot 'quick.dat' with linespoints title 'Quick Sort'\n";

    plot.close();

    system("gnuplot -persist quick.plt");

    return 0;
}