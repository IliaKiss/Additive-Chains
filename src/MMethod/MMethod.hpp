#pragma once
#include <vector>
#include <map>

using namespace std;

class MMethod
{
private:
    map<int, vector<int>> chains = {{1, {}}, {2, {2}}, {3, {2, 3}}, {4, {2, 4}}, {8, {2, 4, 8}}};
    map<int, vector<vector<int>>> variants = {{5, {{2, 3, 5}, {2, 4, 5}}}, {6, {{2, 3, 6}, {2, 4, 6}}}, {7, {{2, 3, 5, 7}, {2, 4, 5, 7}, {2, 3, 6, 7}, {2, 4, 6, 7}}}, {9, {{2, 4, 5, 9}, {2, 3, 6, 9}, {2, 4, 8, 9}}}};

public:
    MMethod();

    // конструктор
    MMethod(vector<int> seed);

    // переводит число num из десятичной системы в систему счисления base
    static vector<int> ten_to_base(int num, int base);

    // возвращает цепочку для цифры digit в степени base
    vector<int> get_init_chain(int digit, int base);

    // возвращает количество операций, необходимых для возведения
    // в степень degree, записанную в системе счисления base
    int get_operations(int degree, int base);

    // строит цепочку для степени degree в системе base
    vector<int> get_chain(int degree, int base);

    //int get_operations_by_chain(int degree, int base);
};

// для удобного вывода числового вектора в консоль/ файл
ostream &operator<<(ostream &stream, const vector<int> &v);