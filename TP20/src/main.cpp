#include <algorithm>
#include <expected>
#include <filesystem>
#include <format>
#include <fstream>
#include <iostream>
#include <print>
#include <span>
#include <sstream>
#include <stdexcept>
#include <string>
#include <string_view>
#include <vector>

namespace fs = std::filesystem;

struct NoteCsv {
    std::string matricule;
    std::string nom;
    std::string codeUE;
    double note;
};

struct ResultatLecture {
    std::vector<NoteCsv> notes;
    std::vector<std::string> erreurs;
};

constexpr std::string_view bom = "\xEF\xBB\xBF";
constexpr std::string_view enTete = "matricule;nom;ue;note";

std::string champCsv(std::string_view texte)
{
    if (texte.find_first_of(";\"\n\r") == std::string_view::npos) {
        return std::string{texte};
    }

    std::string resultat{"\""};
    for (char c : texte) {
        if (c == '"') {
            resultat += "\"\"";
        } else {
            resultat += c;
        }
    }
    resultat += '"';
    return resultat;
}

std::string reelCsv(double valeur)
{
    std::string texte = std::format("{:.2f}", valeur);
    std::ranges::replace(texte, '.', ',');
    return texte;
}

std::expected<std::vector<std::string>, std::string>
decouperCsv(std::string_view ligne)
{
    std::vector<std::string> champs;
    std::string champ;
    bool entreGuillemets = false;

    for (std::size_t i = 0; i < ligne.size(); ++i) {
        const char c = ligne[i];

        if (entreGuillemets) {
            if (c == '"') {
                if (i + 1 < ligne.size() && ligne[i + 1] == '"') {
                    champ += '"';
                    ++i;
                } else {
                    entreGuillemets = false;
                }
            } else {
                champ += c;
            }
        } else if (c == '"') {
            if (!champ.empty()) {
                return std::unexpected("guillemet inattendu");
            }
            entreGuillemets = true;
        } else if (c == ';') {
            champs.push_back(std::move(champ));
            champ.clear();
        } else {
            champ += c;
        }
    }

    if (entreGuillemets) {
        return std::unexpected("guillemet non fermé");
    }

    champs.push_back(std::move(champ));
    return champs;
}

void ecrireCsv(const fs::path& chemin, std::span<const NoteCsv> notes)
{
    std::string contenu{bom};
    contenu += enTete;
    contenu += '\n';

    for (const auto& n : notes) {
        contenu += std::format("{};{};{};{}\n",
            champCsv(n.matricule),
            champCsv(n.nom),
            champCsv(n.codeUE),
            reelCsv(n.note));
    }

    fs::path temporaire = chemin;
    temporaire += ".tmp";

    {
        std::ofstream flux{temporaire, std::ios::binary};

        if (!flux) {
            throw std::runtime_error("Impossible de créer le fichier temporaire");
        }

        flux << contenu;
        flux.close();

        if (!flux) {
            throw std::runtime_error("Erreur pendant l'écriture du fichier CSV");
        }
    }

    fs::rename(temporaire, chemin);
}std::expected<NoteCsv, std::string>
analyserNote(std::string_view ligne)
{
    const auto champs = decouperCsv(ligne);

    if (!champs) {
        return std::unexpected(champs.error());
    }

    if (champs->size() != 4) {
        return std::unexpected(
            std::format("4 champs attendus, {} trouvés", champs->size()));
    }

    std::string texteNote = (*champs)[3];
    std::ranges::replace(texteNote, ',', '.');

    std::istringstream flux{texteNote};
    double note{};
    char reste{};

    if (!(flux >> note) || (flux >> reste)) {
        return std::unexpected(
            std::format("note illisible « {} »", (*champs)[3]));
    }

    if (note < 0.0 || note > 20.0) {
        return std::unexpected(
            std::format("note hors barème {}", note));
    }

    return NoteCsv{
        (*champs)[0],
        (*champs)[1],
        (*champs)[2],
        note
    };
}ResultatLecture lireCsv(const fs::path& chemin)
{
    std::ifstream flux{chemin, std::ios::binary};

    if (!flux) {
        throw std::runtime_error(
            std::format("Impossible d'ouvrir {}", chemin.string()));
    }

    ResultatLecture resultat;
    std::string ligne;
    std::size_t numero{0};

    while (std::getline(flux, ligne)) {
        ++numero;

        if (!ligne.empty() && ligne.back() == '\r') {
            ligne.pop_back();
        }

        if (numero == 1) {
            if (ligne.starts_with(bom)) {
                ligne.erase(0, bom.size());
            }

            if (ligne != enTete) {
                throw std::runtime_error("En-tête CSV inattendu");
            }

            continue;
        }

        if (ligne.empty()) {
            continue;
        }

        if (auto note = analyserNote(ligne)) {
            resultat.notes.push_back(std::move(*note));
        } else {
            resultat.erreurs.push_back(
                std::format("ligne {} : {}", numero, note.error()));
        }
    }

    return resultat;
}int main()
{
    const fs::path chemin =
        fs::temp_directory_path() / "notes_inf201.csv";

    try {
        ecrireCsv(chemin, std::vector<NoteCsv>{
            {"UIN-2026-001", "Aïssata Moussa", "INF201", 14.5},
            {"UIN-2026-002", "Issa \"le major\" Hama", "INF201", 17.0},
            {"UIN-2026-003", "Mariama Issoufou", "INF201", 9.75},
        });

        {
            std::ofstream ajout{
                chemin, std::ios::app | std::ios::binary
            };

            if (!ajout) {
                throw std::runtime_error(
                    "Impossible d'ajouter les lignes invalides");
            }

            ajout << "UIN-2026-004;Hawa Souley;INF201;abc\n"
                  << "UIN-2026-005;\"Abdou;INF201;12\n"
                  << "UIN-2026-006;Ibrahim Garba;INF201\n";
        }

        const auto [notes, erreurs] = lireCsv(chemin);

        std::println("{} note(s) valide(s) :", notes.size());

        for (const auto& n : notes) {
            std::println(" {} {:<24} {:>6.2f}",
                         n.matricule, n.nom, n.note);
        }

        std::println("{} erreur(s) :", erreurs.size());

        for (const auto& e : erreurs) {
            std::println(" {}", e);
        }

    } catch (const std::exception& e) {
        std::println(stderr, "Erreur : {}", e.what());
        return 1;
    }

    return 0;
}
