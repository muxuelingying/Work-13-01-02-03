#include <iostream>
#include <cstdlib>
#include <fstream>
#include <cmath>
#include <graphics.h>
#include <conio.h>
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
void solution(double**matrix, int row, int col, ofstream& fout, double* solution_vals = nullptr) {
    bool panduan = false;
    int free_count = 0;
    for (int i = 0; i < row; i++){
        for (int j = 0; j < col; j++){
            double val = matrix[i][j];
            if (fabs(val) < 1e-9)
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
        if (fabs(matrix[i][col - 1]) > eps && a == 0) {
            panduan = true;
            break;
        } 
    }
    if (panduan) {
        fout << "no solution" << endl;
        return ;
    }
    if (solution_vals != nullptr) {
        for (int j = 0; j < col - 1; j++) {
            solution_vals[j] = 0.0; // 初始化为0（自由变量默认0）
        }
    }
    for (int j = 0; j < col - 1; j++) {
        int b = 0;
        int row_with_one = -1;
        for (int i = 0; i < row; i++) {
            if (fabs(matrix[i][j]) > eps) {
                b++; 
                row_with_one = i;
            }  
        }
        if (b == 1) {
            double val = matrix[row_with_one][col - 1];
            fout << "x" << j + 1 << " = " << val << endl;
            if (solution_vals != nullptr) {
                solution_vals[j] = val;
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
void CramerMethod(double a1, double b1, double c1,double a2, double b2, double c2,double &x,double &y) {//kx,y,b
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
void ReadFile(const char* filename, int& M, int& N, double**& matrix) {
    ifstream fin(filename);
    fin >> M >> N;//M 个方程(行),N 个未知数(列)
    int col = N + 1;
    matrix = new double* [M];
    for (int i = 0; i < M; i++) {
        matrix[i] = new double[col];
    }

    for (int i = 0; i < M; i++) {
        for (int j = 0; j < col; j++) {
            fin >> matrix[i][j];
        }
    }

    fin.close();
}
void drawAxesWithTicks() {
    setcolor(BLACK);
    // 坐标轴
    line(0, 300, 800, 300);   // x轴
    line(400, 0, 400, 600);   // y轴

    for (int x = -10; x <= 10; x++) {
        int screenX = 400 + x * 20;
        line(screenX, 295, screenX, 305);
    }
    for (int y = -10; y <= 10; y++) {
        int screenY = 300 - y * 20;
        line(395, screenY, 405, screenY);
    }
}
void drawLines(double lines[][2], int lineCount) {
    cleardevice();                     // 清空整个窗口
    setbkcolor(WHITE);
    drawAxesWithTicks();

    COLORREF colors[] = { RED, GREEN, BLUE, MAGENTA, CYAN, YELLOW };
    for (int i = 0; i < lineCount; i++) {
        double k = lines[i][0];
        double b = lines[i][1];
        setcolor(colors[i % 6]);

        double math_x1 = -200;
        double math_y1 = k * math_x1 + b;
        int screen_x1 = (int)(math_x1 * 20 + 400);
        int screen_y1 = (int)(300 - math_y1 * 20);

        double math_x2 = 200;
        double math_y2 = k * math_x2 + b;
        int screen_x2 = (int)(math_x2 * 20 + 400);
        int screen_y2 = (int)(300 - math_y2 * 20);

        line(screen_x1, screen_y1, screen_x2, screen_y2);
    }
}
void drawLines(double lines[3][2]) {
    drawLines(lines, 3);
}
int main() {
    int M, N;
    double** matrix = nullptr;
    double twoLines[2][2];
    {
        ReadFile("file.txt", M, N, matrix);
        int col = N + 1;
        GaussMethod(matrix, M, col);
        ofstream fout("output.txt");
        solution(matrix, M, col, fout);
        fout.close();
        for (int i = 0; i < M; i++) delete[] matrix[i];
        delete[] matrix;
    }
    //两条直线的交点坐标
    {
        ReadFile("input1.txt", M, N, matrix);
        int col = N + 1;
        for (int i = 0; i < 2; i++) {
            double a = matrix[i][0], b = matrix[i][1], c = matrix[i][2];
            if (fabs(b) > eps) {
                twoLines[i][0] = -a / b;   // k
                twoLines[i][1] = c / b;   // b
            }
            else {
                twoLines[i][0] = 1e9;
                twoLines[i][1] = c / a;
            }
        }
        GaussMethod(matrix, M, col);
        double sol[2] = { 0 };
        ofstream fout("output1.txt");
        solution(matrix, M, col, fout, sol);
        fout.close();
        for (int i = 0; i < M; i++) delete[] matrix[i];
        delete[] matrix;
    }
    //三个平面的交点坐标
    {
        ReadFile("input2.txt", M, N, matrix);
        int col = N + 1;
        GaussMethod(matrix, M, col);
        ofstream fout("output2.txt");
        solution(matrix, M, col, fout);
        fout.close();
        for (int i = 0; i < M; i++) delete[] matrix[i];
        delete[] matrix;
    }
    //平面上给定三条直线，求交点构成的三角形面积。
    cout << "请输入三个方程" << endl;
    double x1, y1, x2, y2, x3, y3;
    double s;
    double straightline[3][2] = {0};
    for (int i = 0; i < 3; i++) {
        cin >> straightline[i][0] >> straightline[i][1];
    }
    for (int i = 0; i < 3; i++) {
        double k = straightline[i][0];
        double b = straightline[i][1];
        cout << "y = " << k << "x + " << b << endl;
    }
    CramerMethod(straightline[0][0], -1.0, -straightline[0][1],straightline[1][0], -1.0, -straightline[1][1],x1,y1);
    CramerMethod(straightline[1][0], -1.0, -straightline[1][1],straightline[2][0], -1.0, -straightline[2][1],x2,y2);
    CramerMethod(straightline[2][0], -1.0, -straightline[2][1],straightline[0][0], -1.0, -straightline[0][1],x3,y3);
    s = fabs((x2 - x1)*(y3 - y1)-(x3 - x1)*(y2 - y1))*0.5;
    cout << "交点构成的三角形面积:" << s << endl;
    cout << endl << "按任意键打开绘图窗口..." << endl;
    cin.ignore();  // 清空缓冲区（必须加，否则会跳）
    getchar();
//绘图部分
    initgraph(800, 600);
    setbkcolor(WHITE);   

    drawLines(twoLines, 2);
    cout << "已画两条直线，按任意键清空并画三条直线..." << endl;
    getchar();  
   
    drawLines(straightline, 3);
    cout << "三条直线已画，按任意键关闭窗口..." << endl;
    getchar();
    closegraph();
    //system("start https://www.geogebra.org/classic");
}