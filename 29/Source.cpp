#include <iostream>
#include <cmath>
#include <iomanip>
#include <string>
using namespace std;
void showTrajectory(double x[], double y[], int n, double maxX, double maxY) {
    const int WIDTH = 60;
    const int HEIGHT = 20;
    char grid[HEIGHT][WIDTH + 1];
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = ' ';
        }
        grid[i][WIDTH] = '\0';
    }
    for (int i = 0; i < HEIGHT; i++) {
        grid[i][0] = '|';
    }
    for (int j = 0; j < WIDTH; j++) {
        grid[HEIGHT - 1][j] = '-';
    }
    grid[HEIGHT - 1][0] = '+';
    for (int i = 0; i < n; i++) {
        if (y[i] >= 0) {
            int px = (int)((x[i] / maxX) * (WIDTH - 1));
            int py = HEIGHT - 1 - (int)((y[i] / maxY) * (HEIGHT - 1));
            if (px >= 0 && px < WIDTH && py >= 0 && py < HEIGHT) {
                grid[py][px] = '*';
            }
        }
    }
    cout << "\ngraficheskoe predstavlenie traektorii (y):" << endl;
    cout << "  ^" << endl;
    for (int i = 0; i < HEIGHT; i++) {
        cout << setw(3) << (int)(maxY * (1 - (double)i / HEIGHT)) << " " << grid[i] << endl;
    }
    cout << "  +" << string(WIDTH, '-') << ">" << endl;
    cout << "  0" << string(WIDTH / 4, ' ') << (int)(maxX / 4)
        << string(WIDTH / 4, ' ') << (int)(maxX / 2)
        << string(WIDTH / 4, ' ') << (int)(3 * maxX / 4)
        << string(WIDTH / 4, ' ') << (int)maxX << " (m)" << endl;
}
int main() {
    const double g = 9.81;
    const double pi = 3.1415926535;
    double v0;
    double alpha;
    int n;
    double v0x, v0y;
    double T;
    double dt;
    cout << "    raschet traektorii poleta snaryda" << endl;
    cout << "uskorenie svobodnovo padenia g = " << g << " m/s^2" << endl;
    cout << "formuly:" << endl;
    cout << "  v0x = v0 * cos(alpha)" << endl;
    cout << "  v0y = v0 * sin(alpha)" << endl;
    cout << "  T = 2 * v0y / g" << endl;
    cout << "  x(t) = v0x * t" << endl;
    cout << "  y(t) = v0y * t - g * t^2 / 2" << endl;
    cout << "vvesti nachalnyu skorost (m/s): ";
    cin >> v0;
    if (v0 <= 0) {
        cerr << "oshibka: skorost dolsno byt poloshitelnoi!" << endl;
        return 1;
    }
    cout << "vvesti ugol zapuska: ";
    cin >> alpha;
    if (alpha < 0 || alpha > 90) {
        cerr << "oshibka: ugol dolshen byt v diapazone ot 0 до 90 gradusov!" << endl;
        return 1;
    }
    cout << "vvesti kolichestvo tochek traektorii: ";
    cin >> n;
    if (n < 2) {
        cerr << "oshibka: kolichestvo tochek dolsno byt ne menee 2!" << endl;
        return 1;
    }
    double alphaRad = alpha * pi / 180.0;
    v0x = v0 * cos(alphaRad);
    v0y = v0 * sin(alphaRad);
    T = 2 * v0y / g;
    dt = T / (n - 1);
    double* xCoords = new double[n];
    double* yCoords = new double[n];
    double maxX = 0;
    double maxY = 0;
    cout << "\nresultaty:" << endl;
    cout << setw(12) << " tochki"
        << setw(15) << "vrema (s)"
        << setw(15) << "X (m)"
        << setw(15) << "Y (m)" << endl;
    for (int i = 0; i < n; i++) {
        double t = i * dt;
        double x = v0x * t;
        double y = v0y * t - g * t * t / 2;
        if (y < 0) y = 0;
        xCoords[i] = x;
        yCoords[i] = y;
        if (x > maxX) maxX = x;
        if (y > maxY) maxY = y;
        cout << setw(8) << (i + 1)
            << setw(12) << fixed << setprecision(2) << t
            << setw(15) << fixed << setprecision(2) << x
            << setw(15) << fixed << setprecision(2) << y << endl;
    }
    double maxHeight = (v0y * v0y) / (2 * g);
    double maxRange = (v0 * v0 * sin(2 * alphaRad)) / g;
    cout << "\ndopolnitelnye parametru:" << endl;
    cout << "  maksimalnya vusota poleta: " << fixed << setprecision(2) << maxHeight << " м" << endl;
    cout << "  maksimalnya dalnost poleta: " << fixed << setprecision(2) << maxRange << " м" << endl;
    cout << "  Полное время полёта: " << fixed << setprecision(2) << T << " с" << endl;
    cout << "  Шаг дискретизации: " << fixed << setprecision(3) << dt << " с" << endl;
    if (n <= 100 && maxY > 0) {
        showTrajectory(xCoords, yCoords, n, maxX, maxY);
    }
    delete[] xCoords;
    delete[] yCoords;
    cin.ignore();
    cin.get();
    return 0;
}