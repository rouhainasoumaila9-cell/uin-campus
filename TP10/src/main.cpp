#include "examen.hpp"

#include <iostream>
#include <exception>
#include <string>

void testerErreur(
    const std::string& description,
    const std::string& codeUE,
    const std::string& salle,
    Examen::Creneau creneau
)
{
    try
    {
        Examen::planifier(codeUE, salle, creneau);

        std::cout << "[ÉCHEC] " << description
                  << " : aucune erreur détectée.\n";
    }
    catch (const std::exception& e)
    {
        std::cout << "[OK] " << description
                  << " : " << e.what() << '\n';
    }
}

int main()
{
    try
    {
        std::cout << "===== PLANIFICATION DES EXAMENS =====\n";

        Examen e1 = Examen::planifier(
            "INF101", "Salle A", {1, 8 * 60, 120}
        );

        Examen e2 = Examen::planifier(
            "MAT102", "Salle A", {1, 9 * 60, 90}
        );

        Examen e3 = Examen::planifier(
            "PHY103", "Salle B", {1, 10 * 60, 120}
        );

        std::cout << "Nombre d'examens planifiés : "
                  << Examen::nombrePlanifies() << '\n';

        std::cout << "\n===== DÉTECTION DES CONFLITS =====\n";

        std::cout << "Examen 1 et Examen 2 : "
                  << (seChevauchent(e1, e2) ? "Conflit" : "Aucun conflit")
                  << '\n';

        std::cout << "Examen 1 et Examen 3 : "
                  << (seChevauchent(e1, e3) ? "Conflit" : "Aucun conflit")
                  << '\n';

        std::cout << "\n===== TESTS DE VALIDATION =====\n";

        testerErreur(
            "Code UE vide",
            "", "Salle C", {2, 8 * 60, 120}
        );

        testerErreur(
            "Salle vide",
            "INF104", "", {2, 8 * 60, 120}
        );

        testerErreur(
            "Jour invalide",
            "INF105", "Salle C", {7, 8 * 60, 120}
        );

        testerErreur(
            "Heure de début invalide",
            "INF106", "Salle C", {2, 6 * 60, 120}
        );

        testerErreur(
            "Durée trop courte",
            "INF107", "Salle C", {2, 8 * 60, 20}
        );

        testerErreur(
            "Durée trop longue",
            "INF108", "Salle C", {2, 8 * 60, 300}
        );

        testerErreur(
            "Fin après 19h",
            "INF109", "Salle C", {2, 17 * 60, 180}
        );

        std::cout << "\n===== FIN DES TESTS =====\n";
    }
    catch (const std::exception& e)
    {
        std::cerr << "Erreur inattendue : "
                  << e.what() << '\n';

        return 1;
    }

    return 0;
}
