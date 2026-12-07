// affichage.cpp -- EXERCICE 5 : A COMPLETER (lire affichage.hpp, qui contient les specifications)
#include "affichage.hpp"

#include <limits>

#include "devis.hpp"   // validerLigne (exercice 4) sera utile a lireDevis

bool lireEntier(const std::string& texte, std::int64_t& v)
{
    // TODO : attention, std::stoll accepte des espaces au debut et un '+' : verifiez vous-meme la syntaxe.
    if (texte.empty())
    {
        return false;
    }

    std::size_t i = 0;
    bool negatif = false;
    if (texte[i] == '-')
    {
        negatif = true;
        ++i;
        if (i == texte.size())
        {
            return false;
        }
    }

    std::uint64_t valeur = 0;
    const std::uint64_t limite = negatif
        ? static_cast<std::uint64_t>(std::numeric_limits<std::int64_t>::max()) + 1
        : static_cast<std::uint64_t>(std::numeric_limits<std::int64_t>::max());

    for (; i < texte.size(); ++i)
    {
        char c = texte[i];
        if (c < '0' || c > '9')
        {
            return false;
        }

        std::uint64_t chiffre = static_cast<std::uint64_t>(c - '0');
        if (valeur > (limite - chiffre) / 10)
        {
            return false;
        }
        valeur = valeur * 10 + chiffre;
    }

    if (negatif)
    {
        if (valeur == static_cast<std::uint64_t>(std::numeric_limits<std::int64_t>::max()) + 1)
        {
            v = std::numeric_limits<std::int64_t>::min();
        }
        else
        {
            v = -static_cast<std::int64_t>(valeur);
        }
    }
    else
    {
        v = static_cast<std::int64_t>(valeur);
    }
    return true;
}

std::string formaterMontant(Montant m)
{
    // TODO
    bool negatif = m < 0;
    std::uint64_t valeur;

    if (negatif)
    {
        valeur = static_cast<std::uint64_t>(-(m + 1)) + 1;
    }
    else
    {
        valeur = static_cast<std::uint64_t>(m);
    }

    std::string chiffres = std::to_string(valeur);
    std::string resultat;
    std::size_t premier = chiffres.size() % 3;
    if (premier == 0)
    {
        premier = 3;
    }

    for (std::size_t i = 0; i < chiffres.size(); ++i)
    {
        if (i == premier)
        {
            resultat += ' ';
            premier += 3;
        }
        resultat += chiffres[i];
    }

    if (negatif)
    {
        resultat.insert(resultat.begin(), '-');
    }
    return resultat;
}

std::string aDroite(const std::string& s, std::size_t largeur)
{
    // TODO
    if (s.size() >= largeur)
    {
        return s;
    }
    return std::string(largeur - s.size(), ' ') + s;
}

std::string aGauche(const std::string& s, std::size_t largeur)
{
    // TODO
    if (s.size() >= largeur)
    {
        return s;
    }
    return s + std::string(largeur - s.size(), ' ');
}

std::string afficherTotaux(const Totaux& t, bool exonere)
{
    // TODO : 5 lignes, chacune = aGauche(libelle, 22) + aDroite(formaterMontant(...), 12) + "\n".
    std::string resultat;
    resultat += aGauche("Total HT brut", 22) + aDroite(formaterMontant(t.htBrut), 12) + "\n";

    std::string remise = "-" + formaterMontant(t.remise);
    resultat += aGauche("Remise", 22) + aDroite(remise, 12) + "\n";

    resultat += aGauche("Net HT", 22) + aDroite(formaterMontant(t.htNet), 12) + "\n";

    std::string libelleTVA = exonere ? "TVA (exonere)" : "TVA 19,25 %";
    resultat += aGauche(libelleTVA, 22) + aDroite(formaterMontant(t.tva), 12) + "\n";

    resultat += aGauche("Total TTC", 22) + aDroite(formaterMontant(t.ttc), 12) + "\n";
    return resultat;
}

