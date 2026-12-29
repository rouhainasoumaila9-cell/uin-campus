#include <chrono>
#include <iostream>
#include <vector>

int main()
{
    using Horloge = std::chrono::steady_clock;

    const auto debut = Horloge::now();

    std::vector<std::vector<double>> tableaux;

    for (int i = 0; i < 1000; ++i) {
        tableaux.push_back(std::vector<double>(10'000));
    }

    const auto fin = Horloge::now();

    const std::chrono::duration<double> duree = fin - debut;

    std::cout << "Nombre de tableaux : " << tableaux.size() << '\n';
    std::cout << "Notes par tableau : 10000\n";
    std::cout << "Temps d'execution : "
              << duree.count() << " secondes\n";

    return 0;
}
