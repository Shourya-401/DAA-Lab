#include <iostream>
#include <vector>
#include <fstream>
#include <chrono>
#include <cstdlib>

using namespace std;
using namespace std::chrono;

int main()
{
    ofstream data("brute.dat");

    for (int n = 10; n <= 200; n += 10)
    {
        vector<vector<int>> A(n, vector<int>(n));
        vector<vector<int>> B(n, vector<int>(n));
        vector<vector<int>> C(n, vector<int>(n, 0));

        // Generate random matrices
        for (int i = 0; i < n; i++)
        {
            for (int j = 0; j < n; j++)
            {
                A[i][j] = rand() % 10;
                B[i][j] = rand() % 10;
            }
        }

        // Start timer
        auto start = high_resolution_clock::now();

        // Matrix multiplication
        for (int i = 0; i < n; i++)
        {
            for (int j = 0; j < n; j++)
            {
                for (int k = 0; k < n; k++)
                {
                    C[i][j] += A[i][k] * B[k][j];
                }
            }
        }

        // Stop timer
        auto stop = high_resolution_clock::now();

        long long time =
            duration_cast<microseconds>(stop - start).count();

        cout << "n = " << n << "  Time = "
             << time << " microseconds" << endl;

        data << n << " " << time << endl;
    }

    data.close();

    // GNUplot
    ofstream plot("brute.plt");

    plot << "set title 'Brute Force Matrix Multiplication'\n";
    plot << "set xlabel 'Input Size'\n";
    plot << "set ylabel 'Time (microseconds)'\n";
    plot << "set grid\n";
    plot << "plot 'brute.dat' with linespoints title 'Brute Force'\n";

    plot.close();

    system("gnuplot -persist brute.plt");

    return 0;
}