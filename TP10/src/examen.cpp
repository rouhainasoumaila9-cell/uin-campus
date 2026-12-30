#include "examen.hpp"

#include <stdexcept>
#include <utility>

std::size_t Examen::compteur_ = 0;

// Calcule l'heure de fin de l'examen
int Examen::Creneau::fin() const
{
    return debutMinutes + dureeMinutes;
}

// Constructeur privé
Examen::Examen(
    const std::string& codeUE,
    const std::string& salle,
    Creneau creneau
)
    : codeUE_(codeUE),
      salle_(salle),
      creneau_(creneau)
{
}

// Planification d'un examen avec vérification
Examen Examen::planifier(
    const std::string& codeUE,
    const std::string& salle,
    Creneau creneau
)
{
    if (codeUE.empty())
        throw std::invalid_argument("Le code UE ne doit pas être vide.");

    if (salle.empty())
        throw std::invalid_argument("La salle ne doit pas être vide.");

    if (creneau.jour < 1 || creneau.jour > 6)
        throw std::invalid_argument("Le jour doit être entre 1 et 6.");

    if (creneau.debutMinutes < 7 * 60 ||
        creneau.debutMinutes > 17 * 60)
        throw std::invalid_argument("L'heure de début doit être entre 7h et 17h.");

    if (creneau.dureeMinutes < 30 ||
        creneau.dureeMinutes > 240)
        throw std::invalid_argument("La durée doit être entre 30 minutes et 4 heures.");

    if (creneau.fin() > 19 * 60)
        throw std::invalid_argument("L'examen doit finir au plus tard à 19h.");

    Examen examen(codeUE, salle, creneau);
    ++compteur_;

    return examen;
}

// Retourne le nombre d'examens planifiés
std::size_t Examen::nombrePlanifies()
{
    return compteur_;
}

// Vérifie si deux examens se chevauchent
bool seChevauchent(const Examen& a, const Examen& b)
{
    if (a.salle_ != b.salle_ || a.creneau_.jour != b.creneau_.jour)
        return false;

    return a.creneau_.debutMinutes < b.creneau_.fin() &&
           b.creneau_.debutMinutes < a.creneau_.fin();
}
