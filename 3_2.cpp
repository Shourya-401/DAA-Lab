#include <iostream>
#include <vector>
#include <fstream>
#include <chrono>
#include <cstdlib>

using namespace std;
using namespace std::chrono;

typedef vector<vector<int>> Matrix;

// Add two matrices
Matrix add(Matrix A, Matrix B)
{
    int n = A.size();
    Matrix C(n, vector<int>(n));

    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            C[i][j] = A[i][j] + B[i][j];

    return C;
}

// Subtract two matrices
Matrix sub(Matrix A, Matrix B)
{
    int n = A.size();
    Matrix C(n, vector<int>(n));

    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            C[i][j] = A[i][j] - B[i][j];

    return C;
}

// Strassen multiplication
Matrix strassen(Matrix A, Matrix B)
{
    int n = A.size();

    Matrix C(n, vector<int>(n));

    // Base case
    if (n == 1)
    {
        C[0][0] = A[0][0] * B[0][0];
        return C;
    }

    int m = n / 2;

    Matrix A11(m, vector<int>(m));
    Matrix A12(m, vector<int>(m));
    Matrix A21(m, vector<int>(m));
    Matrix A22(m, vector<int>(m));

    Matrix B11(m, vector<int>(m));
    Matrix B12(m, vector<int>(m));
    Matrix B21(m, vector<int>(m));
    Matrix B22(m, vector<int>(m));

    // Divide matrices into 4 parts
    for (int i = 0; i < m; i++)
    {
        for (int j = 0; j < m; j++)
        {
            A11[i][j] = A[i][j];
            A12[i][j] = A[i][j + m];
            A21[i][j] = A[i + m][j];
            A22[i][j] = A[i + m][j + m];

            B11[i][j] = B[i][j];
            B12[i][j] = B[i][j + m];
            B21[i][j] = B[i + m][j];
            B22[i][j] = B[i + m][j + m];
        }
    }

    // Seven multiplications
    Matrix M1 = strassen(add(A11, A22), add(B11, B22));
    Matrix M2 = strassen(add(A21, A22), B11);
    Matrix M3 = strassen(A11, sub(B12, B22));
    Matrix M4 = strassen(A22, sub(B21, B11));
    Matrix M5 = strassen(add(A11, A12), B22);
    Matrix M6 = strassen(sub(A21, A11), add(B11, B12));
    Matrix M7 = strassen(sub(A12, A22), add(B21, B22));

    // Calculate result
    Matrix C11 = add(sub(add(M1, M4), M5), M7);
    Matrix C12 = add(M3, M5);
    Matrix C21 = add(M2, M4);
    Matrix C22 = add(sub(add(M1, M3), M2), M6);

    // Combine result
    for (int i = 0; i < m; i++)
    {
        for (int j = 0; j < m; j++)
        {
            C[i][j] = C11[i][j];
            C[i][j + m] = C12[i][j];
            C[i + m][j] = C21[i][j];
            C[i + m][j + m] = C22[i][j];
        }
    }

    return C;
}

int main()
{
    ofstream data("strassen.dat");

    // Matrix sizes must be powers of 2
    for (int n = 2; n <= 128; n *= 2)
    {
        Matrix A(n, vector<int>(n));
        Matrix B(n, vector<int>(n));

        for (int i = 0; i < n; i++)
        {
            for (int j = 0; j < n; j++)
            {
                A[i][j] = rand() % 10;
                B[i][j] = rand() % 10;
            }
        }

        auto start = high_resolution_clock::now();

        Matrix C = strassen(A, B);

        auto stop = high_resolution_clock::now();

        long long time =
            duration_cast<microseconds>(stop - start).count();

        cout << "n = " << n << "  Time = "
             << time << " microseconds" << endl;

        data << n << " " << time << endl;
    }

    data.close();

    // GNUplot
    ofstream plot("strassen.plt");

    plot << "set title 'Strassen Matrix Multiplication'\n";
    plot << "set xlabel 'Input Size'\n";
    plot << "set ylabel 'Time (microseconds)'\n";
    plot << "set grid\n";
    plot << "plot 'strassen.dat' with linespoints title 'Strassen'\n";

    plot.close();

    system("gnuplot -persist strassen.plt");

    return 0;
}