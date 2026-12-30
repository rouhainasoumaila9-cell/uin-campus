#include <print>
#include <string>
#include <utility>

class Personne {
public:
    explicit Personne(std::string nom)
        : nom_{std::move(nom)}
    {
        std::println(" Personne({})", nom_);
    }

    [[nodiscard]] const std::string& nom() const
    {
        return nom_;
    }

private:
    std::string nom_;
};

class Etudiant : public virtual Personne {
public:
    Etudiant(std::string nom, std::string matricule)
        : Personne{std::move(nom)},
          matricule_{std::move(matricule)}
    {
        std::println(" Etudiant({})", matricule_);
    }

    [[nodiscard]] const std::string& matricule() const
    {
        return matricule_;
    }

private:
    std::string matricule_;
};

class Employe : public virtual Personne {
public:
    Employe(std::string nom, long long indemnite)
        : Personne{std::move(nom)},
          indemnite_{indemnite}
    {
        std::println(" Employe({} F)", indemnite_);
    }

    [[nodiscard]] long long indemnite() const
    {
        return indemnite_;
    }

private:
    long long indemnite_;
};

class Moniteur : public Etudiant, public Employe {
public:
    Moniteur(const std::string& nom,
             std::string matricule,
             long long indemnite,
             std::string ue)
        : Personne{nom},
          Etudiant{nom, std::move(matricule)},
          Employe{nom, indemnite},
          ueEncadree_{std::move(ue)}
    {
        std::println(" Moniteur({})", ueEncadree_);
    }

private:
    std::string ueEncadree_;
};

int main()
{
    Moniteur m{"Garba", "UIN-2026-042", 45'000, "INF201"};

    std::println("Nom : {}", m.nom());

    std::println("sizeof(Moniteur) = {}", sizeof(Moniteur));
}
