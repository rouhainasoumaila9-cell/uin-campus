#pragma once

#include <initializer_list>
#include <string>
#include <vector>

#include "uincampus/personne.hpp"
#include "uincampus/regles.hpp"

namespace uin {

class Note {
public:
    explicit Note(double valeur);

    static Note depuisBareme(double valeur, double bareme);

    [[nodiscard]] double valeur() const
    {
        return valeur_;
    }

private:
    double valeur_;
};

class UE {
public:
    UE(std::string code, std::string intitule, int credits);

    UE(std::string code, std::string intitule,
       int credits, double coefficient);

    [[nodiscard]] const std::string& code() const
    {
        return code_;
    }

    [[nodiscard]] const std::string& intitule() const
    {
        return intitule_;
    }

    [[nodiscard]] int credits() const
    {
        return credits_;
    }

    [[nodiscard]] double coefficient() const
    {
        return coefficient_;
    }

private:
    std::string code_;
    std::string intitule_;
    int credits_;
    double coefficient_;
};

struct Identite {
    std::string matricule;
    std::string nom;
    std::string prenom;
    std::string email;
};

struct ResultatUE {
    UE ue;
    Note note;
};

class Etudiant : public Personne {
public:
    explicit Etudiant(Identite identite);

    Etudiant(Identite identite,
             std::initializer_list<ResultatUE> resultats);

    void enregistrerResultat(const UE& ue, const Note& note);

    [[nodiscard]] const Identite& identite() const
    {
        return identite_;
    }

    [[nodiscard]] const std::vector<ResultatUE>& resultats() const
    {
        return resultats_;
    }

private:
    Identite identite_;
    std::vector<ResultatUE> resultats_;
};

} // namespace uin
