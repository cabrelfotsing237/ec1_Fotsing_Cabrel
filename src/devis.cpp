// devis.cpp -- EXERCICE 4 : A COMPLETER (lire devis.hpp, qui contient les specifications)
#include "devis.hpp"

#include <limits>

#include "montants.hpp"   // montantLigne, montantRemise, montantTVA (exercice 1)

bool validerLigne(const Ligne& l, std::string& erreur)
{
    // TODO : controles dans l'ordre indique ; UNITES_AUTORISEES (types.hpp) liste les unites valides.
    if (l.designation.empty())
    {
        erreur = "designation vide";
        return false;
    }

    bool uniteConnue = false;
    for (const std::string& unite : UNITES_AUTORISEES)
    {
        if (l.unite == unite)
        {
            uniteConnue = true;
            break;
        }
    }
    if (!uniteConnue)
    {
        erreur = "unite inconnue : " + l.unite;
        return false;
    }

    if (l.quantite <= 0)
    {
        erreur = "quantite invalide";
        return false;
    }
    if (l.personnes <= 0)
    {
        erreur = "nombre de personnes invalide";
        return false;
    }
    if (l.prixUnitaire <= 0)
    {
        erreur = "prix unitaire invalide";
        return false;
    }
    if (l.genre == Genre::Fourniture && l.personnes != 1)
    {
        erreur = "personnes doit valoir 1 pour une fourniture";
        return false;
    }
    if (l.genre == Genre::MainOeuvre && l.unite != "j" && l.unite != "h")
    {
        erreur = "unite de main-d'oeuvre : j ou h";
        return false;
    }

    erreur.clear();
    return true;
}

bool sousTotal(const Section& s, Montant& resultat, std::string& erreur)
{
    // TODO : pour chaque ligne : validerLigne puis montantLigne ; cumuler en surveillant le depassement.
    Montant total = 0;
    const Montant maximum = std::numeric_limits<Montant>::max();

    for (std::size_t i = 0; i < s.lignes.size(); ++i)
    {
        std::string motif;
        if (!validerLigne(s.lignes[i], motif))
        {
            erreur = "ligne " + std::to_string(i + 1) + " : " + motif;
            return false;
        }

        Montant montant = 0;
        if (!montantLigne(s.lignes[i].quantite, s.lignes[i].personnes,
                          s.lignes[i].prixUnitaire, montant, motif))
        {
            erreur = "ligne " + std::to_string(i + 1) + " : " + motif;
            return false;
        }

        if (total > maximum - montant)
        {
            erreur = "depassement de capacite";
            return false;
        }
        total += montant;
    }

    resultat = total;
    erreur.clear();
    return true;
}

bool calculerDevis(const Devis& d, Totaux& totaux, std::vector<Montant>& sousTotaux,
                   std::string& erreur)
{
    // TODO : ne modifier totaux et sousTotaux qu'en cas de SUCCES.
    if (d.sections.empty())
    {
        erreur = "devis vide";
        return false;
    }
    if (d.remiseCentiemes < 0 || d.remiseCentiemes > 10000)
    {
        erreur = "remise invalide";
        return false;
    }

    Totaux nouveauxTotaux = {};
    std::vector<Montant> nouveauxSousTotaux;
    const Montant maximum = std::numeric_limits<Montant>::max();

    for (std::size_t i = 0; i < d.sections.size(); ++i)
    {
        Montant montantSection = 0;
        std::string motif;
        if (!sousTotal(d.sections[i], montantSection, motif))
        {
            erreur = "section " + std::to_string(i + 1) + " : " + motif;
            return false;
        }

        nouveauxSousTotaux.push_back(montantSection);
        if (nouveauxTotaux.htBrut > maximum - montantSection)
        {
            erreur = "section " + std::to_string(i + 1) + " : depassement de capacite";
            return false;
        }
        nouveauxTotaux.htBrut += montantSection;
    }

    if (nouveauxTotaux.htBrut == 0)
    {
        erreur = "devis vide";
        return false;
    }

    nouveauxTotaux.remise = montantRemise(nouveauxTotaux.htBrut, d.remiseCentiemes);
    nouveauxTotaux.htNet = nouveauxTotaux.htBrut - nouveauxTotaux.remise;
    nouveauxTotaux.tva = montantTVA(nouveauxTotaux.htNet, d.exonere);

    if (nouveauxTotaux.htNet > maximum - nouveauxTotaux.tva)
    {
        erreur = "depassement de capacite";
        return false;
    }
    nouveauxTotaux.ttc = nouveauxTotaux.htNet + nouveauxTotaux.tva;

    totaux = nouveauxTotaux;
    sousTotaux = nouveauxSousTotaux;
    erreur.clear();
    return true;
}

const Ligne* ligneLaPlusChere(const Section& s)
{
    // TODO : retourner l'ADRESSE d'un element de s.lignes (jamais d'une copie locale !).
    if (s.lignes.empty())
    {
        return nullptr;
    }

    const Ligne* meilleure = &s.lignes[0];
    Montant montantMax = montantBrut(*meilleure);

    for (const Ligne& ligne : s.lignes)
    {
        Montant montant = montantBrut(ligne);
        if (montant > montantMax)
        {
            montantMax = montant;
            meilleure = &ligne;
        }
    }

    return meilleure;
}

void trierParMontantDecroissant(Section& s)
{
    // TODO : tri stable (le tri a bulles, ou un tri par insertion, l'est si on echange sur « strictement < »).
    for (std::size_t i = 1; i < s.lignes.size(); ++i)
    {
        Ligne courante = s.lignes[i];
        Montant montantCourant = montantBrut(courante);
        std::size_t j = i;

        while (j > 0)
        {
            Montant montantPrecedent = montantBrut(s.lignes[j - 1]);
            if (montantPrecedent >= montantCourant)
            {
                break;
            }
            s.lignes[j] = s.lignes[j - 1];
            --j;
        }

        s.lignes[j] = courante;
    }
}
