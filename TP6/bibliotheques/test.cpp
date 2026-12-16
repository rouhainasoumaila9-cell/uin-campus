#include "uincampus/calculs.hpp"

#include <array>
#include <iostream>

int main()
{
    const std::array notes{12.0, 14.0, 16.0};

    const auto stats = uin::calculerStatistiques(notes);

    std::cout << "Moyenne : " << stats.moyenne << '\n';
    std::cout << "Minimum : " << stats.minimum << '\n';
    std::cout << "Maximum : " << stats.maximum << '\n';

    return 0;
}
