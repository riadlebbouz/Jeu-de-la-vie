# Projet Jeu de la vie - Person B

Version de travail isolee pour la partie B (Issam). Le projet original n'est pas modifie.

## Partie B

- `Rule`, `ConwayRule`
- `Game`
- `GridLoader`, `GridWriter`
- `Renderer`, `ConsoleRenderer`
- `Application`, `main.cpp`
- `README.md`
- diagramme de sequence
- `tests/test_rule.cpp`, `tests/test_game.cpp`, `tests/test_io.cpp`
- `samples/block.txt` et `samples/invalid_*.txt`

## Dependances partagees

Le dossier `shared/` contient uniquement les fichiers de la partie A necessaires pour compiler et tester localement :

- `CellState`, `AliveState`, `DeadState`, `ObstacleState`
- `Cell`
- `Grid`
- `Neighborhood`, `BoundedNeighborhood`, `ToroidalNeighborhood`
- `GameTest`

Ne pas modifier `shared/` : ce sont les fichiers de Riad.

## Compilation

```bash
make
```

## Tests

```bash
make test
make verify
```

`make verify` doit finir par :

```text
ALL AUTOMATED CHECKS PASSED
```

## Mode console

```bash
./life-console samples/glider.txt --max 20 --toroidal
./life-console samples/blinker.txt --max 20
```

Les grilles sont ecrites dans `<nom>_out/iteration_000000.txt`, etc.

Options principales :

- `--max N`, `--iterations N`, `-n N`
- `--output DIR`
- `--toroidal`
- `--test`
- `--help`

## Documents

- `docs/Conception_Jeu_de_la_vie.docx`
- `docs/repartition_travail.docx`
- `docs/diagrams/sequence.puml`
- `docs/diagrams/sequence.png`
