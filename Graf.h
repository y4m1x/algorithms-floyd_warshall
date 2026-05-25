#ifndef GRAF_H
#define GRAF_H

#include <iostream>
#include <vector>
#include <string>
#include <fstream>

class Graf {
private:
    int stVozlisc, stPovezav;

    std::vector<std::vector<int>> matrikaC;
    std::vector<std::vector<int>> matrikaD;
    std::vector<std::vector<int>> matrikaPi;

public:
    void beri(const std::string &file);
    void floyd_warshall();
    void izpisPoti(int zacetek, int konec);
    void dolzinaPoti(int zacetek, int konec);
};

#endif //GRAF_H
