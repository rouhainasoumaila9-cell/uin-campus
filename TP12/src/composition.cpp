#include <print>
#include <optional>
#include <string>
#include <utility>

class ContratMonitorat {
public:
    explicit ContratMonitorat(long long indemnite)
        : indemnite_{indemnite}
    {
        std::println("Contrat de monitorat créé.");
    }

    [[nodiscard]] long long indemnite() const
    {
        return indemnite_;
    }

private:
    long long indemnite_;
};

class Etudiant {
public:
    explicit Etudiant(std::string nom)
        : nom_{std::move(nom)}
    {
        std::println("Étudiant créé : {}", nom_);
    }

    void signerContrat(long long indemnite)
    {
        contrat_.emplace(indemnite);
    }

    void terminerContrat()
    {
        contrat_.reset();
        std::println("Contrat terminé.");
    }

    void afficher() const
    {
        std::println("Étudiant : {}", nom_);

        if (contrat_) {
            std::println("Indemnité : {} F", contrat_->indemnite());
        } else {
            std::println("Aucun contrat de monitorat.");
        }
    }

private:
    std::string nom_;
    std::optional<ContratMonitorat> contrat_;
};

int main()
{
    Etudiant e{"Garba"};

    e.afficher();

    e.signerContrat(45'000);
    e.afficher();

    e.terminerContrat();
    e.afficher();
}
