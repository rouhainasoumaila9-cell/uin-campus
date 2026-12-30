#pragma once

#include <string>
#include <utility>

namespace uin {

class Personne {
public:
    Personne(std::string nom, std::string prenom)
        : nom_{std::move(nom)},
          prenom_{std::move(prenom)}
    {
    }

    virtual ~Personne() = default;

    [[nodiscard]] const std::string& nom() const
    {
        return nom_;
    }

    [[nodiscard]] const std::string& prenom() const
    {
        return prenom_;
    }

private:
    std::string nom_;
    std::string prenom_;
};

} // namespace uin
