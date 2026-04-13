#include <iostream>

using namespace std;

int main() {
    double S_pk = 0.0; 
    double K_pk = 0.0; 
    double S_nk = 0.0; 
    double K_nk = 0.0; 
    double S = 0.0;

    cout << "Obchyslennia ploshchi nepravilnoi fihury metodom paletky." << '\n';
    cout << "Vvedit kilkist povnykh kvadrativ (Spk): ";
    cin >> S_pk;

    cout << "Vvedit ploshchu odnoho povnoho kvadrata (Kpk): ";
    cin >> K_pk;

    cout << "Vvedit kilkist nepovnykh kvadrativ (Snk): ";
    cin >> S_nk;

    cout << "Vvedit ploshchu odnoho nepovnoho kvadrata (Knk): ";
    cin >> K_nk;

    // Формула для обчислення площі неправильної фігури:
    // S = (Sпк * Кпк) + (Sнк * Кнк) / 2
    S = (S_pk * K_pk) + (S_nk * K_nk) / 2.0;

    cout << "Ploshcha nepravilnoi fihury dorivniuie: " << S << '\n';

    return 0;
}
