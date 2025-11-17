#include <iostream>
#include <vector>
#include <map>
#include <algorithm>
#include "MMethod.hpp"

using namespace std;

// в конструкторе можно поменять цепочки для чисел,
// у которых их несколько
MMethod::MMethod() {
    chains[5] = {2, 4, 5};
    chains[6] = {2, 4, 6};
    chains[7] = {2, 4, 6, 7};
    chains[9] = {2, 4, 8, 9};
}

// переводит число num из десятичной системы в систему счисления base
vector<int> MMethod::ten_to_base(int num, int base) {   
    if (base < 2)
        throw invalid_argument("Основание системы счисления должно быть больше 2!");
    if (num <= 0)
        throw invalid_argument("Число должно быть натуральным!");

    vector<int> result;
    while (num) {
        int digit = num % base;
        result.insert(result.begin(), digit);
        num /= base;
    }

    return result;
}

// возвращает цепочку для цифры digit в степени base
vector<int> MMethod::get_init_chain(int digit, int base) {
    if (digit < 1)
        throw invalid_argument("Ведущая цифра числа не может быть меньше 1!");
    if (base < 2)
        throw invalid_argument("Основание системы счисления должно быть больше 2!");

    if (digit == 1)
        return chains[base];

    vector<int> ic = chains[digit];
    int ld = chains[digit].back();

    for (int d : chains[base])
        ic.push_back(d * ld);

    return ic;
}

// возвращает количество операций, необходимых для возведения
// в степень degree, записанную в системе счисления base
int MMethod::get_operations(int degree, int base) {   
    if (degree <= 0)
        throw invalid_argument("Число должно быть натуральным!");
    if (base < 2)
        throw invalid_argument("Основание системы счисления должно быть больше 2!");

    vector<int> digits = ten_to_base(degree, base);
    int a = digits[0];

    int operations = chains[a].size() + chains[base].size() * (digits.size() - 1);
    vector<int> init_chain = get_init_chain(a, base);

    for (int i = 1; i < digits.size(); i++) {
        if (digits[i]) {
            if (digits[i] < 3)
                operations++;
            else {
                auto it = find(init_chain.begin(), init_chain.end(), digits[i]);

                if (it == init_chain.end())
                    operations += chains[digits[i]].size();
                else
                    operations++;
            }
        }
    }

    return operations;
}

// строит цепочку для степени degree в системе base
vector<int> MMethod::get_chain(int degree, int base) {
    if (degree <= 0)
        throw invalid_argument("Число должно быть натуральным!");
    if (base < 2)
        throw invalid_argument("Основание системы счисления должно быть больше 2!");

    vector<int> digits = ten_to_base(degree, base);
    vector<int> reference = get_init_chain(digits[0], base);
    vector<int> chain{reference.begin(), reference.end()};
    int result = chain.back();

    for (int i = 1; i < digits.size(); i++) {
        if (digits[i]) {
            if (digits[i] < 3)
                chain.push_back(result + digits[i]);
            else {
                auto it = find(reference.begin(), reference.end(), digits[i]);

                if (it != reference.end())
                    chain.push_back(result + digits[i]);
                else {
                    for (int d : chains[digits[i]])
                        chain.push_back(result + d);
                }
            }
            result = chain.back();
        }

        if (i != digits.size() - 1) {
            for (int d : chains[base])
                chain.push_back(result * d);
            result = chain.back();
        }
    }

    return chain;
}

/*int MMethod::get_operations_by_chain(int degree, int base) {
    vector<int> chain = get_chain(degree, base);
    return chain.size();
}*/

// для удобного вывода числового вектора в консоль/ файл
ostream &operator<<(ostream &stream, const vector<int> &v) {
    if (!v.empty()) {
        stream << 1 << ' ';
        for (int i = 0; i < v.size(); i++) {
            stream << v[i];
            if (i != v.size() - 1)
                stream << ' ';
        }
    }

    return stream;
}