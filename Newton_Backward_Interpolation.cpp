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

    // Construct backward difference table
    for (int j = 1; j < n; j++) {
        for (int i = n - 1; i >= j; i--) {
            y[i][j] = y[i][j-1] - y[i-1][j-1];
        }
    }

    // Print backward difference table
    cout << "\nBackward Difference Table:\n";
    for (int i = 0; i < n; i++) {
        cout << setw(10) << x[i];
        for (int j = 0; j <= i; j++) {
            cout << setw(10) << y[i][j];
        }
        cout << endl;
    }

    // Input interpolation point
    double xp;
    cout << "\nEnter value to interpolate: ";
    cin >> xp;

    double h = x[1] - x[0];
    double p = (xp - x[n-1]) / h;

    // Newton Backward Formula
    double result = y[n-1][0];
    double term = 1;

    for (int i = 1; i < n; i++) {
        term *= (p + (i - 1)) / i;
        result += term * y[n-1][i];
    }

    cout << "\nInterpolated value at x = " << xp << " is: " << result << endl;

    return 0;
}