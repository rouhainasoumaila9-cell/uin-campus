#include "matrice.hpp"

#include <iostream>

int main()
{
    // Notes de 4 étudiants dans 3 unités d'enseignement
    const Matrice notes{
        {12.0, 15.0, 9.0},
        {14.0, 11.0, 16.0},
        {8.0, 10.0, 12.0},
        {17.0, 13.5, 15.0}
    };

    // Coefficients des 3 UE
    const Matrice coefficients{
        {4.0},
        {3.0},
        {2.0}
    };

    constexpr double sommeCoefficients = 4.0 + 3.0 + 2.0;

    // Calcul des moyennes pondérées
    const Matrice moyennes =
        (notes * coefficients) * (1.0 / sommeCoefficients);

    std::cout << "===== NOTES DES ETUDIANTS =====\n";
    std::cout << notes;

    std::cout << "\n===== MOYENNES PONDEREES =====\n";
    std::cout << moyennes;

    return 0;
}
