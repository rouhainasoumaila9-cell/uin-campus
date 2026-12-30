#include "notificateur.hpp"

#include <exception>
#include <memory>
#include <print>
#include <vector>

int main()
{
    std::vector<std::unique_ptr<Notificateur>> notificateurs;

    notificateurs.push_back(
        std::make_unique<NotificateurSMS>());

    notificateurs.push_back(
        std::make_unique<NotificateurCourriel>());

    const std::string message =
        "Vos resultats sont disponibles a la scolarite.";

    const std::string numero = "+22790123456";
    const std::string adresse = "etudiant@uin.ne";

    for (const auto& notificateur : notificateurs) {
        try {
            if (notificateur->canal() == "SMS") {
                notificateur->envoyer(numero, message);
            } else {
                notificateur->envoyer(adresse, message);
            }

            std::println("Canal : {}", notificateur->canal());
            std::println("Nombre d'envois : {}",
                         notificateur->nombreEnvois());

            // Vérification de la capacité facultative.
            if (auto* avecAccuse =
                    dynamic_cast<AvecAccuseReception*>(
                        notificateur.get())) {

                std::println(
                    "Accuse de reception : {}",
                    avecAccuse->accuseRecu(adresse)
                        ? "Recu"
                        : "Non recu");
            }

            std::println("");
        }
        catch (const std::exception& erreur) {
            std::println("Erreur : {}", erreur.what());
        }
    }

    return 0;
}
