#include <cstdlib>
#include <iostream>
#include <fstream>
#include <iomanip>
#include <chrono>
#include <string>
#include <vector>
#include <windows.h>
#include <omp.h>

using namespace std;
using namespace chrono;

// Запись матрицы в файл
void writeMatrixToFile(const float* mat, int size, const string& filename)
{
    ofstream fout(filename);

    if (!fout.is_open())
    {
        cerr << "Ошибка открытия файла: " << filename << endl;
        return;
    }

    fout << fixed << setprecision(10);

    for (int i = 0; i < size; i++)
    {
        for (int j = 0; j < size; j++)
        {
            fout << mat[i * size + j];

            if (j < size - 1)
                fout << " ";
        }

        fout << endl;
    }

    fout.close();
}

int main()
{
    SetConsoleOutputCP(1251);
    SetConsoleCP(1251);

    // Размеры матриц
    vector<int> sizes =
    {
        200,
        400,
        800,
        1200,
        1600,
        2000
    };

    // Количество потоков
    vector<int> threadCounts =
    {
        1,
        2,
        4,
        8
    };

    // Файл времени
    ofstream timeFile("timings_openmp.txt");

    if (!timeFile.is_open())
    {
        cerr << "Не удалось создать timings_openmp.txt" << endl;
        return -1;
    }

    timeFile << "N\tThreads\tTime(s)" << endl;

    // Перебор размеров
    for (int N : sizes)
    {
        cout << "\n===================================" << endl;
        cout << "Размер матрицы N = " << N << endl;
        cout << "===================================" << endl;

        // Выделение памяти
        float* A = new float[N * N];
        float* B = new float[N * N];
        float* C = new float[N * N];

        // Инициализация матриц
        for (int i = 0; i < N; i++)
        {
            for (int j = 0; j < N; j++)
            {
                A[i * N + j] = (i + 1) * (j + 1);
                B[i * N + j] = (i + 1) + 2 * (j + 1);
            }
        }

        // Сохранение исходных матриц
        string fileA = "A_" + to_string(N) + ".txt";
        string fileB = "B_" + to_string(N) + ".txt";

        writeMatrixToFile(A, N, fileA);
        writeMatrixToFile(B, N, fileB);

        // Эксперименты с потоками
        for (int threads : threadCounts)
        {
            cout << "\nПотоков: " << threads << endl;

            omp_set_num_threads(threads);

            auto start = high_resolution_clock::now();

            // Параллельное умножение матриц
#pragma omp parallel for
            for (int i = 0; i < N; i++)
            {
                for (int j = 0; j < N; j++)
                {
                    float sum = 0.0f;

                    for (int k = 0; k < N; k++)
                    {
                        sum += A[i * N + k] * B[k * N + j];
                    }

                    C[i * N + j] = sum;
                }
            }

            auto end = high_resolution_clock::now();

            duration<double> elapsed = end - start;

            double seconds = elapsed.count();

            cout << "Время выполнения: "
                 << seconds
                 << " секунд"
                 << endl;

            // Запись времени
            timeFile
                << N << "\t"
                << threads << "\t"
                << seconds << endl;

            // Сохранение результата
            string fileC =
                "C_" +
                to_string(N) +
                "_T" +
                to_string(threads) +
                ".txt";

            writeMatrixToFile(C, N, fileC);
        }

        // Освобождение памяти
        delete[] A;
        delete[] B;
        delete[] C;
    }

    timeFile.close();

    cout << "\nВсе эксперименты завершены." << endl;

    return 0;
}