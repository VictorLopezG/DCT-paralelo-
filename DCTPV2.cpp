// cmake --build .\build\ --config Release
// usar omp collapse
// flags -std=c++11 -fopenmp
// ./build/Release/DCTP.exe path threads
#include <opencv2/opencv.hpp>
#include <stdio.h>
#include <chrono>
#include <iostream>
#include <omp.h>

using namespace cv;
using namespace std::chrono;
using namespace std;
#define pi 3.142857
duration<float> calc;

void DCT(Mat in, Mat out, int fila, int columna);

int main(int argc, char *argv[])
{
    auto start_tp = high_resolution_clock::now();
    // leer ruta de la imagen
    Mat matriz = imread(argv[1], 0);
    Mat matr;

    int n_threads = atoi(argv[2]);
    //cout << "size: " << matriz.rows << " x " << matriz.cols << endl;

    matriz.convertTo(matriz, CV_32F);
    // crear una nueva matriz del mismo tamaño
    matriz.copyTo(matr);

    duration<float> elapsed;

    // division de la matriz en matrices de 8x8

#pragma omp parallel num_threads(n_threads)
    {
#pragma omp for schedule(static , 1)

        for (int i = 0; i < matriz.rows; i += 8)
        {
            for (int j = 0; j < matriz.cols; j += 8)
            {
                // cout <<i <<","<<j<<endl;
                DCT(matriz, matr, i, j);
            }
        }
    }
    elapsed = high_resolution_clock::now() - start_tp;

    cout << "Tiempo: " << elapsed.count() << " seg" << endl;

    return 0;
}

void DCT(Mat in, Mat out, int fila, int columna)
{
    float ci, cj, dct1, sum;
    int i, j, k, l;
    int m = 8; // in.rows;
    int n = 8; // in.cols;
    if (fila + 8 > in.rows)
        m = in.rows - fila;
    if (columna + 8 > in.cols)
        n = in.cols - columna;
    // printf("%d , %d\n",fila,columna);

    for (i = 0; i < m; i++)
    {
        for (j = 0; j < n; j++)
        {
            if (i == 0)
                ci = 1 / sqrt(m);
            else
                ci = sqrt(2) / sqrt(m);
            if (j == 0)
                cj = 1 / sqrt(n);
            else
                cj = sqrt(2) / sqrt(n);

            sum = 0;
            for (k = fila; k < fila + m; k++)
            {
                for (l = columna; l < columna + n; l++)
                {
                    dct1 = in.at<float>(k, l) *
                           cos((2 * k - fila + 1) * i * pi / (2 * m));
                    sum = sum + dct1;
                }
            }
            out.at<float>(fila + i, columna + j) = ci * cj * sum;
        }
    }
}
