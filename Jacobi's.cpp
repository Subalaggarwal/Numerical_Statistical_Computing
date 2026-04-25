#include <iostream>
#include <cmath>
#include <iomanip>
using namespace std;

int main() {
    int n;
    cout << "Enter number of variables (n): ";
    cin >> n;

    double a[n][n], b[n];
    double x[n], x_new[n];

    // Input matrix A
    cout << "Enter coefficient matrix (A):\n";
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            cin >> a[i][j];
        }
    }

    // Input vector b
    cout << "Enter constant vector (b):\n";
    for (int i = 0; i < n; i++) {
        cin >> b[i];
    }

    // Initial guess = 0
    for (int i = 0; i < n; i++) {
        x[i] = 0;
    }

    double tol = 1e-6;
    int max_iter = 100;

    cout << "\nInitial guess: all zeros\n";
    cout << "\nIterations:\n";

    for (int iter = 1; iter <= max_iter; iter++) {

        for (int i = 0; i < n; i++) {
            double sum = b[i];

            for (int j = 0; j < n; j++) {
                if (j != i)
                    sum -= a[i][j] * x[j];
            }

            if (a[i][i] == 0) {
                cout << "Zero diagonal element. Method fails.\n";
                return 0;
            }

            x_new[i] = sum / a[i][i];
        }

        // Print iteration
        cout << "Iter " << iter << ": ";
        for (int i = 0; i < n; i++) {
            cout << setw(12) << x_new[i] << " ";
        }
        cout << endl;

        // Check convergence
        double error = 0;
        for (int i = 0; i < n; i++) {
            error = max(error, fabs(x_new[i] - x[i]));
        }

        if (error < tol) {
            cout << "\nConverged solution:\n";
            for (int i = 0; i < n; i++) {
                cout << "x" << i + 1 << " = " << x_new[i] << endl;
            }
            return 0;
        }

        // Update
        for (int i = 0; i < n; i++) {
            x[i] = x_new[i];
        }
    }

    cout << "\nDid not converge within max iterations.\n";
    return 0;
}