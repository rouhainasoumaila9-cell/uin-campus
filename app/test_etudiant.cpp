#include "uincampus/etudiant.hpp"

#include <print>
#include <utility>

int main()
{
    using namespace uin;

    // Création d'une note sur 30 convertie sur 20
    Note note = Note::depuisBareme(15.0, 30.0);

    // Création d'une UE
    UE maths{"INF101", "Mathematiques", 4};

    // Création de l'identité
    Identite identite{
        .matricule = "ETU2026001",
        .nom = "Soumaila",
        .prenom = "Rouhaina",
        .email = "etudiant@uin.edu.ne"
    };

    // Création de l'étudiant avec son résultat
    Etudiant etudiant{
        std::move(identite),
        {{maths, note}}
    };

    std::println("Etudiant : {} {}",
                 etudiant.identite().prenom,
                 etudiant.identite().nom);

    std::println("Matricule : {}",
                 etudiant.identite().matricule);

    std::println("UE : {}", maths.intitule());

    std::println("Credits : {}", maths.credits());

    std::println("Coefficient : {}", maths.coefficient());

    std::println("Note sur 20 : {}", note.valeur());

    std::println("Nombre de resultats : {}",
                 etudiant.resultats().size());

    return 0;
}
