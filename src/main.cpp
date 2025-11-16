#include <iostream>
#include <fstream>

#include "MMethod.hpp"
#include "data_export.hpp"

int main() {
    int low = 10, high = 10000;
    //export_chains(low, high);
    //export_operations(low, high);
    export_mins(low, high);
}