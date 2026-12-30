#include <algorithm>
#include <format>
#include <memory>
#include <print>
#include <string>
#include <utility>
#include <vector>

class Enseignant {
public:
    explicit Enseignant(std::string nom)
        : nom_{std::move(nom)}
    {
    }

    ~Enseignant()
    {
        std::println("(départ de {})", nom_);
    }

    [[nodiscard]] const std::string& nom() const
    {
        return nom_;
    }

private:
    std::string nom_;
};

class Departement;

class Filiere {
public:
    Filiere(std::string nom,
            std::weak_ptr<const Departement> departement)
        : nom_{std::move(nom)},
          departement_{std::move(departement)}
    {
    }

    void designerResponsable(
        std::weak_ptr<const Enseignant> responsable)
    {
        responsable_ = std::move(responsable);
    }

    [[nodiscard]] std::string description() const;

private:
    std::string nom_;
    std::weak_ptr<const Departement> departement_;
    std::weak_ptr<const Enseignant> responsable_;
};

class Departement
    : public std::enable_shared_from_this<Departement> {
public:
    [[nodiscard]] static std::shared_ptr<Departement>
    creer(std::string nom)
    {
        return std::shared_ptr<Departement>(
            new Departement{std::move(nom)});
    }

    [[nodiscard]] const std::string& nom() const
    {
        return nom_;
    }

    std::shared_ptr<const Enseignant> recruter(std::string nom)
    {
        auto enseignant =
            std::make_shared<const Enseignant>(std::move(nom));

        enseignants_.push_back(enseignant);
        return enseignant;
    }

    void seSeparerDe(const std::string& nom)
    {
        std::erase_if(enseignants_,
            [&nom](const auto& enseignant) {
                return enseignant->nom() == nom;
            });
    }

    Filiere& ouvrirFiliere(std::string nom)
    {
        filieres_.push_back(
            std::make_unique<Filiere>(
                std::move(nom), weak_from_this()));

        return *filieres_.back();
    }

    void afficher() const
    {
        std::println(
            "Département {} : {} enseignant(s)",
            nom_, enseignants_.size());

        for (const auto& filiere : filieres_) {
            std::println("  {}", filiere->description());
        }
    }

private:
    explicit Departement(std::string nom)
        : nom_{std::move(nom)}
    {
    }

    std::string nom_;

    std::vector<std::shared_ptr<const Enseignant>> enseignants_;
    std::vector<std::unique_ptr<Filiere>> filieres_;
};

std::string Filiere::description() const
{
    const auto departement = departement_.lock();
    const auto responsable = responsable_.lock();

    return std::format(
        "Filière {} ({}) — responsable : {}",
        nom_,
        departement ? departement->nom() : "sans département",
        responsable ? responsable->nom() : "poste vacant");
}

int main()
{
    auto departement =
        Departement::creer("Mathématiques-Informatique");

    Filiere& info =
        departement->ouvrirFiliere("Informatique");

    Filiere& maths =
        departement->ouvrirFiliere("Mathématiques");

    {
        const auto garba = departement->recruter("Dr Garba");
        const auto issa = departement->recruter("Pr Issa");

        info.designerResponsable(garba);
        maths.designerResponsable(issa);

        std::println(
            "Dr Garba est partagé par {} shared_ptr",
            garba.use_count());
    }

    departement->afficher();

    std::println("\nDr Garba quitte le département :");

    departement->seSeparerDe("Dr Garba");

    departement->afficher();
}
