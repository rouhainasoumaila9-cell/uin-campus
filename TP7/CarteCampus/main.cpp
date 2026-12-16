#include "carte_campus.hpp"

#include <iostream>
#include <stdexcept>

int main() {
  CarteCampus carte{"CAMPUS001", "ETU2026001"};

  carte.recharger(5000);

  if (carte.payer(1500, "Repas")) {
    std::cout << "Paiement accepté.\n";
  } else {
    std::cout << "Paiement refusé.\n";
  }

  std::cout << "Solde actuel : " << carte.solde() << " FCFA\n";

  if (!carte.payer(4000, "Photocopies")) {
    std::cout << "Solde insuffisant.\n";
  }

  std::cout << "Solde final : " << carte.solde() << " FCFA\n";

  carte.bloquer();

  try {
    carte.recharger(2000);
  } catch (const std::logic_error &erreur) {
    std::cout << "Recharge refusée : " << erreur.what() << '\n';
  }

  std::cout << "Carte bloquée : " << (carte.estBloquee() ? "Oui" : "Non")
            << '\n';

  carte.debloquer();

  std::cout << "Carte bloquée après déblocage : "
            << (carte.estBloquee() ? "Oui" : "Non") << '\n';

  std::cout << "\nHistorique des opérations :\n";

  for (const Operation &operation : carte.historique()) {
    if (operation.type == TypeOperation::Recharge) {
      std::cout << "Recharge : ";
    } else {
      std::cout << "Paiement : ";
    }

    std::cout << operation.montant << " FCFA" << " | " << operation.libelle
              << " | Solde après opération : " << operation.soldeApres
              << " FCFA\n";
  }
  std::cout << "\nTest d'un montant nul :\n";

  try {
    carte.recharger(0);
  } catch (const std::invalid_argument &erreur) {
    std::cout << "Erreur détectée : " << erreur.what() << '\n';
  }
  std::cout << "\nTest d'un montant négatif :\n";

  try {
    carte.recharger(-100);
  } catch (const std::invalid_argument &erreur) {
    std::cout << "Erreur détectée : " << erreur.what() << '\n';
  }
  std::cout << "\nTest d'un paiement nul :\n";

  try {
    (void)carte.payer(0, "Test");
  } catch (const std::invalid_argument &erreur) {
    std::cout << "Erreur détectée : " << erreur.what() << '\n';
  }
  std::cout << "\nTest d'un paiement négatif :\n";

  try {
    (void)carte.payer(-100, "Test");
  } catch (const std::invalid_argument &erreur) {
    std::cout << "Erreur détectée : " << erreur.what() << '\n';
  }
  std::cout << "\nTest d'un paiement avec carte bloquée :\n";

  carte.bloquer();

  try {
    (void)carte.payer(500, "Repas");
  } catch (const std::logic_error &erreur) {
    std::cout << "Paiement refusé : " << erreur.what() << '\n';
  }

  carte.debloquer();
  std::cout << "\nTest d'un numéro de carte vide :\n";

  try {
    CarteCampus carteInvalide{"", "ETU2026001"};
  } catch (const std::invalid_argument &erreur) {
    std::cout << "Création refusée : " << erreur.what() << '\n';
  }
  std::cout << "\nTest d'un matricule vide :\n";

  try {
    CarteCampus carteInvalide{"CAMPUS002", ""};
  } catch (const std::invalid_argument &erreur) {
    std::cout << "Création refusée : " << erreur.what() << '\n';
  }
  return 0;
}
