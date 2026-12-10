// Chapitre 13 - Exercice 8 : le menu de confort
// Applique les reglages de confort choisis avant l'entree dans la salle.
// Ce qui manque, ou ce qui est refuse, garde le defaut le plus prudent.

#include <iostream>
#include <string>
#include <vector>

namespace {

struct Reglage {
    std::string cle;
    std::string valeur;  // le defaut prudent, tant que l'entree ne l'a pas remplace
    bool choisi;
};

// Un entier ne s'ecrit qu'avec des chiffres : ni signe, ni point, ni espace.
bool entierDans(const std::string& texte, long long minimum, long long maximum,
                std::string& retenue) {
    if (texte.empty()) {
        return false;
    }
    long long valeur = 0;
    for (char ch : texte) {
        if (ch < '0' || ch > '9') {
            return false;
        }
        valeur = valeur * 10 + (ch - '0');
        if (valeur > maximum) {
            return false;  // trop grand : on s'arrete avant tout depassement
        }
    }
    if (valeur < minimum) {
        return false;
    }
    retenue = std::to_string(valeur);
    return true;
}

bool parmi(const std::string& valeur, const std::vector<std::string>& permises) {
    for (const std::string& permise : permises) {
        if (valeur == permise) {
            return true;
        }
    }
    return false;
}

void afficherListe(const char* titre, const std::vector<std::string>& cles, const char* vide) {
    std::cout << titre;
    if (cles.empty()) {
        std::cout << " " << vide;
    }
    for (const std::string& cle : cles) {
        std::cout << " " << cle;
    }
    std::cout << "\n";
}

}  // namespace

int main() {
    // Les cinq reglages, dans l'ordre d'affichage, avec leur defaut prudent.
    std::vector<Reglage> reglages = {
        {"deplacement", "teleportation", false},
        {"rotation", "crans", false},
        {"angle", "30", false},
        {"vignettage", "modere", false},
        {"vitesse", "2500", false},
    };

    long long n = 0;
    if (!(std::cin >> n) || n < 0) {
        n = 0;
    }

    std::vector<std::string> refuses;
    std::vector<std::string> inconnues;

    for (long long i = 0; i < n; ++i) {
        std::string cle;
        std::string valeur;
        if (!(std::cin >> cle >> valeur)) {
            break;
        }

        Reglage* reglage = nullptr;
        for (Reglage& candidat : reglages) {
            if (candidat.cle == cle) {
                reglage = &candidat;
            }
        }

        if (reglage == nullptr) {
            // L'acceleration et le vertical sont connus, mais ne se choisissent pas :
            // toute valeur est refusee. Le reste est inconnu.
            if (cle == "acceleration" || cle == "vertical") {
                refuses.push_back(cle);
            } else {
                inconnues.push_back(cle);
            }
            continue;
        }

        std::string retenue = valeur;
        bool permise = false;
        if (cle == "deplacement") {
            permise = parmi(valeur, {"teleportation", "continu"});
        } else if (cle == "rotation") {
            permise = parmi(valeur, {"crans", "continue"});
        } else if (cle == "angle") {
            permise = entierDans(valeur, 15, 90, retenue);
        } else if (cle == "vignettage") {
            permise = parmi(valeur, {"aucun", "leger", "modere", "fort"});
        } else if (cle == "vitesse") {
            permise = entierDans(valeur, 1000, 3000, retenue);
        }

        if (permise) {
            reglage->valeur = retenue;
            reglage->choisi = true;
        } else {
            // Une valeur refusee ne laisse pas la cle vide : elle garde son defaut.
            refuses.push_back(cle);
        }
    }

    for (const Reglage& reglage : reglages) {
        std::cout << reglage.cle << " " << reglage.valeur
                  << (reglage.choisi ? " CHOISI" : " DEFAUT") << "\n";
    }

    // La vitesse se regle, l'acceleration jamais ; aucun mouvement vertical impose.
    std::cout << "acceleration aucune FIXE\n";
    std::cout << "vertical jamais FIXE\n";

    afficherListe("REFUSES", refuses, "AUCUN");
    afficherListe("INCONNUES", inconnues, "AUCUNE");
    return 0;
}
