# NoomEternal - Coin Strip Arena

Un jeu multijoueur basé sur le jeu classique "Coin Strip" avec une esthétique inspirée de DOOM Eternal.

## 🎮 Description

NoomEternal est un jeu de stratégie en tour par tour où deux joueurs s'affrontent sur un plateau de 12 cases avec 5 pièces. Le but est de forcer l'adversaire à prendre la dernière pièce.

### Règles du jeu
- 12 cases avec 5 pièces initialement placées
- À votre tour, choisissez une case vide pour déplacer la pièce à sa droite
- Les pièces ne peuvent se déplacer que vers la gauche
- Les pièces ne peuvent pas sauter par-dessus d'autres pièces
- Le joueur qui prend la dernière pièce perd la partie

## 🔥 Fonctionnalités

- **Interface DOOM Eternal** : Design sombre avec des thèmes rouges infernaux et oranges brûlants
- **Système de progression** : Niveaux, XP, et monnaie "Souls"
- **Boutique de skins** : 6 apparences de pièces démoniaques à débloquer
- **Écrans multiples** : 
  - HOME : Menu principal avec statistiques du joueur
  - SHOP : Boutique de skins de pièces
  - LOADING : Écran de chargement animé
  - GAME : Plateau de jeu principal
  - VICTORY : Écran de victoire avec récompenses
  - GAMEOVER : Écran de défaite

## 🛠️ Prérequis

- **Fedora/RHEL/CentOS** :
  ```bash
  sudo dnf install raylib raylib-devel gcc make
  ```

- **Ubuntu/Debian** :
  ```bash
  sudo apt install libraylib-dev gcc make
  ```

- **Arch Linux** :
  ```bash
  sudo pacman -S raylib gcc make
  ```

## 📦 Installation

1. Clonez le projet :
   ```bash
   git clone git@gitlab.com:sco-chartreux/3ics-25-26/moulin-anton/projet-c/noometernal-client.git
   cd noometernal-client
   ```

2. Téléchargez raygui (inclus dans le projet mais peut être mis à jour) :
   ```bash
   curl -L https://raw.githubusercontent.com/raysan5/raygui/master/src/raygui.h -o include/raygui.h
   ```

3. Compilez le projet :
   ```bash
   make
   ```

## 🚀 Utilisation

### Compilation
```bash
make              # Compile le projet
make clean        # Nettoie les fichiers de build
make run          # Compile et exécute
```

### Exécution directe
```bash
./build/noometernal
```

Ou avec le script helper :
```bash
./run.sh
```

## 📁 Structure du projet

```
noometernal-ui/
├── src/
│   └── main.c           # Code principal du jeu
├── include/
│   └── raygui.h         # Bibliothèque GUI (raysan5)
├── assets/
│   └── doom_eternal_tower.png  # Image de fond
├── build/               # Fichiers compilés (généré)
│   └── noometernal      # Exécutable
├── Makefile             # Configuration de build
├── run.sh               # Script de lancement
├── .gitignore           # Fichiers ignorés par git
└── README.md            # Ce fichier
```

## 🎨 Contrôles

- **Menu HOME** :
  - Cliquez sur "SHOP" pour accéder à la boutique
  - Cliquez sur "PLAY" pour lancer une partie

- **Boutique** :
  - Cliquez sur les boutons sous les pièces pour les acheter/sélectionner
  - Utilisez "BACK" pour retourner au menu

- **Jeu** :
  - Cliquez sur une case vide pour déplacer la pièce à sa droite
  - "UNDO" : Annuler le dernier coup
  - "RESTART" : Recommencer la partie
  - "QUIT" : Retourner au menu

## 🔧 Développement

### Technologies utilisées
- **Langage** : C (C99)
- **Graphisme** : raylib 5.5
- **GUI** : raygui (single-header)
- **Build** : GNU Make
- **Compilateur** : GCC

### Architecture du code
- Système d'écrans avec enum `GameScreen`
- Structure `PlayerData` pour les données du joueur
- Boucle de rendu principale avec switch/case
- Gestion d'état pour la progression et les achats

## 📝 TODO / Roadmap

- [ ] Implémentation de la logique du jeu Coin Strip
- [ ] Système multijoueur en réseau (TCP/IP)
- [ ] IA pour jouer contre l'ordinateur
- [ ] Sauvegarde de la progression
- [ ] Effets sonores et musique
- [ ] Animations des pièces
- [ ] Système de classement/leaderboard
- [ ] Plus de skins de pièces

## 👥 Auteur

**Anton Moulin**  
Projet C - 3ICS 2025-2026  
École des Chartreux

## 📜 Licence

MIT License - Voir fichier LICENSE

## 🙏 Remerciements

- [raylib](https://www.raylib.com/) - Framework graphique
- [raygui](https://github.com/raysan5/raygui) - Bibliothèque GUI
- DOOM Eternal - Inspiration visuelle
