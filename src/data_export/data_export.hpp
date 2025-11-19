#pragma once

// экспорт данных в файл формата .csv

// количество операций для степеней от low до high
// включительно при m от 2 до 9
void export_operations(int low, int high);

// минимальное количество операций для степеней от low до high
// включительно и m, при котором оно достигается
void export_mins(int low, int high);

// цепочки для степений от low до high
// включительно при m от 2 до 9
void export_chains(int low, int high);

vector<vector<int>> get_seeds();

void seed_check(int low, int high, int low_base, int high_base);