# Instructions Git pour NoomEternal

## État actuel
✅ Repository Git initialisé
✅ Tous les fichiers ajoutés et commités
✅ Remote GitLab configuré

## Pour pousser sur GitLab

```bash
cd /home/student/C-System/test/noometernal-ui
git push -u origin master
```

## Pour cloner depuis GitLab (après le push)

```bash
git clone git@gitlab.com:sco-chartreux/3ics-25-26/moulin-anton/projet-c/noometernal-client.git
cd noometernal-client
make
./run.sh
```

## Commandes Git utiles

### Voir l'état
```bash
git status
```

### Ajouter des modifications
```bash
git add .
git commit -m "Description des changements"
git push
```

### Voir l'historique
```bash
git log --oneline
```

### Créer une branche
```bash
git checkout -b feature/nouvelle-fonctionnalite
```

### Fusionner une branche
```bash
git checkout master
git merge feature/nouvelle-fonctionnalite
```

## Structure du repository

Le projet est maintenant complètement configuré avec :
- Code source complet (src/main.c)
- Système de build (Makefile)
- Documentation (README.md)
- Licence (LICENSE - MIT)
- Configuration Git (.gitignore)
- Assets (doom_eternal_tower.png)
- Bibliothèques (raygui.h)
- Script de lancement (run.sh)

Tous les fichiers sont prêts à être partagés via GitLab !
