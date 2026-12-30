#include "uincampus/etudiant.hpp"

#include <stdexcept>
#include <utility>

namespace uin {

Note::Note(double valeur)
    : valeur_{valeur}
{
    if (!estNoteValide(valeur_)) {
        throw std::invalid_argument(
            "Note invalide : elle doit etre entre 0 et 20.");
    }
}

Note Note::depuisBareme(double valeur, double bareme)
{
    if (bareme <= 0.0) {
        throw std::invalid_argument("Le bareme doit etre positif.");
    }

    return Note{valeur * noteMax / bareme};
}

UE::UE(std::string code, std::string intitule, int credits)
    : UE(std::move(code), std::move(intitule), credits,
         static_cast<double>(credits))
{
}

UE::UE(std::string code, std::string intitule,
       int credits, double coefficient)
    : code_{std::move(code)},
      intitule_{std::move(intitule)},
      credits_{credits},
      coefficient_{coefficient}
{
    if (credits_ <= 0 || coefficient_ <= 0.0) {
        throw std::invalid_argument(
            "Credits et coefficient doivent etre positifs.");
    }
}

Etudiant::Etudiant(Identite identite)
    : Personne{identite.nom, identite.prenom},
      identite_{std::move(identite)}
{
}
Etudiant::Etudiant(
    Identite identite,
    std::initializer_list<ResultatUE> resultats)
    : Etudiant(std::move(identite))
{
    for (const auto& [ue, note] : resultats) {
        enregistrerResultat(ue, note);
    }
}

void Etudiant::enregistrerResultat(const UE& ue, const Note& note)
{
    resultats_.push_back(ResultatUE{ue, note});
}

} // namespace uin
