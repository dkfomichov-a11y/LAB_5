#include <iostream>
#include <iomanip>
#include <cmath>
#include <limits>

using namespace std;

// Безпечне зчитування цілого числа в заданому діапазоні [minVal, maxVal]
int inputInt(const string& prompt, int minVal, int maxVal){
    int value;
    while (true) {
        cout << prompt;
        // Перевіряємо коректність вводу та попадання в допустимі межі
        if (cin >> value && value >= minVal && value <= maxVal) {
            return value;
        }
        cout << "Invalid input! Please enter an integer from " << minVal << " to " << maxVal << ".\n";
        // Скидаємо стан помилки потоку та відкидаємо некоректні символи до кінця рядка
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}
// Безпечне зчитування дійсного числа в заданому діапазоні [minVal, maxVal]
double inputDouble(const string& prompt, double minVal, double maxVal){
    double value;
    while (true) {
        cout << prompt;
        if (cin >> value && value >= minVal && value <= maxVal) {
            return value;
        }
        cout << "Invalid input! Please enter a number from " << minVal << " to " << maxVal << ".\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

// Завдання 1 (варіант 8): перевірка належності заданих точок виділеній геометричній області
void task1() {
    cout << "\n--- TASK 1 (Variant 8: Yellow Area) ---\n";
    
    double a = inputDouble("Enter the side of the square a (a > 0): ", 1e-9, 1e9);
    int n = inputInt("Enter the number of points n (1..1000): ", 1, 1000);

    int count = 0;          // Лічильник точок, що потрапили в область
    double r = a / 2.0;     // Характерний радіус / півсторона квадрата

    for (int i = 1; i <= n; i++) {
        cout << "\nPoint #" << i << ":\n";
        double x = inputDouble("  x = ", -1e6, 1e6);
        double y = inputDouble("  y = ", -1e6, 1e6);

        // Перевірка умови належності точки (x, y) одній із підобластей
        if ((x >= 0 && y >= 0 && y <= r - x) || 
            (x <= 0 && y >= 0 && y <= r + x) || 
            (x >= -r && x <= r && y <= sqrt(r * r - x * x))) {
            cout << "  -> The point is INSIDE the area.\n";
            count++;
        } else {
            cout << "  -> The point is OUTSIDE the area.\n";
        }
    }

    cout << "\nTotal points inside the specified area: " << count << " out of " << n << "\n";
}

// Завдання 2 (варіант 2): обчислення добутку послідовності
void task2() {
    cout << "\n--- TASK 2 (Variant 2: Product Calculation) ---\n";

    int n = inputInt("Enter a natural number n (1..100): ", 1, 100);
    double x;

    // Перевірка, щоб x не дорівнював жодному з чисел 1, 3, 5, ..., (2n-1)
    while (true) {
        x = inputDouble("Enter a real number x: ", -1e6, 1e6);
        bool divByZero = false;
        for (int k = 1; k <= n; k++) {
            double denom = x - (2.0 * k - 1.0);
            // Порівняння з урахуванням похибки чисел з рухомою комою
            if (fabs(denom) < 1e-12) {
                divByZero = true;
                break;
            }
        }
        if (!divByZero) break;
        cout << "Error: Division by zero occurs for this x (x should not be odd from 1 to " << 2 * n - 1 << ").\n";
    }

    double product = 1.0; 
    cout << fixed << setprecision(6);

    for (int k = 1; k <= n; k++) {
        double term = (x - 2.0 * k) / (x - (2.0 * k - 1.0));
        product *= term; 
        // Виводимо кожен третій елемент послідовності
        if (k % 3 == 0) {
            cout << "Element #" << k << " = " << term << "\n";
        }
    }

    cout << "Final product: " << product << "\n";
}

// Завдання 3 (варіант 10): дослідження збіжності ряду sum (n! - 3^n) / n^n
void task3() {
    cout << "\n--- TASK 3 (Variant 10: Series Convergence Study) ---\n";
    cout << "Series: sum (n! - 3^n) / n^n from n = 1 to infinity.\n";

    double e = inputDouble("Enter a small value e (e.g., 1e-15): ", 1e-20, 1e-2);
    double g = inputDouble("Enter a large value g (e.g., 1e5): ", 1e2, 1e20);

    int n = 1;              // Поточний індекс члена ряду
    double sum = 0.0;       // Накопичена сума ряду
    double u_n = 0.0;       // Поточний член ряду u_n
    bool isConvergent = false;

    cout << fixed << setprecision(15);
    cout << "\nStep n |        Element u_n        |      Cumulative Sum\n";
    cout << "-------------------------------------------------------------------\n";

    do {
        // Обчислюємо n!/n^n та 3^n/n^n поетапно, щоб уникнути переповнення при великих n! або 3^n
        double factOverPow = 1.0;
        double threeOverPow = 1.0;

        for (int i = 1; i <= n; i++) {
            factOverPow *= static_cast<double>(i) / n;
            threeOverPow *= 3.0 / n;
        }

        u_n = factOverPow - threeOverPow; // Значення загального члена ряду
        sum += u_n;                       // Оновлення накопиченої суми                    

        cout << setw(5) << n << " | " << setw(25) << u_n << " | " << setw(25) << sum << "\n";
        
        // Критерій зупинки за досягненням заданої малості |u_n| < e
        if (fabs(u_n) < e) {
            isConvergent = true;
            break;
        }

        // Критерій зупинки за перевищенням заданого значення |u_n| > g
        if (fabs(u_n) > g) {
            break;
        }

        n++;
    } while (true);

    if (isConvergent) {
        cout << "\nThe series converges with the last term |u_n| < e.\n";
    } else {
        cout << "\nThe series diverges with the last term |u_n| > g.\n";
    }
}

// Головне меню вибору завдання
int main() {
    cout << "==============MAIN MENU==============\n";
    cout << "1. Task 1: Yellow Area (Variant 8)\n";
    cout << "2. Task 2: Product Calculation (Variant 2)\n";
    cout << "3. Task 3: Series Convergence Study (Variant 10)\n";
    cout << "4. Exit\n";
    switch (inputInt("Choose a task to run (1-4): ", 1, 4)) {
        case 1:
            task1();
            break;
        case 2:
            task2();
            break;
        case 3:
            task3();
            break;
        case 4:
            cout << "Exiting program.\n";
            return 0;
    }

    cout << "\nProgram completed.\n";
    return 0;
}