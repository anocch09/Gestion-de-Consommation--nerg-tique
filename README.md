# Système de Gestion de Consommation Énergétique

## Description

Ce projet est un programme en langage C permettant de gérer les données de consommation électrique mensuelle d'un ensemble de clients.

Le programme demande le nombre de clients à enregistrer, alloue dynamiquement la mémoire nécessaire, saisit les informations de chaque client, enregistre automatiquement la date et l'heure de saisie, puis affiche un bilan récapitulatif.

Ce projet a été réalisé dans le cadre des travaux pratiques de **Programmation en langage C**.

## Objectifs

Le programme met en pratique les bibliothèques standard suivantes :

- `<stdio.h>` : entrées et sorties.
- `<stdlib.h>` : allocation et libération dynamique de mémoire avec `malloc()` et `free()`.
- `<string.h>` : manipulation des chaînes de caractères.
- `<time.h>` : récupération et formatage de la date et de l'heure.
- `<ctype.h>` : traitement des caractères et mise en majuscule de la première lettre du nom.

## Structure de données

Le programme utilise une structure `Client` contenant :

| Champ | Type | Description |
|---|---|---|
| `nom_complet` | `char[51]` | Nom complet du client |
| `ville` | `char[31]` | Ville du client |
| `consommation_kwh` | `float` | Consommation électrique en kWh |
| `date_enregistrement` | `char[26]` | Date et heure de l'enregistrement |

## Fonctionnement

1. L'utilisateur saisit le nombre de clients `N`.
2. Le programme alloue dynamiquement un tableau de `N` clients avec `malloc()`.
3. Pour chaque client :
   - saisie du nom complet ;
   - mise en majuscule de la première lettre du nom ;
   - saisie de la ville ;
   - saisie de la consommation en kWh ;
   - génération automatique de la date et de l'heure actuelles.
4. Le programme affiche un bilan sous forme de tableau.
5. La mémoire utilisée est libérée avec `free()` avant la fin du programme.

## Compilation avec GCC

Depuis le dossier du projet :

```bash
gcc -Wall -Wextra -std=c11 src/main.c -o gestion_consommation
```

## Exécution

### Windows PowerShell

```powershell
.\gestion_consommation.exe
```

### Linux / macOS

```bash
./gestion_consommation
```

## Exemple

```text
=== Systeme de Gestion de Consommation Energetique ===

Entrez le nombre de clients : 2

--- Client 1 ---
Nom complet : anass chafei
Ville : Rabat
Consommation (kWh) : 245.5

--- Client 2 ---
Nom complet : Sara Alaoui
Ville : Casablanca
Consommation (kWh) : 310

==================== BILAN ====================
Nom complet               Ville           Consommation       Date d'enregistrement
-------------------------------------------------------------------------------
Anass chafei              Rabat           245.50             02/12/2026 22:00:00
Sara Alaoui               Casablanca      310.00             02/12/2026 22:00:05
================================================
```

> La date et l'heure affichées dans l'exemple sont données à titre illustratif et sont générées automatiquement par le programme lors de l'exécution.

## Gestion de la mémoire

La mémoire du tableau de clients est allouée dynamiquement avec :

```c
malloc()
```

L'allocation est vérifiée avant utilisation. À la fin du programme, la mémoire est libérée avec :

```c
free()
```

## Auteur

Projet réalisé dans le cadre des travaux pratiques de Programmation en langage C.
