#include <iostream>
using namespace std;

// ------------------------------------------------------
// FUNCTION PERHITUNGAN BMR
// ------------------------------------------------------
float hitungBMR(float bb, float tb, int umur, int kelamin) {
    if (kelamin == 1) {  // Laki-laki
        return 10 * bb + 6.25 * tb - 5 * umur + 5;
    } else {             // Perempuan
        return 10 * bb + 6.25 * tb - 5 * umur - 161;
    }
}

// kategori BMI
string kategoriBMI(float bmi) {
    if (bmi < 18.5) return "Kurus";
    else if (bmi < 25) return "Normal";
    else if (bmi < 30) return "Overweight";
    else return "Obesitas";
}

// ------------------------------------------------------
// FUNCTION PERHITUNGAN KALORI + MAKRO
// ------------------------------------------------------
void hitungKalori(float bb, float tb, int umur, int kelamin, int kondisi,
                  float &bmi, float &bmr, float &mealKal,
                  float &karbo, float &protein, float &lemak) {

    // hitung BMI
    bmi = bb / ((tb / 100) * (tb / 100));

    // hitung BMR awal
    bmr = hitungBMR(bb, tb, umur, kelamin);

    // penyesuaian kondisi umur dan kehamilan/menyusui
    if (umur < 18) bmr += 200;
    if (umur > 60) bmr -= 150;
    if (kelamin == 2 && kondisi == 1) bmr += 300;  // hamil
    if (kelamin == 2 && kondisi == 2) bmr += 500;  // menyusui

    // penyesuaian defisit/surplus berdasarkan BMI
    string kat = kategoriBMI(bmi);
    if (kat == "Overweight") bmr -= 300;
    if (kat == "Obesitas")   bmr -= 500;
    if (kat == "Kurus")      bmr += 300;

    // per meal
    mealKal = bmr / 3;

    // makro
    karbo   = (bmr * 0.55) / 4;
    protein = (bmr * 0.20) / 4;
    lemak   = (bmr * 0.25) / 9;
}

// ------------------------------------------------------
// MENU MAKAN
// ------------------------------------------------------
void tampilMenu(float mealKalori) {
    float nasi = (mealKalori * 0.55) / 175 * 100;
    float ayam = (mealKalori * 0.20) / 165 * 100;
    float telur = (mealKalori * 0.20) / 155 * 100;
    float sayur = 30;
    float buah = (mealKalori * 0.10) / 52 * 100;
    float kentang = (mealKalori * 0.55) / 87 * 100;
    float daging = (mealKalori * 0.20) / 250 * 100;
    float tahu = (mealKalori * 0.15) / 78 * 100;
    float tempe = (mealKalori * 0.15) / 193 * 100;
    float alpukat = (mealKalori * 0.30) / 160 * 100;

    cout << "\nVARIASI MENU PER MEAL:\n";
    cout << "--------------------------------------------\n";
    cout << " Menu A (Standar Seimbang):\n";
    cout << " - Nasi            : " << nasi  << " g\n";
    cout << " - Ayam            : " << ayam  << " g\n";
    cout << " - Sayur           : " << sayur << " g\n";
    cout << " - Buah            : " << buah  << " g\n";
    cout << "--------------------------------------------\n";

        cout << " Menu B (Ayam + Telur):\n";
    cout << " - Nasi            : " << nasi  << " g\n";
    cout << " - Telur           : " << telur << " g\n";
    cout << " - Sayur           : " << sayur << " g\n";
    cout << " - Buah            : " << buah  << " g\n";
    cout << "---------------------------------------------\n";

    cout << " Menu C (Lebih Ringan / Diet):\n";
    cout << " - Kentang         : " << kentang << " g\n";
    cout << " - Ayam            : " << ayam    << " g\n";
    cout << " - Sayur           : " << sayur   << " g\n";
    cout << "---------------------------------------------\n";

    cout << " Menu D (Tinggi Protein):\n";
    cout << " - Oat (perkiraan) : " << nasi  << " g\n";
    cout << " - Dada Ayam       : " << ayam  << " g\n";
    cout << " - Telur           : " << telur << " g\n";
    cout << " - Sayur           : " << sayur << " g\n";
    cout << "---------------------------------------------\n";

    cout << " Menu E (Vegetarian):\n";
    cout << " - Nasi            : " << nasi  << " g\n";
    cout << " - Tahu            : " << tahu  << " g\n";
    cout << " - Tempe           : " << tempe << " g\n";
    cout << " - Sayur           : " << sayur << " g\n";
    cout << " - Buah            : " << buah  << " g\n";
    cout << "---------------------------------------------\n";

    cout << " Menu F (Bulking / Tinggi Kalori):\n";
    cout << " - Nasi            : " << nasi    << " g\n";
    cout << " - Daging Sapi     : " << daging  << " g\n";
    cout << " - Telur           : " << telur   << " g\n";
    cout << " - Sayur           : " << sayur   << " g\n";
    cout << " - Alpukat         : " << alpukat << " g\n";
    cout << "----------------------------------------------\n";
}

// ------------------------------------------------------
// MAIN PROGRAM
// ------------------------------------------------------
int main() {
    cout << "<<=======***SELAMAT DATANG DI APLIKASI HNC***=======>>"<<endl;
    cout << "                                                  "<<endl;
    int jumlah;
    cout << "Masukkan jumlah orang: ";
    cin >> jumlah;

    string nama;
    float bb, tb, bmi, bmr, mealKal, karbo, protein, lemak;
    int umur, kelamin, kondisi;

    for (int i = 0; i < jumlah; i++) {
        cout << "\n========== Input Data Orang ke-" << i + 1 << " ==========\n";
        cout << "Nama              : ";
        cin >> nama;
        cout << "Berat badan (kg)  : ";
        cin >> bb;
        cout << "Tinggi badan (cm) : ";
        cin >> tb;
        cout << "Umur              : ";
        cin >> umur;
        cout << "Kelamin (ketik 1 = Laki-laki)(ketik 2 =Perempuan): ";
        cin >> kelamin;



        if (kelamin == 2) {
            cout << "Status (0=Normal, 1=Hamil, 2=Menyusui): ";
            cin >> kondisi;
        } else kondisi = 0;

        //  PERHITUNGAN LEWAT FUNCTION
        hitungKalori(bb, tb, umur, kelamin, kondisi,
                     bmi, bmr, mealKal, karbo, protein, lemak);



        cout << "\n============= HASIL UNTUK " << nama << " =============\n";
        cout << "BMI                  : " << bmi << " (" << kategoriBMI(bmi) << ")\n";
        cout << "Kebutuhan Kalori     : " << bmr << " kkal/hari\n";
        cout << "Kalori per meal      : " << mealKal << " kkal\n";
        cout << "Karbohidrat          : " << karbo   << " g/hari\n";
        cout << "Protein              : " << protein << " g/hari\n";
        cout << "Lemak                : " << lemak   << " g/hari\n";

        tampilMenu(mealKal);
    }

    return 0;
}

