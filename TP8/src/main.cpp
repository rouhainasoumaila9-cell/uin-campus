#include <print>
#include <string>
#include <utility>
#include <vector>

class Traceur {
public:
    explicit Traceur(std::string nom)
        : nom_{std::move(nom)}
    {
        std::println("+ construction de {}", nom_);
    }

    Traceur(const Traceur& autre)
        : nom_{autre.nom_}
    {
        std::println("copie de {}", nom_);
    }

    Traceur(Traceur&& autre) noexcept
        : nom_{std::move(autre.nom_)}
    {
        std::println("déplacement de {}", nom_);
    }

    ~Traceur()
    {
        std::println("- destruction de {}", nom_);
    }

private:
    std::string nom_;
};

int main()
{
    std::vector<Traceur> v;

    v.reserve(3);

    v.emplace_back("A");
    v.emplace_back("B");
    v.emplace_back("C");

    return 0;
}
