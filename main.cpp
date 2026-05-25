#include <iostream>
#include"Graf.h"

using namespace std;

int menu() {
    int vnos;
    do {
        cout << "\nFloyd-Warshallov algoritem - izbira: \n";
        cout << "1) Preberi graf iz datoteke" << endl;
        cout << "2) Zagon algoritma" << endl;
        cout << "3) Izpis najkrajše poti med vozliščema s in g" << endl;
        cout << "4) Konec \n" << endl;
        cout << "Vaša izbira: ";
        cin >> vnos;
    } while (vnos < 1 || vnos > 4);
    return vnos;
}

int main() {
    int izbira;
    Graf graf;
    const string file = "C:/Users/nejcj/Desktop/FERI/1. letnik/2. semester/5. Osnove Algoritmov/2. Vaje/Vaja 5/vaja05/graf3.txt";

    do {
        izbira = menu();

        if(izbira == 1) {
            graf.beri(file);
        }
        else if(izbira == 2) {
            graf.floyd_warshall();
        }
        else if(izbira == 3) {
            int zacetek, konec;
            cout << "Vpisite indeks vozlisca s: ";
            cin >> zacetek;
            cout << "Vpisite indeks vozlisca g: ";
            cin >> konec;
            graf.izpisPoti(zacetek, konec);
            graf.dolzinaPoti(zacetek, konec);
        }
    } while(izbira != 4);

    return 0;
}