bool lireDevis(std::istream& in, Devis& d, std::vector<std::string>& erreurs)
{
    // TODO : voir l'annexe A du sujet (format du fichier et liste des messages).
    //        Utilisez std::getline, decouper() (fourni), lireEntier(), validerLigne().
    d = Devis();
    erreurs.clear();

    std::string ligneTexte;
    std::size_t numeroLigne = 0;
    bool clientDefini = false;

    while (std::getline(in, ligneTexte))
    {
        ++numeroLigne;

        if (!ligneTexte.empty() && ligneTexte.back() == '\r')
        {
            ligneTexte.pop_back();
        }

        if (ligneTexte.empty() || ligneTexte[0] == '#')
        {
            continue;
        }

        std::vector<std::string> champs = decouper(ligneTexte, ';');

        if (champs[0] == "CLIENT")
        {
            std::size_t separateur = ligneTexte.find(';');
            if (separateur == std::string::npos)
            {
                erreurs.push_back("ligne " + std::to_string(numeroLigne)
                                  + " : nombre de champs incorrect (attendu 2)");
            }
            else
            {
                std::string nomClient = ligneTexte.substr(separateur + 1);
                if (nomClient.empty())
                {
                    erreurs.push_back("ligne " + std::to_string(numeroLigne) + " : nom de client vide");
                }
                else if (clientDefini)
                {
                    erreurs.push_back("ligne " + std::to_string(numeroLigne) + " : client deja defini");
                }
                else
                {
                    d.client = nomClient;
                    clientDefini = true;
                }
            }
        }
        else if (champs[0] == "SECTION")
        {
            if (champs.size() != 2)
            {
                erreurs.push_back("ligne " + std::to_string(numeroLigne)
                                  + " : nombre de champs incorrect (attendu 2)");
            }
            else if (champs[1].empty())
            {
                erreurs.push_back("ligne " + std::to_string(numeroLigne) + " : titre de section vide");
            }
            else
            {
                Section section;
                section.titre = champs[1];
                d.sections.push_back(section);
            }
        }
        else if (champs[0] == "FOURNITURE" || champs[0] == "MAINOEUVRE")
        {
            if (champs.size() != 5)
            {
                erreurs.push_back("ligne " + std::to_string(numeroLigne)
                                  + " : nombre de champs incorrect (attendu 5)");
                continue;
            }

            if (d.sections.empty())
            {
                erreurs.push_back("ligne " + std::to_string(numeroLigne) + " : ligne hors section");
                continue;
            }

            Ligne ligne;
            ligne.designation = champs[1];

            if (champs[0] == "FOURNITURE")
            {
                ligne.genre = Genre::Fourniture;
                ligne.unite = champs[2];
                ligne.personnes = 1;

                if (!lireEntier(champs[3], ligne.quantite))
                {
                    erreurs.push_back("ligne " + std::to_string(numeroLigne)
                                      + " : entier invalide : '" + champs[3] + "'");
                    continue;
                }
                if (!lireEntier(champs[4], ligne.prixUnitaire))
                {
                    erreurs.push_back("ligne " + std::to_string(numeroLigne)
                                      + " : entier invalide : '" + champs[4] + "'");
                    continue;
                }
            }
            else
            {
                ligne.genre = Genre::MainOeuvre;
                ligne.unite = "j";

                if (!lireEntier(champs[2], ligne.quantite))
                {
                    erreurs.push_back("ligne " + std::to_string(numeroLigne)
                                      + " : entier invalide : '" + champs[2] + "'");
                    continue;
                }
                if (!lireEntier(champs[3], ligne.personnes))
                {
                    erreurs.push_back("ligne " + std::to_string(numeroLigne)
                                      + " : entier invalide : '" + champs[3] + "'");
                    continue;
                }
                if (!lireEntier(champs[4], ligne.prixUnitaire))
                {
                    erreurs.push_back("ligne " + std::to_string(numeroLigne)
                                      + " : entier invalide : '" + champs[4] + "'");
                    continue;
                }
            }

            std::string motif;
            if (!validerLigne(ligne, motif))
            {
                erreurs.push_back("ligne " + std::to_string(numeroLigne) + " : " + motif);
                continue;
            }

            d.sections.back().lignes.push_back(ligne);
        }
        else if (champs[0] == "REMISE")
        {
            if (champs.size() != 2)
            {
                erreurs.push_back("ligne " + std::to_string(numeroLigne)
                                  + " : nombre de champs incorrect (attendu 2)");
                continue;
            }

            std::int64_t remise = 0;
            if (!lireEntier(champs[1], remise) || remise < 0 || remise > 10000)
            {
                erreurs.push_back("ligne " + std::to_string(numeroLigne) + " : remise invalide");
                continue;
            }
            d.remiseCentiemes = remise;
        }
        else if (champs[0] == "TVA")
        {
            if (champs.size() == 2 && champs[1] == "OUI")
            {
                d.exonere = false;
            }
            else if (champs.size() == 2 && champs[1] == "NON")
            {
                d.exonere = true;
            }
            else
            {
                erreurs.push_back("ligne " + std::to_string(numeroLigne)
                                  + " : valeur TVA invalide (OUI ou NON)");
            }
        }
        else
        {
            erreurs.push_back("ligne " + std::to_string(numeroLigne)
                              + " : mot-cle inconnu : " + champs[0]);
        }
    }

    if (!clientDefini)
    {
        erreurs.push_back("client manquant");
    }

    return erreurs.empty();
}
