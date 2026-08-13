#include <bits/stdc++.h>
using namespace std;
using namespace std::chrono;

const int MAX = 100000;

void arrgen(int a[], int b[], int n, int m) {

    for (int i = 0; i < n; i++)
        a[i] = i;

    for (int i = 0; i < m; i++)
        b[i] = i + n / 2;
}

void unionIntersection(int a[], int b[], int n, int m,
                       int uni[], int inter[], int &u, int &in) {

    int i = 0, j = 0;
    u = 0;
    in = 0;

    while (i < n && j < m) {

        if (a[i] < b[j])
            uni[u++] = a[i++];

        else if (a[i] > b[j])
            uni[u++] = b[j++];

        else {
            uni[u++] = a[i];
            inter[in++] = a[i];
            i++;
            j++;
        }
    }

    while (i < n)
        uni[u++] = a[i++];

    while (j < m)
        uni[u++] = b[j++];
}

int main() {

    int sizes[] = {10, 100, 1000, 10000, 100000};

    int a[MAX], b[MAX];
    int uni[2 * MAX], inter[MAX];

    ofstream file("data.txt");

    for (int t = 0; t < 5; t++) {

        int n = sizes[t];
        int m = sizes[t];

        int u, in;

        arrgen(a, b, n, m);

        auto start = high_resolution_clock::now();

        unionIntersection(a, b, n, m, uni, inter, u, in);

        auto stop = high_resolution_clock::now();

        auto time = duration_cast<microseconds>(stop - start);

        cout << n << "\t"
             << time.count() << " microseconds\n";

        file << n << " " << time.count() << "\n";
    }

    file.close();

    ofstream plot("plot.gnu");

    plot << "set title 'Union and Intersection - Time Complexity'\n";
    plot << "set xlabel 'Input Size (n)'\n";
    plot << "set ylabel 'Time (microseconds)'\n";
    plot << "set logscale x 10\n";
    plot << "set grid\n";
    plot << "plot 'data.txt' with linespoints title 'Execution Time'\n";

    plot.close();

    system("gnuplot -persist plot.gnu");

    return 0;
}