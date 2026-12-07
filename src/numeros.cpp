// numeros.cpp -- EXERCICE 2 : A COMPLETER (lire numeros.hpp, qui contient les specifications)
#include "numeros.hpp"

// Vous pouvez ajouter ici des fonctions auxiliaires (de preference dans un namespace anonyme).

#include <iomanip>
#include <sstream>

namespace
{

    bool numeroEstValide(const std::string &type)
    {
        return type == "DEV" || type == "FAC" || type == "AV";
    }

    std::vector<std::string> decouperNumero(const std::string &texte)
    {
        std::vector<std::string> morceaux(1);
        for (char c : texte)
        {
            if (c == '-')
                morceaux.emplace_back();
            else
                morceaux.back().push_back(c);
        }
        return morceaux;
    }

    bool chiffres(const std::string &texte)
    {
        if (texte.empty())
            return false;
        for (char c : texte)
        {
            if (c < '0' || c > '9')
                return false;
        }
        return true;
    }

    bool entierPositif(const std::string &texte, int &valeur)
    {
        if (!chiffres(texte))
            return false;
        long long total = 0;
        for (char c : texte)
        {
            total = total * 10 + (c - '0');
            if (total > 999999999LL)
                return false;
        }
        valeur = static_cast<int>(total);
        return true;
    }

} // namespace

std::string genererNumero(const std::string &type, int annee, int sequence)
{
    // TODO : valider, puis construire "TYPE-ANNEE-SSSS" (zeros a gauche jusqu'a 4 chiffres).
    if (!numeroEstValide(type) || annee < 2000 || annee > 2999 || sequence < 1 || sequence > 999999)
    {
        return "";
    }

    std::ostringstream resultat;
    resultat << type << '-' << annee << '-'
             << std::setw(4) << std::setfill('0') << sequence;
    return resultat.str();
}

bool analyserNumero(const std::string &texte, std::string &type, int &annee, int &sequence,
                    std::string &erreur)
{
    // TODO : decouper sur '-' (en gardant les morceaux vides), puis controler dans l'ordre indique.
    std::vector<std::string> morceaux = decouperNumero(texte);
    if (morceaux.size() != 3)
    {
        erreur = "format invalide";
        return false;
    }

    if (!numeroEstValide(morceaux[0]))
    {
        erreur = "type inconnu";
        return false;
    }

    if (morceaux[1].size() != 4 || !chiffres(morceaux[1]))
    {
        erreur = "annee invalide";
        return false;
    }
    int anneeExtraite = 0;
    if (!entierPositif(morceaux[1], anneeExtraite) || anneeExtraite < 2000 || anneeExtraite > 2999)
    {
        erreur = "annee invalide";
        return false;
    }

    const std::string &seq = morceaux[2];
    int sequenceExtraite = 0;
    if (seq.size() < 4 || seq.size() > 9 || !entierPositif(seq, sequenceExtraite) || sequenceExtraite < 1)
    {
        erreur = "sequence invalide";
        return false;
    }

    type = morceaux[0];
    annee = anneeExtraite;
    sequence = sequenceExtraite;
    erreur.clear();
    return true;
}

bool sansTrou(const std::vector<std::string> &numeros, std::string &erreur)
{
    // TODO : parcourir la liste ; reutiliser analyserNumero ; attendu = 1, 2, 3, ...
    if (numeros.empty())
    {
        erreur.clear();
        return true;
    }

    std::string premierType;
    int premiereAnnee = 0;

    for (std::size_t i = 0; i < numeros.size(); ++i)
    {
        std::string typeCourant, motif;
        int anneeCourante = 0, sequence = 0;
        if (!analyserNumero(numeros[i], typeCourant, anneeCourante, sequence, motif))
        {
            erreur = "numero invalide : " + numeros[i] + " (" + motif + ")";
            return false;
        }

        if (i == 0)
        {
            premierType = typeCourant;
            premiereAnnee = anneeCourante;
            if (sequence != 1)
            {
                if (sequence > 1)
                    erreur = "trou avant : " + numeros[i];
                else
                    erreur = "doublon ou desordre : " + numeros[i];
                return false;
            }
        }
        else
        {
            if (typeCourant != premierType || anneeCourante != premiereAnnee)
            {
                erreur = "type ou annee different : " + numeros[i];
                return false;
            }

            int attendue = static_cast<int>(i) + 1;
            if (sequence > attendue)
                erreur = "trou avant : " + numeros[i];
            else if (sequence < attendue)
                erreur = "doublon ou desordre : " + numeros[i];
            else
                continue;
            return false;
        }
    }

    erreur.clear();
    return true;
}
