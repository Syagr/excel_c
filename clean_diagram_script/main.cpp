#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <string>

using namespace std;

struct InputData {
    double wRequired;
    double v1;
    double kRn;
    double v2;
    double kTp;
    double bTtp;
    double bSp;
    double cZvoTtp;
    double cMoyTtp;
    double cBTtp;
};

struct Result {
    double kEfn;
    double cPozTtp;
    double wi;
    bool meetsRequirements;
};

double readPositiveNumber(const string& prompt) {
    double value = 0.0;

    while (true) {
        cout << prompt;
        cin >> value;

        if (cin && value > 0.0) {
            return value;
        }

        cout << "Pomylka: vvedit dodatne chyslo.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

InputData readInputData() {
    InputData data{};

    cout << "=== Otsinka efektyvnosti za blok-shemoiu ===\n\n";
    cout << "Vymoga: W = {K_efn, C_poz_ttp} >= W*\n";
    data.wRequired = readPositiveNumber("Vvedit W* (minimalne potribne znachennia): ");

    cout << "\nRozrakhunok K_efn = V1 * K_rn + V2 * K_tp\n";
    data.v1 = readPositiveNumber("V1: ");
    data.kRn = readPositiveNumber("K_rn: ");
    data.v2 = readPositiveNumber("V2: ");
    data.kTp = readPositiveNumber("K_tp: ");

    cout << "\nRozrakhunok C_poz_ttp = B_ttp * B_sp * C_zvo_ttp + (C_moy_ttp + C_b_ttp)\n";
    data.bTtp = readPositiveNumber("B_ttp: ");
    data.bSp = readPositiveNumber("B_sp: ");
    data.cZvoTtp = readPositiveNumber("C_zvo_ttp: ");
    data.cMoyTtp = readPositiveNumber("C_moy_ttp: ");
    data.cBTtp = readPositiveNumber("C_b_ttp: ");

    return data;
}

double calculateKEfn(const InputData& data) {
    return data.v1 * data.kRn + data.v2 * data.kTp;
}

double calculateCPozTtp(const InputData& data) {
    return data.bTtp * data.bSp * data.cZvoTtp + (data.cMoyTtp + data.cBTtp);
}

Result evaluateEfficiency(const InputData& data) {
    Result result{};

    result.kEfn = calculateKEfn(data);
    result.cPozTtp = calculateCPozTtp(data);
    result.wi = (result.kEfn + result.cPozTtp) / data.wRequired;
    result.meetsRequirements = result.wi >= 1.0;

    return result;
}

void printResult(const Result& result) {
    cout << fixed << setprecision(3);
    cout << "\n=== Rezultat ===\n";
    cout << "K_efn      = " << result.kEfn << '\n';
    cout << "C_poz_ttp  = " << result.cPozTtp << '\n';
    cout << "Wi         = " << result.wi << '\n';

    if (result.meetsRequirements) {
        cout << "\nTak: Wi >= 1\n";
        cout << "VNP vidpovidae vymogam.\n";
        cout << "Diia: druk ta arkhivatsiia, analiz i vrakhuvannia dosvidu.\n";
    } else {
        cout << "\nNi: Wi < 1\n";
        cout << "VNP ne vidpovidae vymogam.\n";
        cout << "Diia: druk ta arkhivatsiia, analiz i propozytsii shchodo udoskonalennia.\n";
    }
}

void saveArchive(const InputData& data, const Result& result) {
    ofstream file("archive_result.txt", ios::app);

    if (!file) {
        cout << "\nNe vdalosia zapysaty archive_result.txt\n";
        return;
    }

    file << fixed << setprecision(3);
    file << "=== Otsinka efektyvnosti ===\n";
    file << "W*=" << data.wRequired << '\n';
    file << "K_efn=" << result.kEfn << '\n';
    file << "C_poz_ttp=" << result.cPozTtp << '\n';
    file << "Wi=" << result.wi << '\n';
    file << "Vysnovok="
         << (result.meetsRequirements ? "VNP vidpovidae vymogam" : "Potribne udoskonalennia")
         << "\n\n";

    cout << "\nRezultat zberezheno v archive_result.txt\n";
}

int main() {
    InputData data = readInputData();
    Result result = evaluateEfficiency(data);

    printResult(result);
    saveArchive(data, result);

    cout << "\nKINEC\n";
    return 0;
}
