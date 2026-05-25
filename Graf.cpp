#include "Graf.h"
#define INF 12345678
#define NIL (-1)

// 1) Preberi graf iz datoteke
void Graf::beri(const std::string &file) {
    std::ifstream datoteka(file);

    if(!datoteka) {
        // cerr -> izhodni tok, ki se uporablja za izpis napak
        std::cerr << "Error: Datoteke ni mogoče prebrati ali pa ne obstaja!" << std::endl;
        return;
    }

    datoteka >> stVozlisc;
    datoteka >> stPovezav;

    matrikaC = std::vector<std::vector<int>>(stVozlisc, std::vector<int>(stVozlisc, INF));

    // razdalja do samega sebe
    for(int i = 0; i < stVozlisc; ++i) {
        matrikaC[i][i] = 0;
    }

    // preberemo iz grafa in napolnimo matriko
    int x, y, z;
    while (datoteka >> x >> y >> z) {
        matrikaC[x - 1][y - 1] = z;
    }

    datoteka.close();
}

void Graf::floyd_warshall() {
    // Inicializacija matrik D (za razdalje) in Pi (za predhodnike)
    matrikaD = std::vector<std::vector<int>>(stVozlisc, std::vector<int>(stVozlisc, INF));
    matrikaPi = std::vector<std::vector<int>>(stVozlisc, std::vector<int>(stVozlisc, NIL));

    for(int i=0; i<stVozlisc; i++) {
        for(int j=0; j<stVozlisc; j++) {
            matrikaD[i][j] = matrikaC[i][j];
            // če ni diagonala in ni neskončna vrednost
            if(i != j && matrikaC[i][j] != INF) { // INT_MAX = ni povezave
                // i nastavi ko prednika
                matrikaPi[i][j] = i;
            }
            else {
                matrikaPi[i][j] = NIL; // INT_MIN = ni predhodnika
            }
        }
    }

    for(int k=0; k<stVozlisc; k++) {
        for(int i=0; i<stVozlisc; i++) {
            for(int j=0; j<stVozlisc; j++) {
                if(matrikaD[i][j] > (matrikaD[i][k] + matrikaD[k][j])) {
                    matrikaD[i][j] = matrikaD[i][k] + matrikaD[k][j];
                    matrikaPi[i][j] = matrikaPi[k][j];
                }
            }
        }
    }
}

void Graf::izpisPoti(int zacetek, int konec) {
    if(zacetek == konec) {
        std::cout << zacetek << " -> ";
    }
    else {
        if(matrikaPi[zacetek][konec] == NIL) {
            std::cout << "Med " << zacetek << " in " << konec << " ni poti." << std::endl;
        }
        else {
            izpisPoti(zacetek, matrikaPi[zacetek][konec]);
            std::cout << konec << " -> ";
        }
    }
}

void Graf::dolzinaPoti(int zacetek, int konec) {
    std::cout << ", dolzina poti: " << matrikaD[zacetek][konec] << std::endl;
}
