# Projet POO - Jeu de la vie

Implémentation C++17 orientée objet du jeu de la vie de Conway.

## Prérequis

Compilateur C++17. Pour l'interface graphique, SFML 2.6 ou supérieur.

Debian/Ubuntu :

```bash
sudo apt-get install libsfml-dev
```

Fedora :

```bash
sudo dnf install SFML-devel
```

## Compilation

```bash
make
```

Le projet produit :

- `life-console` : mode console, sans dépendance SFML.
- `life-gui` : mode graphique SFML, lancé directement en graphique.

Pour compiler explicitement l'interface graphique :

```bash
make gui
```

Vérification complète :

```bash
make verify
```

## Utilisation

Mode console :

```bash
./life-console samples/blinker.txt --max 20
./life-console samples/blinker.txt -n 20
```

Les grilles sont écrites dans `<nom_du_fichier>_out/iteration_000000.txt`, puis
`iteration_000001.txt`, etc. Le chemin peut être changé avec `--output DIR`.

Mode graphique :

```bash
./life-gui samples/demo.txt --delay 200 --cell-size 16
```

Commandes de l'interface graphique :

- `Espace` : pause / reprise
- `Flèche haut` / `Flèche bas` : vitesse
- `R` : une itération manuelle pendant la pause
- `Échap` : quitter

Options principales :

- `--console` : force le mode console
- `--gui` : force le mode graphique
- `--max N`, `--iterations N` ou `-n N` : nombre maximal d'itérations, 1000 par défaut
- `--toroidal` : active le voisinage torique
- `--test` : lance les tests unitaires intégrés
- `--help` : affiche l'aide

## Format d'entrée

La première ligne contient le nombre de lignes et le nombre de colonnes.
Les valeurs possibles sont :

- `0` : cellule morte
- `1` : cellule vivante
- `2` : obstacle vivant (extension)
- `3` : obstacle mort (extension)

Exemple :

```text
5 10
0 0 1 0 0 0 0 0 0 0
0 0 0 1 0 0 0 0 0 0
0 1 1 1 0 0 0 0 0 0
0 0 0 0 0 0 0 0 0 0
0 0 0 0 0 0 0 0 0 0
```

## Conception

Les responsabilités sont séparées :

- `Application` parse la ligne de commande et assemble les objets.
- `Game` orchestre les itérations et décide de l'arrêt.
- `Grid` et `Cell` représentent le modèle.
- `CellState` est une hiérarchie polymorphe des états.
- `Rule` est une hiérarchie indépendante pour les règles d'évolution.
- `Neighborhood` permet de changer le voisinage, borné ou torique.
- `Renderer` est l'interface commune des affichages.
- `ConsoleRenderer` et `SFMLRenderer` adaptent la sortie sans modifier la logique.
- `GridLoader` et `GridWriter` gèrent les fichiers.
- `GameTest` contient les tests unitaires.

Diagrammes :

- Sources PlantUML : `docs/diagrams/*.puml`
- Images PNG : `docs/diagrams/class.png`, `activity.png`, `sequence.png`
- Dossier de conception Word final : `docs/Conception_Jeu_de_la_vie.docx`
- Répartition du travail Word finale : `docs/repartition_travail.docx`

Les images peuvent être régénérées avec :

```bash
python3 docs/diagrams/generate_diagrams.py
```
