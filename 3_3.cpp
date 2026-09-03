#include <iostream>
#include <vector>
#include <fstream>
#include <chrono>
#include <cstdlib>

using namespace std;
using namespace std::chrono;

// Check if pages can be allocated
bool possible(vector<int> pages, int students, int maxPages)
{
    int student = 1;
    int currentPages = 0;

    for (int i = 0; i < pages.size(); i++)
    {
        if (currentPages + pages[i] <= maxPages)
        {
            currentPages += pages[i];
        }
        else
        {
            student++;
            currentPages = pages[i];
        }
    }

    return student <= students;
}

// Binary search
int findMinimum(vector<int> pages, int students)
{
    int low = 0;
    int high = 0;

    for (int i = 0; i < pages.size(); i++)
    {
        high += pages[i];

        if (pages[i] > low)
            low = pages[i];
    }

    int answer = high;

    while (low <= high)
    {
        int mid = (low + high) / 2;

        if (possible(pages, students, mid))
        {
            answer = mid;
            high = mid - 1;
        }
        else
        {
            low = mid + 1;
        }
    }

    return answer;
}

int main()
{
    ofstream data("pages.dat");

    int students = 5;

    for (int n = 10; n <= 1000; n += 10)
    {
        vector<int> pages(n);

        // Generate page counts
        for (int i = 0; i < n; i++)
            pages[i] = 100 + rand() % 900;

        auto start = high_resolution_clock::now();

        int answer = findMinimum(pages, students);

        auto stop = high_resolution_clock::now();

        long long time =
            duration_cast<microseconds>(stop - start).count();

        cout << "Books = " << n
             << "  Minimum = " << answer
             << "  Time = " << time << " microseconds" << endl;

        data << n << " " << time << endl;
    }

    data.close();

    // GNUplot
    ofstream plot("pages.plt");

    plot << "set title 'Book Allocation using Binary Search'\n";
    plot << "set xlabel 'Number of Books'\n";
    plot << "set ylabel 'Time (microseconds)'\n";
    plot << "set grid\n";
    plot << "plot 'pages.dat' with linespoints title 'Binary Search'\n";

    plot.close();

    system("gnuplot -persist pages.plt");

    return 0;
}