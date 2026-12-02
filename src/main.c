#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>

#define MAX_NOM 50
#define MAX_VILLE 30
#define MAX_DATE 25

typedef struct
{
    char nom_complet[MAX_NOM + 1];
    char ville[MAX_VILLE + 1];
    float consommation_kwh;
    char date_enregistrement[MAX_DATE + 1];
} Client;

/* Supprimer le \n de fgets() */
void supprimer_retour_ligne(char *chaine)
{
    chaine[strcspn(chaine, "\n")] = '\0';
}

/* Vérifier qu'une chaîne contient uniquement des lettres et espaces */
int texte_valide(const char *chaine)
{
    if (chaine[0] == '\0')
        return 0;

    for (int i = 0; chaine[i] != '\0'; i++)
    {
        unsigned char c = (unsigned char)chaine[i];

        if (!isalpha(c) && c != ' ')
            return 0;
    }

    return 1;
}

/* Mettre la première lettre en majuscule */
void formater_nom(char *nom)
{
    for (int i = 0; nom[i] != '\0'; i++)
    {
        if (isalpha((unsigned char)nom[i]))
        {
            nom[i] = (char)toupper((unsigned char)nom[i]);
            break;
        }
    }
}

/* Récupérer la date et l'heure actuelles */
void obtenir_date(char *destination, size_t taille)
{
    time_t maintenant = time(NULL);
    struct tm *temps_local = localtime(&maintenant);

    if (temps_local == NULL)
    {
        destination[0] = '\0';
        return;
    }

    strftime(destination, taille, "%d/%m/%Y %H:%M:%S", temps_local);
}

/* Lire une consommation correctement */
int lire_consommation(float *consommation)
{
    char ligne[100];
    char *fin;
    float valeur;

    if (fgets(ligne, sizeof(ligne), stdin) == NULL)
        return 0;

    supprimer_retour_ligne(ligne);

    if (ligne[0] == '\0')
        return 0;

    valeur = strtof(ligne, &fin);

    /* Vérifier qu'il n'y a rien après le nombre */
    while (isspace((unsigned char)*fin))
        fin++;

    if (*fin != '\0')
        return 0;

    /* Une consommation négative n'est pas acceptée */
    if (valeur < 0)
        return 0;

    *consommation = valeur;

    return 1;
}

int main(void)
{
    int n;
    char ligne[100];

    printf("===============================================\n");
    printf(" Systeme de Gestion de Consommation Energetique\n");
    printf("===============================================\n\n");

    /* Saisie du nombre de clients */
    while (1)
    {
        printf("Entrez le nombre de clients : ");

        if (fgets(ligne, sizeof(ligne), stdin) == NULL)
            return EXIT_FAILURE;

        char *fin;
        long valeur = strtol(ligne, &fin, 10);

        while (isspace((unsigned char)*fin))
            fin++;

        if (*fin == '\0' && valeur > 0)
        {
            n = (int)valeur;
            break;
        }

        printf("Erreur : veuillez entrer un nombre entier positif.\n\n");
    }

    /* Allocation dynamique */
    Client *clients = malloc((size_t)n * sizeof(Client));

    if (clients == NULL)
    {
        printf("Erreur : allocation memoire echouee.\n");
        return EXIT_FAILURE;
    }

    /* Saisie des clients */
    for (int i = 0; i < n; i++)
    {
        printf("\n------------- Client %d -------------\n", i + 1);

        /* Nom */
        while (1)
        {
            printf("Nom complet : ");

            if (fgets(clients[i].nom_complet,
                      sizeof(clients[i].nom_complet), stdin) == NULL)
            {
                free(clients);
                return EXIT_FAILURE;
            }

            supprimer_retour_ligne(clients[i].nom_complet);

            if (texte_valide(clients[i].nom_complet))
            {
                formater_nom(clients[i].nom_complet);
                break;
            }

            printf("Erreur : nom invalide. Utilisez uniquement des lettres et des espaces.\n");
        }

        /* Ville */
        while (1)
        {
            printf("Ville : ");

            if (fgets(clients[i].ville,
                      sizeof(clients[i].ville), stdin) == NULL)
            {
                free(clients);
                return EXIT_FAILURE;
            }

            supprimer_retour_ligne(clients[i].ville);

            if (texte_valide(clients[i].ville))
                break;

            printf("Erreur : ville invalide. Utilisez uniquement des lettres et des espaces.\n");
        }

        /* Consommation */
        while (1)
        {
            printf("Consommation (kWh) : ");

            if (lire_consommation(&clients[i].consommation_kwh))
                break;

            printf("Erreur : consommation invalide. Entrez un nombre positif, exemple : 250.5\n");
        }

        /* Date automatique */
        obtenir_date(
            clients[i].date_enregistrement,
            sizeof(clients[i].date_enregistrement));
    }

    /* Affichage du bilan */
    printf("\n\n==================== BILAN ====================\n");

    printf("%-25s %-15s %-18s %-20s\n",
           "Nom complet",
           "Ville",
           "Consommation",
           "Date d'enregistrement");

    printf("-------------------------------------------------------------------------------\n");

    for (int i = 0; i < n; i++)
    {
        printf("%-25s %-15s %-18.2f %-20s\n",
               clients[i].nom_complet,
               clients[i].ville,
               clients[i].consommation_kwh,
               clients[i].date_enregistrement);
    }

    printf("-------------------------------------------------------------------------------\n");

    /* Libération de la mémoire */
    free(clients);
    clients = NULL;

    return EXIT_SUCCESS;
}