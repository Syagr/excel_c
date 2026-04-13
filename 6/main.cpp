#include <iostream>
#include <iomanip>

using namespace std;

int main() {
    const double S_km = 50.0 / 1000.0;
    const int N_T = 31;
    const int K = 1;
    const double T_norm_min = 35.0;

    double V_T_values[] = {3.5, 4.0, 4.5};
    double D_M_values[] = {20.0, 25.0, 30.0};
    const int arraySize = 3;

    int choice = 0;
    double V_T = 0.0;
    double D_M_m = 0.0;

    cout << "Variant 6. Pereprava tankiv pid vodoiu." << '\n';
    cout << "Formula: T = (S + (N_T - 1) * D_M) / (V_T * K)" << '\n';
    cout << "S = 50 m, N_T = 31, K = 1, norma = 35 khv" << '\n' << '\n';

    cout << "Obchyslennia danykh:" << '\n';
    cout << "1 - obraty hotovyi masyv" << '\n';
    cout << "2 - vvesty dani z klaviatury" << '\n';
    cout << "Vash vybir: ";
    cin >> choice;

    if (choice == 1) {
        cout << '\n' << "Dostupni varianty:" << '\n';

        for (int i = 0; i < arraySize; i++) {
            cout << i + 1 << " - V_T = " << V_T_values[i]
                 << " km/h, D_M = " << D_M_values[i] << " m" << '\n';
        }

        int index = 0;
        do {
            cout << "Oberit nomer variantu: ";
            cin >> index;

            if (index < 1 || index > arraySize) {
                cout << "Pomylka. Oberit variant vid 1 do " << arraySize << "." << '\n';
            }
        } while (index < 1 || index > arraySize);

        V_T = V_T_values[index - 1];
        D_M_m = D_M_values[index - 1];
    } else if (choice == 2) {
        do {
            cout << "Vvedit shvydkist pid vodoiu V_T (km/h): ";
            cin >> V_T;
            cout << "Vvedit dystantsiiu mizh tankamy D_M (m): ";
            cin >> D_M_m;

            if (V_T <= 0 || D_M_m <= 0) {
                cout << "Pomylka. Znachenia povynni buty bilshi za nul." << '\n';
            }
        } while (V_T <= 0 || D_M_m <= 0);
    } else {
        cout << "Nepravylnyi vybir." << '\n';
        return 1;
    }

    // Переведення дистанції між танками з метрів у кілометри.
    double D_M_km = D_M_m / 1000.0;

    // Обчислення часу переправи за формулою варіанта 6.
    double T_h = (S_km + (N_T - 1) * D_M_km) / (V_T * K);
    double T_min = T_h * 60.0;

    cout << '\n' << "Vidpovid:" << '\n';
    cout << "T = (0.05 + (31 - 1) * " << fixed << setprecision(3) << D_M_km
         << ") / (" << setprecision(2) << V_T << " * 1)" << '\n';
    cout << "T = " << setprecision(2) << T_h << " hod = "
         << setprecision(1) << T_min << " khv" << '\n';

    if (T_min <= T_norm_min) {
        cout << "Pereprava vidpovidaie normi (<= 35 khv)." << '\n';
    } else {
        cout << "Pereprava ne vidpovidaie normi (> 35 khv)." << '\n';
    }

    return 0;
}
