#include <iostream>
#include <cmath>
#include <iomanip>

using namespace std;

#define TOLERANCE 0.0001
#define MAX_ITER 100

// Fungsi yang akan dihitung akarnya
double f(double x) {
    return pow(x, 3) + 6*x - 85;
}

// Turunan dari fungsi
double f_prime(double x) {
    return 3*pow(x, 2) + 6;
}

// Metode Bagi Dua (Bisection Method)
void bisection(double a, double b) {
    double c, fa, fb, fc;
    fa = f(a);
    fb = f(b);
    if (fa * fb > 0) {
        cout << "Interval tidak valid, tidak mengurung akar.\n";
        return;
    }
    
    cout << "Metode Bagi Dua (Bisection)\n";
    cout << "Iterasi \t| a\t| b\t| c\t| f(a)\t| f(b)\t| f(c)\t|\t Error\n";
    cout << "---------------------------------------------------------------\n";
    for (int n = 1; n <= MAX_ITER; n++) {
        c = (a + b) / 2;
        fc = f(c);
        cout << setw(7) << n << " \t| " << setw(6) << a << " \t| " << setw(6) << b << " \t| " << setw(6) << c << " \t| " << setw(6) << fa << " \t| " << setw(6) << fb << " \t| " << setw(6) << fc;
        
        if (fabs(fc) < TOLERANCE) {
            cout << " | Root found\n";
            break;
        }
        if (fa * fc < 0) {
            b = c;
            fb = fc;
        } else {
            a = c;
            fa = fc;
        }
        cout << " | " << fabs(b - a) / 2 << endl;
    }
}

// Metode Regula Falsi (False Position Method)
void regula_falsi(double a, double b) {
    double c, fa, fb, fc;
    fa = f(a);
    fb = f(b);
    if (fa * fb > 0) {
        cout << "Interval tidak valid, tidak mengurung akar.\n";
        return;
    }
    
    cout << "\nMetode Regula Falsi\n";
    cout << "Iterasi | a      | b      | c      | f(a)    | f(b)    | f(c)    | Error\n";
    cout << "---------------------------------------------------------------\n";
    for (int n = 1; n <= MAX_ITER; n++) {
        c = b - fb * (b - a) / (fb - fa);
        fc = f(c);
        cout << setw(7) << n << " | " << setw(6) << a << " | " << setw(6) << b << " | " << setw(6) << c << " | " << setw(6) << fa << " | " << setw(6) << fb << " | " << setw(6) << fc;
        
        if (fabs(fc) < TOLERANCE) {
            cout << " | Root found\n";
            break;
        }
        if (fa * fc < 0) {
            b = c;
            fb = fc;
        } else {
            a = c;
            fa = fc;
        }
        cout << " | " << fabs(b - a) << endl;
    }
}

// Metode Newton-Raphson
void newton_raphson(double x0) {
    double x1, fx, fpx;
    
    cout << "\nMetode Newton-Raphson\n";
    cout << "Iterasi | x_n    | f(x_n)  | f'(x_n) | f(x_n)/f'(x_n) | Error\n";
    cout << "------------------------------------------------------------------\n";
    for (int n = 0; n < MAX_ITER; n++) {
        fx = f(x0);
        fpx = f_prime(x0);
        x1 = x0 - fx / fpx;
        
        cout << setw(7) << n + 1 << " | " << setw(6) << x0 << " | " << setw(6) << fx << " | " << setw(6) << fpx << " | " << setw(6) << fx / fpx;
        
        if (fabs(fx) < TOLERANCE || fabs(x1 - x0) < TOLERANCE) {
            cout << " | Root found\n";
            break;
        }
        cout << " | " << fabs(x1 - x0) << endl;
        x0 = x1;
    }
}

int main() {
    cout << "Nama: Rendi Pratama\n";
    cout << "Stambuk: 13020240184\n\n";
    
    double a = 3.9, b = 4.0;
    double x0 = 4.0; // initial guess for Newton-Raphson

    // Calling the methods
    bisection(a, b);
    regula_falsi(a, b);
    newton_raphson(x0);
    
    return 0;
}
