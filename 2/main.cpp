#include <iostream>

using namespace std;

int main() {
    double a = 0.0;
    double b = 0.0;

    cout << "Enter coefficients a and b for equation ax + b = 0: ";
    cin >> a >> b;

    cout << "Equation: ";

    // Виправлення: випадок a == 0 треба обробляти окремо,
    // тому що тоді не можна ділити на a.
    if (a == 0) {
        cout << b << " = 0" << '\n';

        // Виправлення: якщо одночасно a == 0 і b == 0,
        // то рівняння має нескінченно багато розв'язків.
        if (b == 0) {
            cout << "The equation has infinitely many solutions." << '\n';
        } else {
            // Виправлення: якщо a == 0 і b != 0,
            // то рівняння не має розв'язків.
            cout << "The equation has no solutions." << '\n';
        }
    } else {
        // Виправлення: саме рівняння виводиться окремо і зрозуміло,
        // а не одним заплутаним рядком.
        cout << a << "x ";

        if (b >= 0) {
            cout << "+ " << b;
        } else {
            cout << "- " << -b;
        }

        cout << " = 0" << '\n';

        // Виправлення: x обчислюється тільки тоді, коли a != 0.
        double x = -b / a;
        cout << "The equation has one solution: x = " << x << '\n';
    }

    return 0;
}
