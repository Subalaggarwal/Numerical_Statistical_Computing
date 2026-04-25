#include <iostream>
#include <cmath>
#include <iomanip>

using namespace std;

// Define the function 
double f(double x) {
    return x * x * x - x - 1; 
}

int main() {
    double a, b, c, fa, fb, fc;
    double tolerance;
    cout << "Enter tolerance: ";
    cin >> tolerance;
    int maxIterations = 100;
    int iteration = 0;

    a = 0;
    fa = f(a);
    b = 1;
    while (true) {
        fb = f(b);
        if (fa * fb < 0) break;
        b += 1;
    }

    cout << fixed << setprecision(6);
    cout << "Iteration\t a\t\t b\t\t c\t\t f(c)" << endl;

    while (iteration < maxIterations) {
        c = (a * fb - b * fa) / (fb - fa);
        fc = f(c);

        cout << iteration + 1 << "\t\t" << a << "\t\t" << b << "\t\t" << c << "\t\t" << fc << endl;

        if (fabs(fc) < tolerance) {
            cout << "Root found: " << c << endl;
            return 0;
        }

        if (fa * fc < 0) {
            b = c;
            fb = fc;
        } else {
            a = c;
            fa = fc;
        }

        iteration++;
    }

    cout << "Maximum iterations reached. Approximate root: " << c << endl;
    return 0;
}