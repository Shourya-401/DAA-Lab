#include <iostream>
#include <vector>
#include <fstream>
#include <chrono>
#include <cstdlib>

using namespace std;
using namespace std::chrono;

double findMedian(vector<int>& A, vector<int>& B)
{
    int n = A.size();
    int m = B.size();

    // Make A the smaller array
    if (n > m)
        return findMedian(B, A);

    int low = 0;
    int high = n;

    while (low <= high)
    {
        int cutA = (low + high) / 2;
        int cutB = (n + m + 1) / 2 - cutA;

        int leftA, rightA;
        int leftB, rightB;

        if (cutA == 0)
            leftA = -1000000;
        else
            leftA = A[cutA - 1];

        if (cutA == n)
            rightA = 1000000;
        else
            rightA = A[cutA];

        if (cutB == 0)
            leftB = -1000000;
        else
            leftB = B[cutB - 1];

        if (cutB == m)
            rightB = 1000000;
        else
            rightB = B[cutB];

        // Correct partition
        if (leftA <= rightB && leftB <= rightA)
        {
            if ((n + m) % 2 == 0)
            {
                return (max(leftA, leftB) +
                        min(rightA, rightB)) / 2.0;
            }
            else
            {
                return max(leftA, leftB);
            }
        }

        // Move binary search
        if (leftA > rightB)
            high = cutA - 1;
        else
            low = cutA + 1;
    }

    return 0;
}

int main()
{
    ofstream data("median.dat");

    for (int n = 1000; n <= 100000; n += 5000)
    {
        vector<int> A(n);
        vector<int> B(n);

        // Generate two sorted arrays
        for (int i = 0; i < n; i++)
        {
            A[i] = 2 * i;
            B[i] = 2 * i + 1;
        }

        auto start = high_resolution_clock::now();

        double median = findMedian(A, B);

        auto stop = high_resolution_clock::now();

        long long time =
            duration_cast<microseconds>(stop - start).count();

        cout << "n = " << n
             << "  Median = " << median
             << "  Time = " << time
             << " microseconds" << endl;

        data << n << " " << time << endl;
    }

    data.close();

    // GNUplot
    ofstream plot("median.plt");

    plot << "set title 'Median of Two Sorted Arrays'\n";
    plot << "set xlabel 'Input Size'\n";
    plot << "set ylabel 'Time (microseconds)'\n";
    plot << "set grid\n";
    plot << "plot 'median.dat' with linespoints title 'Binary Search'\n";

    plot.close();

    system("gnuplot -persist median.plt");

    return 0;
}