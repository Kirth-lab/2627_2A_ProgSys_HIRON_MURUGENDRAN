# 2627_2A_ProgSys_HIRON_MURUGENDRAN


# ENSEA in the Shell — TP de Programmation Système

**Auteurs :** MURUGENDRAN Kirthika, HIRON Emylie (2G2 TP1)


## Introduction

L'objectif de ce TP de synthèse est de réaliser un micro shell, nommé `enseash`, capable de lancer des commandes et d'afficher des informations sur leur exécution (code de sortie, signal, temps d'exécution).

Le travail est découpé en questions successives, chacune enrichissant la précédente. Le dépôt contient donc un dossier par question (`Q1` à `Q6`), chacun avec son fichier source `qN.c`. Les contraintes du sujet ont guidé nos choix : pas de `system`, entrées/sorties avec `read` et `write` plutôt que `printf`, et code commenté en anglais.

### Compilation et exécution

Pour compiler et exécuter le programme, nous avons utilisé le terminal de la machine virtuelle de l'École, connecté en `ssh` au terminal de l'éditeur (`VS Code` pour notre cas). Les commandes à entrer dans le terminal sont les suivantes : 
- `ssh [options] [utilisateur@]hôte [commande]` pour la connexion `ssh` à la machine virtuelle
- `gcc [qN].c` pour compiler le fichier `[qN.c]`
- `ls` pour retrouver le dossier de compilation (`a.out` dans notre cas)
- `./[Dossier de compilation]` pour exécuter le code

**Alternative** :  créer un fichier `main.c` et `main.h` et les ajouter dans l'IDE utilisé pour exécuter. 

---

## Q1 — Message d'accueil et prompt

**Fichier :** `Q1/q1.c`

Première brique du shell : l'affichage d'un message de bienvenue suivi d'un prompt simple.

- La fonction `welcoming_message()` écrit une chaîne sur la sortie standard avec `write(STDOUT_FILENO, ...)`, en vérifiant la valeur de retour (`perror` + `exit` en cas d'échec).
- Le `main` affiche trois lignes : le message d'accueil, la consigne pour quitter (`exit`) et le prompt `enseash %`.

À ce stade, le programme ne lit rien et se termine juste après l'affichage.

## Q2 — Exécution d'une commande et retour au prompt (REPL)

**Fichier :** `Q2/q2.c`

On met en place la boucle *read–eval–print* : lecture de la saisie, exécution, retour au prompt.

- La fonction `message()` factorise l'écriture d'une chaîne avec `write`.
- La saisie est lue avec `fgets` dans un buffer de 100 caractères, et le shell boucle indéfiniment en réaffichant `enseash %`.
- Pour tester la boucle, nous avons implémenté deux commandes internes : `fish` (affiche notre poisson préféré, le requin à pointes noires) et `time` (affiche la date et l'heure courantes via `time()` et `ctime()`).

> `printf` est utilisé dans `timing()` pour afficher le résultat de `ctime()`, par commodité, alors que le sujet le déconseille. Nous avons ensuite évité de l'utiliser ailleurs.

## Q3 — Sortie du shell (`exit` et Ctrl+D)

**Fichier :** `Q3/q3.c`

Cette question gère proprement la fermeture du shell.

- La lecture se fait désormais caractère par caractère avec `read(STDIN_FILENO, &var, 1)`, jusqu'au retour à la ligne.
- Si `read` renvoie `0` (fin de fichier, c'est-à-dire **Ctrl+D**), le shell affiche un message d'au revoir et quitte avec `EXIT_SUCCESS`.
- Si `read` renvoie `-1`, l'erreur est signalée avec `perror` et le programme s'arrête.
- La ligne lue est terminée par `'\0'`, puis comparée à `"exit"` avec `strcmp` : en cas d'égalité, le shell affiche `Bye Bye...` et se termine.

L'affichage du prompt `enseash % ` utilise `write`, car `printf` gère mal le caractère `%`.

## Q4 — Affichage du code de retour dans le prompt

**Fichier :** `Q4/q4.c`

Le prompt doit indiquer le résultat de la commande précédente, sous la forme `[exit:N]`.

- Les commandes internes (`fish`, `time`) retournent maintenant un entier : `0` en cas de succès, `-1` si l'écriture échoue.
- La fonction `message_but_arg()` convertit un entier en chaîne avec `snprintf`, puis l'écrit avec `write`, ce qui permet d'afficher la valeur de retour sans `printf`.
- Après chaque commande, le shell affiche `[exit:` suivi du code et de `] `.
- La commande `exit` et Ctrl+D restent gérées comme en Q3.

L'affichage des signaux (`[sign:N]`) n'est pas encore traité : il nécessitera d'exploiter le statut renvoyé par `waitpid`, ce qui n'est possible qu'avec la création de processus.

## Q5 — Mesure du temps d'exécution

**Fichier :** `Q5/q5.c`

Cette question marque le passage à un vrai shell, avec création de processus.

- **Structure du code :** découpage en fonctions (`message`, `welcome_message`, `prompt`, `read_input`) pour améliorer la lisibilité. Le buffer est protégé contre les débordements (`if (i < size - 1)`).
- **Exécution :** pour chaque ligne, le shell appelle `fork()`. Le fils exécute la commande interne correspondante (`fish`, `time`, `fortune`) ou tente de lancer le programme avec `execlp`. S'il échoue, il affiche `command not found` et quitte. Le père attend avec `waitpid`.
- **Mesure du temps :** `clock_gettime(CLOCK_MONOTONIC, ...)` est appelé avant le `fork` et après le `waitpid`, pour calculer la durée écoulée.
- **Prompt :** il affiche désormais le format `enseash [exit:N|Tms] %` grâce à la fonction `prompt()`.

Points à améliorer : le calcul de la durée n'utilise que le champ `tv_sec`, donc la précision est de l'ordre de la seconde et non de la milliseconde ; le code affiché n'est pas encore extrait du statut de `waitpid` (`WEXITSTATUS` / `WIFSIGNALED`).

## Q6 — Commande avec arguments

**Fichier :** `Q6/q6.c`

Cette question introduit les commandes avec arguments. Nous avons créé une commande interne, `fishy`, qui attend une option :

- `fishy -e` affiche un commentaire sur les pointes noires du requin,
- `fishy -k` affiche une autre réplique humoristique,
- toute autre utilisation provoque un message d'erreur indiquant la syntaxe attendue (`Invalid usage of fishy`).

La détection se fait avec `strncmp(input, "fishy", 5)`, puis la vérification manuelle des caractères de l'option. La fonction `fishy()` retourne `0` en cas de succès et `1` pour une option invalide, ce qui alimente l'affichage `[exit:N]`.

Limite connue (signalée dans le code) : après un appel à `fishy`, les autres commandes ne fonctionnent plus correctement. Nous pensons que le buffer de saisie n'est pas réinitialisé (ni terminé par `'\0'`) d'un tour de boucle à l'autre. La solution consiste à terminer proprement la chaîne lue et à remettre l'index à zéro à chaque itération. Par ailleurs, le sujet demande le lancement de vraies commandes avec arguments (`hostname -i`, par exemple), ce qui passerait par un découpage de la ligne en `argv` et un appel à `execvp`.

---

## Conclusion

Ce TP nous a permis de construire pas à pas un micro shell : affichage d'un prompt, boucle de lecture, gestion de la sortie, affichage du code de retour, puis création de processus avec `fork`, `execlp` et `waitpid`, et mesure du temps avec `clock_gettime`. Nous avons surtout manipulé les appels système bas niveau (`read`, `write`, `fork`, `exec`, `wait`), ce qui nous a fait comprendre pourquoi `printf` s'accorde mal avec eux.

Les questions 7 à 9 (redirections `<` et `>`, pipes `|`, exécution en arrière-plan avec `&`) n'ont pas été traitées. Plusieurs points restent à corriger : le calcul précis du temps (nanosecondes), l'extraction du code de sortie et des signaux, la réinitialisation du buffer de saisie et l'exécution de commandes avec arguments via `execvp`. Ces corrections seraient la suite logique du projet.