#include <iostream>
#include <fstream>

#include "MMethod.hpp"

using namespace std;

// количество операций для степеней от low до high
// включительно при m от 2 до 9
void export_operations(int low, int high) {
    fstream fout;
    fout.open("operations.csv", ios::out);

    fout << "Degree,2,3,4,5,6,7,8,9" << endl;

    MMethod m;
    for (int i = low; i <= high; i++) {
        cout << i << endl;
        fout << i << ',';

        for (int j = 2; j <= 9; j++) {
            int operations = m.get_operations(i, j);
            fout << operations;
            if (j != 9)
                fout << ',';
        }
        fout << endl;

        if (i % 1000 == 0)
            fout.flush();
    }

    fout.close();
}

// минимальное количество операций для степеней от low до high
// включительно и m, при котором оно достигается
void export_mins(int low, int high) {
    fstream fout;
    fout.open("mins.csv", ios::out);

    fout << "Degree,Min,Base" << endl;

    MMethod m;
    for (int i = low; i <= high; i++) {
        cout << i << endl;
        fout << i << ',';

        int min = m.get_operations(i, 2);
        int base = 2;
        for (int j = 3; j <= 9; j++) {
            int operations = m.get_operations(i, j);
            if (operations < min) {
                min = operations;
                base = j;
            }
        }
        fout << min << ',' << base << endl;

        if (i % 1000 == 0)
            fout.flush();
    }

    fout.close();
}

// цепочки для степений от low до high
// включительно при m от 2 до 9
void export_chains(int low, int high) {
    fstream fout;
    fout.open("chains.csv", ios::out);

    fout << "Degree,2,3,4,5,6,7,8,9" << endl;

    MMethod m;
    for (int i = low; i <= high; i++) {
        cout << i << endl;
        fout << i << ',';

        for (int j = 2; j <= 9; j++) {
            vector<int> chain = m.get_chain(i, j);
            fout << chain;
            if (j != 9)
                fout << ',';
        }
        fout << endl;

        if (i % 1000 == 0)
            fout.flush();
    }

    fout.close();
}