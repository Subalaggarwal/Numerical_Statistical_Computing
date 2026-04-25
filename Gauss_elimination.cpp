#include <iostream>
#include <iomanip>
using namespace std;

int main() {
    int m, n;

    cout << "Enter number of equations: ";
    cin >> m;

    cout << "Enter number of variables: ";
    cin >> n;

    double a[m][n+1]; // augmented matrix

    // Input
    cout << "Enter augmented matrix (" << m << " x " << n+1 << "):\n";
    for (int i = 0; i < m; i++) {
        for (int j = 0; j <= n; j++) {
            cin >> a[i][j];
        }
    }

    cout << "\nInitial Matrix:\n";
    for (int i = 0; i < m; i++) {
        for (int j = 0; j <= n; j++)
            cout << setw(10) << a[i][j] << " ";
        cout << endl;
    }

    int min_dim = (m < n) ? m : n;

    // Forward Elimination
    for (int k = 0; k < min_dim - 1; k++) {
        cout << "\nStep " << k + 1 << ":\n";

        if (a[k][k] == 0) {
            cout << "Zero pivot encountered, skipping (no pivoting implemented).\n";
            continue;
        }

        for (int i = k + 1; i < m; i++) {
            double factor = a[i][k] / a[k][k];

            for (int j = k; j <= n; j++) {
                a[i][j] -= factor * a[k][j];
            }
        }

        // Print matrix
        cout << "Matrix after elimination:\n";
        for (int i = 0; i < m; i++) {
            for (int j = 0; j <= n; j++)
                cout << setw(10) << a[i][j] << " ";
            cout << endl;
        }
    }

    // Back Substitution (only if square system)
    if (m == n) {
        double x[n];

        for (int i = n - 1; i >= 0; i--) {
            x[i] = a[i][n];

            for (int j = i + 1; j < n; j++) {
                x[i] -= a[i][j] * x[j];
            }

            if (a[i][i] == 0) {
                cout << "\nDivision by zero — system may not have unique solution.\n";
                return 0;
            }

            x[i] /= a[i][i];
        }

        cout << "\nSolution:\n";
        for (int i = 0; i < n; i++) {
            cout << "x" << i + 1 << " = " << x[i] << endl;
        }
    } else {
        cout << "\nSystem is not square (m != n), so unique solution via back substitution is not guaranteed.\n";
    }

    return 0;
}