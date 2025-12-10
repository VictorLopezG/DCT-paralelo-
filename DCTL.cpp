// cmake --build .\build\ --config Release
// usar omp collapse
//ley de Amdahl 98% paralelizable
//eficiencia = speed up/n° hebras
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
    auto start_li = high_resolution_clock::now();
    // leer ruta de la imagen
    Mat matriz = imread(argv[1], 0);
    Mat matr;

    //cout << "size: " << matriz.rows << " x " << matriz.cols << endl;

    matriz.convertTo(matriz, CV_32F);
    // crear una nueva matriz del mismo tamaño
    matriz.copyTo(matr);

    duration<float> linear;
    linear= high_resolution_clock::now() - start_li;
    duration<float> parallel;
    int j,i;
    auto start_pa = high_resolution_clock::now();

//#pragma omp parallel num_threads(n_threads) 
    {
//#pragma omp for collapse(2) schedule(dynamic)
        //Procesar la matriz en submatrices de 8x8
        for (i = 0; i < matriz.rows; i += 8)
        {
            for (j = 0; j < matriz.cols; j += 8)
            {
                DCT(matriz, matr, i, j);
            }
        }
    }
    parallel = high_resolution_clock::now() - start_pa;
    cout << "Tiempo: " << linear.count()+parallel.count() << " seg" << endl;
    cout << "Paralelizable "<<parallel.count()*100/(linear.count()+parallel.count()) << '%'<< endl;
    return 0;
}

void DCT(Mat in, Mat out, int fila, int columna)
{
    float ci, cj, dct1, sum;
    int i, j, k, l;
    int m = 8;
    int n = 8; 
    if (fila + 8 > in.rows)
        m = in.rows - fila;
    if (columna + 8 > in.cols)
        n = in.cols - columna;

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
                           cos((2 * k - fila + 1) * i * pi / (2 * m)) *
                           cos((2 * l - columna + 1) * j * pi / (2 * n));
                    sum = sum + dct1;
                }
            }
            out.at<float>(fila + i, columna + j) = ci * cj * sum;
        }
    }
}
