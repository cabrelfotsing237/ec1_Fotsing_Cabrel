// montants.cpp -- EXERCICE 1 : A COMPLETER (lire montants.hpp, qui contient les specifications)
#include "montants.hpp"

#include <limits> // std::numeric_limits<std::int64_t>::max() donne le plus grand int64_t

bool montantLigne(std::int64_t quantite, std::int64_t personnes, Montant prixUnitaire,
                  Montant &resultat, std::string &erreur)
{
    // TODO : controler dans l'ordre indique, detecter le depassement AVANT de multiplier
    //        (a * b tient dans un int64_t  <=>  a <= MAX / b, pour a, b > 0), puis calculer.
    if (quantite <= 0)
    {
        erreur = "quantite invalide";
        return false;
    }
    if (personnes <= 0)
    {
        erreur = "nombre de personnes invalide";
        return false;
    }
    if (prixUnitaire <= 0)
    {
        erreur = "prix unitaire invalide";
        return false;
    }

    const std::int64_t maximum = std::numeric_limits<std::int64_t>::max();

    if (quantite > maximum / personnes)
    {
        erreur = "depassement de capacite";
        return false;
    }
    std::int64_t quantitePersonnes = quantite * personnes;

    if (quantitePersonnes > maximum / prixUnitaire)
    {
        erreur = "depassement de capacite";
        return false;
    }

    resultat = quantitePersonnes * prixUnitaire;
    erreur.clear();
    return true;
}

Montant appliquerTaux(Montant base, std::int64_t tauxCentiemes)
{
    // TODO : base x taux / 10000, arrondi half-up, en entiers (aucun double !).
    return (base * tauxCentiemes + 5000) / 10000;
}

Montant montantRemise(Montant htBrut, std::int64_t remiseCentiemes)
{
    // TODO : reutiliser appliquerTaux.
    return appliquerTaux(htBrut, remiseCentiemes);
}

Montant montantTVA(Montant htNet, bool exonere)
{
    // TODO : 0 si exonere, sinon appliquerTaux avec TAUX_TVA_CENTIEMES.
    if (exonere)
    {
        return 0;
    }
    return appliquerTaux(htNet, TAUX_TVA_CENTIEMES);
}
