TP2 - Algorithmique avancee (Le Labyrinthe)
===========================================

Cours : 420-W31-SF - Algorithmique avancee  
Cegep de Sainte-Foy  
Date : aout 2025  
---------------------------------------------------------

Objectif du projet
------------------
Ce travail vise a maitriser l'utilisation de deux structures de donnees fondamentales, la pile (Stack) et la file (Queue), dans un contexte concret de resolution de probleme.  
Il a aussi pour but de renforcer la comprehension et l'application du concept de **recursivite** dans la resolution algorithmique.

---------------------------------------------------------

Taches principales
------------------

1. Affichage du labyrinthe  
   - Lire le labyrinthe depuis un fichier texte et l'afficher a l'ecran sous forme de grille.  
   - Modifier la methode display de la classe Maze pour afficher le contenu manuellement (sans utiliser le code du professeur).  
   - Le labyrinthe comprend un point d'entree (D), une sortie (F), des murs (*), des cases vides et des blocs numeriques.

2. Calcul du nombre minimal de deplacements  
   - Completer la methode computeNumberOfDisplacements pour calculer le nombre minimal de deplacements necessaires pour atteindre chaque case.  
   - Remplir le tableau 2D numberOfDisplacements.  
   - L'algorithme doit obligatoirement etre **recursif**.  
   - Chaque case atteignable doit contenir le nombre minimal de pas depuis le point d'entree.

3. Determination du plus court chemin vers la sortie  
   - Completer la methode getPathToExit pour reconstruire le chemin le plus court entre D et F.  
   - Utiliser la classe Stack pour empiler les blocs (Block) representant le chemin.  
   - Chaque Block contient :  
     - row : la ligne du bloc  
     - col : la colonne du bloc  
     - value : le caractere correspondant dans le labyrinthe  
   - Respecter l'ordre de priorite suivant lorsque plusieurs choix sont possibles :  
     1. Haut  
     2. Bas  
     3. Gauche  
     4. Droite  

4. Somme de tous les points caches dans le labyrinthe  
   - Completer la methode findAllPoints pour identifier les blocs contenant des points numeriques.  
   - Chaque bloc contenant des points doit etre ajoute dans la file (Queue).  
   - Utiliser une approche recursive a partir du point d'entree.  
   - Pour chaque case visitee :  
     - Verifier si elle contient un chiffre (isDigit).  
     - Ajouter le bloc dans la file si c'est le cas.  
     - Marquer la case comme visitee.  
     - Appeler la fonction recursivement vers le haut, bas, gauche, puis droite (dans cet ordre).  

---------------------------------------------------------

Contraintes et remarques
------------------------
- Les classes Stack et Queue doivent etre implementees dans leurs fichiers respectifs (Stack.cpp et Queue.cpp).  
- L'ordre de priorite dans les deplacements et la recherche est obligatoire.  
- Le projet doit compiler sans avertissement.  
- Les algorithmes de recherche et de parcours doivent etre concis, efficaces et bien documentes.  
- Il est permis d'utiliser une intelligence artificielle uniquement pour generer les **tests unitaires** des classes Stack et Queue.  
- Tout autre usage constitue un acte de plagiat selon la politique du Cegep.


---------------------------------------------------------

Technologies utilisees
----------------------
- C++  
- Programmation oriente objet  
- Recursivite  
- Structures de donnees : pile (Stack) et file (Queue)  
- Manipulation de fichiers texte  
- Tests unitaires (C++)  
- IDE : Visual Studio / VS Code  

---------------------------------------------------------

Auteur
------
Cherif Ouattara - Etudiant AEC Programmation, bases de donnees et serveurs  
Cegep de Sainte-Foy  
GitHub : https://github.com/BoOm00001  
LinkedIn : https://www.linkedin.com/in/cherif-ouattara/
