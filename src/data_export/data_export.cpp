#include <iostream>
#include <fstream>
//#include <limits>
#include <string>

#include "MMethod.hpp"

using namespace std;

/*std::fstream& GotoLine(std::fstream& file, unsigned int num){
    file.seekg(std::ios::beg);
    for(int i=0; i < num - 1; ++i){
        file.ignore(std::numeric_limits<std::streamsize>::max(),'\n');
    }
    return file;
}*/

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

vector<vector<int>> get_seeds() {
    vector<vector<int>> seeds;
    for (int v5 : {0, 1}) {
        for (int v6 : {0, 1}) {
            for (int v7 : {0, 1, 2, 3}) {
                for (int v9 : {0, 1, 2}) {
                    vector<int> seed = {v5, v6, v7, v9};
                    seeds.push_back(seed);
                }
            }
        }
    }

    return seeds;
}

void seed_check(int low, int high, int low_base, int high_base) {
    vector<vector<int>> seeds = get_seeds();

    for (int j = low_base; j <= high_base; j++) {
        if (j == 8)
            continue;

        fstream fout;
        string filename = "base" + to_string(j) + "seeds.csv";
        fout.open(filename, ios::out);

        fout << "Degree,Min seed,Min seed operations";
        fout << endl;

        for (int i = low; i <= high; i++) {
            cout << i << endl;
            fout << i << ',';

            vector<int> min_seed = seeds[0];
            int min_seed_operations = MMethod(min_seed).get_operations(i, j);

            for (int k = 1; k < seeds.size(); k++) {
                MMethod m(seeds[k]);

                int seed_operations = m.get_operations(i, j);
                if (seed_operations < min_seed_operations) {
                    min_seed = seeds[k];
                    min_seed_operations = seed_operations;
                }
            }
            fout << min_seed << ',' << min_seed_operations << endl;

            if (i % 1000 == 0)
                fout.flush();
        }

        fout.close();
    }
}