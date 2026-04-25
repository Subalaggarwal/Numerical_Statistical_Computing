#include <iostream>
#include <cmath>
using namespace std;

// Define function
double f(double x) {
    return x*x*x - x - 2;
}

double df(double x) {
    return 3*x*x - 1;
}

int main() {
    double tol = 1e-6;
    int max_iter = 100;

    double a = 0, b = 0;
    bool found = false;

    for (int i = 0; i < 100; i++) {
        double f1 = f(i);
        double f2 = f(i + 1);

        if (f1 < 0 && f2 > 0) {
            a = i;
            b = i + 1;
            found = true;
            break;
        }
    }

    if (!found) {
        cout << "No suitable interval found!" << endl;
        return 0;
    }

    cout << "Interval found: [" << a << ", " << b << "]\n";

    double x0 = (a + b) / 2.0;
    double x1;

    cout << "\nIterations:\n";
    cout << "Iter\t x0\t\t f(x0)\t\t x1\n";

    for (int i = 1; i <= max_iter; i++) {
        double fx = f(x0);
        double dfx = df(x0);

        if (dfx == 0) {
            cout << "Derivative zero. Method fails.\n";
            return 0;
        }

        x1 = x0 - fx / dfx;

        cout << i << "\t" << x0 << "\t" << fx << "\t" << x1 << endl;

        if (fabs(x1 - x0) < tol) {
            cout << "\nRoot converged to: " << x1 << endl;
            return 0;
        }

        x0 = x1;
    }

    cout << "\nDid not converge.\n";
    return 0;
}