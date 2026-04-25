#include <iostream>
#include <iomanip>
using namespace std;

int main() {
    int n;
    cout << "Enter number of data points: ";
    cin >> n;

    double x[n], y[n][n];

    // Input x values
    cout << "Enter x values:\n";
    for (int i = 0; i < n; i++) {
        cin >> x[i];
    }

    // Input y values
    cout << "Enter y values:\n";
    for (int i = 0; i < n; i++) {
        cin >> y[i][0];
    }

    // Construct forward difference table
    for (int j = 1; j < n; j++) {
        for (int i = 0; i < n - j; i++) {
            y[i][j] = y[i+1][j-1] - y[i][j-1];
        }
    }

    // Print forward difference table
    cout << "\nForward Difference Table:\n";
    for (int i = 0; i < n; i++) {
        cout << setw(10) << x[i];
        for (int j = 0; j < n - i; j++) {
            cout << setw(10) << y[i][j];
        }
        cout << endl;
    }

    // Input interpolation point
    double xp;
    cout << "\nEnter value to interpolate: ";
    cin >> xp;

    double h = x[1] - x[0];
    double p = (xp - x[0]) / h;

    // Newton Forward Formula
    double result = y[0][0];
    double term = 1;

    for (int i = 1; i < n; i++) {
        term *= (p - (i - 1)) / i;
        result += term * y[0][i];
    }

    cout << "\nInterpolated value at x = " << xp << " is: " << result << endl;

    return 0;
}