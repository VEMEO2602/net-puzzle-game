# 🧩 Net — Projet de Jeu de Logique (LIFPROJET)
👋 Salut ! On est une équipe de 3 étudiants en informatique :

👨‍💻 Dao Quang Bach

👨‍💻 Nguyen Thanh Trung

👨‍💻 Pham Sy Phuc

Pour ce projet, on a décidé de s’attaquer à une adaptation du jeu Net, un puzzle de logique inspiré de la collection de Simon Tatham. Le principe est simple à comprendre, mais pas toujours facile à résoudre 😅

## 🎯 Objectif du Jeu
Le jeu se déroule sur une grille 5x5 où chaque case peut contenir une pièce (câble, tuyau, etc.). Ces pièces ont des formes différentes (terminaison, segment, coin, té) et peuvent être tournées dans les quatre directions (N, E, S, W).
🌀 Le but est de faire tourner les pièces pour que toutes les connexions s’emboîtent parfaitement et forment un réseau cohérent.

💡 Dans notre version, on a modifié deux règles par rapport au jeu original :

✅ On autorise les cases vides

🔁 Les boucles sont maintenant permises (plus besoin d’un graphe acyclique)

🧱 Architecture du Projet
On a construit une bibliothèque C nommée libgame.a qui regroupe toute la logique du jeu. Elle est divisée en plusieurs fichiers d’en-tête :

game.h — Fonctions de base du jeu

game_aux.h — Fonctions utilitaires et auxiliaires

game_ext.h — Fonctions étendues (ex : solution automatique, vérifications avancées)

À partir de cette lib, on a développé plusieurs programmes :

🖥️ game_text : pour jouer dans le terminal avec une interface texte

🧪 game_test : pour tester chaque fonction de la lib (test unitaire)

🧠 game_solve : qui calcule la solution d’une grille automatiquement

🎮 game_sdl : une version graphique et interactive basée sur SDL2

⚙️ Politique d’Erreur
Pour simplifier le développement, on suppose que toutes les fonctions de la bibliothèque sont appelées avec des arguments valides. En cas d’erreur, on utilise assert() pour détecter les anomalies pendant le mode DEBUG.

🛠️ Cela nous aide à repérer rapidement les bugs sans alourdir le code en production.

💬 En Résumé
C’était un projet super formateur qui nous a permis de :

mieux comprendre la gestion des structures de données en C 🧠

mettre en place une architecture modulaire et propre 📦

manipuler une interface graphique avec SDL2 🎨

bosser en équipe de manière efficace 🤝

Merci de nous avoir lus, et bon jeu ! 😄