# README

## Fonctionnalités principales

- Grille 5×5 composée d’entités indépendantes
- Gestion des états des cellules :
  - Unplanted (vide)
  - Seeded (graine)
  - Flowered (fleur)
- Système de tours :
  - une seule action par tour
  - touche Espace pour terminer le tour
- Système de vent :
  - 8 directions possibles
  - sélection aléatoire sans répétition
  - propagation des graines à partir des fleurs
- Condition de victoire :
  - après 7 tours
  - victoire si toutes les cellules sont occupées
  - sinon défaite
  - interactions désactivées après la fin

## Graphismes

- Tous les éléments sont représentés par des rectangles SDL3
- Codes de couleur :
  - blanc : vide
  - vert clair : graine
  - vert foncé : fleur
- Interface du vent :
  - direction non utilisée : claire
  - direction utilisée : foncée
  - dernière direction : surlignée

## Structure et conception

- Architecture basée sur le modèle Entity-Component
- Composants principaux :
  - TransformComponent : position
  - RectangleRenderComponent : affichage
  - CellComponent : logique
- Gestion d’état simple pour les cellules
- Classe Game centralise la logique : tours, vent, fin de partie
- Séparation entre logique et affichage

## Débogage

- Correction des actions multiples dans un même tour
- Blocage de la fin de tour sans action
- Suppression des répétitions de vent
- Correction de la propagation des graines
- Désactivation des interactions après la fin

## Utilisation de l’IA

ChatGPT a été utilisé comme outil d’assistance pour :

- Clarifier certaines idées de conception
- Proposer des améliorations de logique
- Aider à la représentation de l’interface du vent
- Assister dans la révision et l’intégration du code
- Aider à structurer et améliorer la clarté du README et des explications du projet

Le contenu généré a été compris, modifié et adapté au projet.
