#include <iostream>
#include <cstdlib>
#include <fstream>
#include <cmath>
using namespace std;
const double eps = 1e-9;
void GaussMethod(double** matrix, int row, int col) {
    for (int temp = 0; temp < row && temp < col - 1; temp++) 
    {
        int maxrow = temp;//Поменять строку с нулевым первым элементом.
        for (int i = temp; i <row; i++) {
            if (fabs(matrix[i][temp]) > fabs(matrix[maxrow][temp])) {
                maxrow = i;
            }
        }
        swap(matrix[temp], matrix[maxrow]);
        if (fabs(matrix[temp][temp]) < eps)
            continue;

        double div = matrix[temp][temp];
        /*Привести диагональные элементы 
        к единице, начиная с нуля.*/
        for (int j = 0; j < col; j++)
            matrix[temp][j] = matrix[temp][j]/div;

        for (int i = 0; i < row; i++) 
        {
            if (i != temp && fabs(matrix[i][temp]) > eps)
            {                                         //Вычесть из строки первый элемент,     
                double factor = matrix[i][temp];      //умноженный на нулевую строку, для
                for (int j = 0; j < col; j++)         //исключения первого элемента
                {
                    matrix[i][j] = matrix[i][j] - factor * matrix[temp][j];
                }
            }
        }
    }
}
void solution(double**matrix, int row, int col, ofstream& fout) {
    bool panduan = false;
    int free_count = 0;
    for (int i = 0; i < row; i++){
        for (int j = 0; j < col; j++){
            double val = matrix[i][j];
            if (fabs(val) < 1e-6)
                val = 0.0;
            fout << (int)round(val) << "\t";
        }
        fout << endl;
    }
    for (int i = 0; i < row; i++) {
        int a = 0;
        for (int j = 0; j < col-1; j++) {
            if (fabs(matrix[i][j]) > eps)
                a++;
        }
        if (fabs((matrix[i][col - 1]) > eps) && a == 0) {
            panduan = true;
            break;
        } 
    }
    if (panduan) {
        fout << "no solution" << endl;
    }
    for (int j = 0; j < col - 1; j++) {
        int b = 0;
        for (int i = 0; i < row; i++) {
            if (fabs(matrix[i][j]) > eps) {
                b++; 
            }  
        }
        if (b == 1) {
            for (int i = 0; i < row; i++) {
                if (fabs(matrix[i][j]) > eps) {
                    fout << "x" << j + 1 << " = " << matrix[i][col - 1] << endl;
                }
            }
        }
        else {
            free_count++;
            fout << "x" << j + 1 << " = 0 (Free variable)" << endl;
        }
    }
    if (free_count == 0) {
        fout << "unique solution" << endl;
    }
    else {
        fout << "infinitely many solutions" << endl;
    }
}
void solve(double a1, double b1, double c1,double a2, double b2, double c2,double &x,double &y) {//kx,y,b
    double D = a1 * b2 - a2 * b1;
    if (fabs(D) < 1e-9) {
        cout << "平行或重合，无交点" << endl;
        x = 0; y = 0;
        return;
    }
    x = (c1 * b2 - c2 * b1) / D;
    y = (a1 * c2 - a2 * c1) / D;
    cout << "( " << x << "," << y << " )" << endl;
}
int main() {
	ifstream fin("file.txt");
	int M, N; //M 个方程(行),N 个未知数(列)
	fin >> M >> N;
	int col = N + 1;
	double** matrix = new double* [M];
	for (int i = 0; i < M; i++) {
		matrix[i] = new double[col];
	}
	for (int i = 0; i < M; i++) {
		for (int j = 0; j < col; j++) {
			fin >> matrix[i][j];
		}
	}
    GaussMethod(matrix,M,col);
    ofstream fout("putout.txt");
    solution(matrix, M, col,fout);
    fin.close();
    fout.close();
    for (int i = 0; i < M; i++) delete[] matrix[i];
    delete[] matrix;
    //平面上给定三条直线，求交点构成的三角形面积。
    cout << "请输入三个方程" << endl;
    double x1,y1,x2,y2,x3,y3;
    double k, b;
    double s;
    double line[3][2] = {0};
    for (int i = 0; i < 3; i++) {
        cin >> line[i][0] >> line[i][1];
    }
    for (int i = 0; i < 3; i++) {
        double k = line[i][0];
        double b = line[i][1];
        cout << "y = " << k << "x + " << b << endl;
    }
    solve(line[0][0], -1.0, -line[0][1],line[1][0], -1.0, -line[1][1],x1,y1);
    solve(line[1][0], -1.0, -line[1][1],line[2][0], -1.0, -line[2][1],x2,y2);
    solve(line[2][0], -1.0, -line[2][1],line[0][0], -1.0, -line[0][1],x3,y3);
    s = fabs((x2 - x1)*(y3 - y1)-(x3 - x1)*(y2 - y1))*0.5;
    cout << "交点构成的三角形面积:"<<s<<endl;
    system("start https://www.geogebra.org/classic");
}