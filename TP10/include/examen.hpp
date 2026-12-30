#ifndef EXAMEN_HPP
#define EXAMEN_HPP

#include <string>
#include <cstddef>

class Examen
{
public:
    struct Creneau
    {
        int jour;
        int debutMinutes;
        int dureeMinutes;

        int fin() const;
    };

    static Examen planifier(
        const std::string& codeUE,
        const std::string& salle,
        Creneau creneau
    );

    static std::size_t nombrePlanifies();

    friend bool seChevauchent(
        const Examen& a,
        const Examen& b
    );

private:
    Examen(
        const std::string& codeUE,
        const std::string& salle,
        Creneau creneau
    );

    std::string codeUE_;
    std::string salle_;
    Creneau creneau_;

    static std::size_t compteur_;
};

#endif
