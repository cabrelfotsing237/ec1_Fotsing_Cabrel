// lettres.cpp -- EXERCICE 3 : A COMPLETER (lire lettres.hpp, qui contient les specifications)
#include "lettres.hpp"

namespace
{

    // Tables fournies (inutile de les retaper).
    const char *const UNITES[20] = {"zero", "un", "deux", "trois", "quatre", "cinq", "six", "sept",
                                    "huit", "neuf", "dix", "onze", "douze", "treize", "quatorze",
                                    "quinze", "seize", "dix-sept", "dix-huit", "dix-neuf"};
    const char *const DIZAINES[7] = {"", "", "vingt", "trente", "quarante", "cinquante", "soixante"};

    // Suggestion de decoupage (a vous de decider) :
    //   std::string sousCent(int n, bool final);    // 1..99
    //   std::string sousMille(int n, bool final);   // 1..999
    // 'final' vaut true si le groupe est le DERNIER mot du nombre : « quatre-vingts » et « deux cents »
    // prennent un 's' seulement a la fin, et jamais devant « mille ».

    std::string sousCent(int n, bool final)
    {
        if (n >= 1 && n < 20)
        {
            return UNITES[n];
        }

        if (n >= 20 && n < 70)
        {
            int dizaine = n / 10;
            int reste = n % 10;
            std::string resultat = DIZAINES[dizaine];

            if (reste == 0)
            {
                if (n == 20 && final)
                    resultat += "s";
            }
            else if (reste == 1)
            {
                resultat += " et un";
            }
            else
            {
                resultat += "-" + std::string(UNITES[reste]);
            }
            return resultat;
        }

        if (n >= 70 && n < 80)
        {
            int reste = n - 60;
            if (reste == 11)
                return "soixante et onze";
            if (reste == 10)
                return "soixante-dix";
            return "soixante-" + std::string(UNITES[reste]);
        }

        if (n >= 80 && n < 100)
        {
            int reste = n - 80;
            std::string resultat = "quatre-vingt";
            if (reste == 0)
            {
                if (final)
                    resultat += "s";
            }
            else
            {
                resultat += "-" + std::string(UNITES[reste]);
            }
            return resultat;
        }

        return "";
    }

    std::string sousMille(int n, bool final)
    {
        if (n <= 0)
            return "";
        if (n < 100)
            return sousCent(n, final);

        int centaines = n / 100;
        int reste = n % 100;
        std::string resultat;

        if (centaines == 1)
        {
            resultat = "cent";
        }
        else
        {
            resultat = UNITES[centaines] + std::string(" cent");
        }

        if (reste == 0)
        {
            if (centaines > 1 && final)
                resultat += "s";
        }
        else
        {
            bool accordQuatreVingts = final && reste == 80;
            resultat += " " + sousCent(reste, accordQuatreVingts);
        }

        return resultat;
    }

} // namespace

std::string enLettres(std::int64_t n)
{
    // TODO
    if (n < 0)
        return "";
    if (n > 999999999LL)
        return "";
    if (n == 0)
        return "zero";

    if (n < 1000)
    {
        return sousMille(static_cast<int>(n), true);
    }

    if (n < 1000000)
    {
        int milliers = static_cast<int>(n / 1000);
        int reste = static_cast<int>(n % 1000);
        std::string resultat;

        if (milliers == 1)
        {
            resultat = "mille";
        }
        else
        {
            resultat = sousMille(milliers, false) + " mille";
        }

        if (reste != 0)
        {
            resultat += " " + sousMille(reste, true);
        }
        return resultat;
    }

    int millions = static_cast<int>(n / 1000000);
    int reste = static_cast<int>(n % 1000000);
    std::string resultat;

    if (millions == 1)
    {
        resultat = "un million";
    }
    else
    {
        resultat = sousMille(millions, true) + " millions";
    }

    if (reste != 0)
    {
        int milliers = reste / 1000;
        int residu = reste % 1000;

        if (milliers != 0)
        {
            resultat += " ";
            if (milliers == 1)
            {
                resultat += "mille";
            }
            else
            {
                resultat += sousMille(milliers, false) + " mille";
            }
        }

        if (residu != 0)
        {
            if (milliers != 0)
                resultat += " ";
            else
                resultat += " ";
            resultat += sousMille(residu, true);
        }
    }

    return resultat;
}

std::string montantEnLettres(Montant n)
{
    // TODO : enLettres(n) + " franc CFA" ou " francs CFA" (voir lettres.hpp).
    if (n < 0)
        return "";

    std::string nombre = enLettres(n);
    if (nombre.empty())
        return "";

    if (n == 0 || n == 1)
    {
        return nombre + " franc CFA";
    }

    if (n >= 1000000 && n % 1000000 == 0)
    {
        return nombre + " de francs CFA";
    }

    return nombre + " francs CFA";
}
