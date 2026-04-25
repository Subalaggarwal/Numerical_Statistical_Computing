#include <iostream>
#include <cmath>
#include <iomanip>

// Define the function 
double f(double x)
{
    return x * x * x - x - 2;
}

void findInterval(double &a, double &b, double h = 0.5)
{
    double x = 0;
    double fx = f(x);

    
    int direction = (fx < 0) ? 1 : -1;

    
    while (true)
    {
        double xNext = x + direction * h;
        double fxNext = f(xNext);

        if (fx * fxNext < 0)
        {
            
            a = x;
            b = xNext;
            return;
        }

        x = xNext;
        fx = fxNext;

        
        if (fabs(x) > 1000)
        {
            a = -10;
            b = 10;
            return;
        }
    }
}

int main()
{
    double a, b, c, tol;
    int maxIter, iter = 0;

    std::cout << "=== Bisection Method ===" << std::endl;
    std::cout << "Function: f(x) = x^3 - x - 2" << std::endl
              << std::endl;


    findInterval(a, b);

    std::cout << "Auto-computed interval: [" << a << ", " << b << "]" << std::endl;

    
    if (f(a) * f(b) >= 0)
    {
        std::cout << "Error: Could not find interval with sign change." << std::endl;
        return 1;
    }


    
    std::cout << "Enter tolerance: ";
    std::cin >> tol;
    std::cout << "Enter maximum iterations: ";
    std::cin >> maxIter;

    std::cout << std::fixed << std::setprecision(6);
    std::cout << "\nIter\t    a\t\t    b\t\t    c\t\t    f(c)" << std::endl;
    std::cout << std::string(70, '-') << std::endl;

    
    c = a;
    while (iter < maxIter)
    {
        c = (a + b) / 2;

        std::cout << iter + 1 << "\t" << a << "\t" << b << "\t" << c << "\t" << f(c) << std::endl;

        if (fabs(f(c)) < tol || (b - a) / 2 < tol)
        {
            break;
        }

        if (f(c) * f(a) < 0)
        {
            b = c;
        }
        else
        {
            a = c;
        }

        iter++;
    }

    std::cout << std::string(70, '-') << std::endl;
    std::cout << "\nRoot found: x = " << c << std::endl;
    std::cout << "Function value at root: f(x) = " << f(c) << std::endl;
    std::cout << "Iterations: " << iter + 1 << std::endl;

    return 0;
}