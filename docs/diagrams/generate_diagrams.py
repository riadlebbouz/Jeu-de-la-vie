from pathlib import Path
import math

from PIL import Image, ImageDraw, ImageFont

OUT = Path(__file__).resolve().parent
FONT_PATH = Path('/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf')
BOLD_PATH = Path('/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf')


def font(size, bold=False):
    path = BOLD_PATH if bold and BOLD_PATH.exists() else FONT_PATH
    if path.exists():
        return ImageFont.truetype(str(path), size)
    return ImageFont.load_default()


def arrow(draw, start, end, color=(40, 40, 50), width=2, dashed=False):
    x1, y1 = start
    x2, y2 = end
    if dashed:
        length = 10
        dx = x2 - x1
        dy = y2 - y1
        total = max(1, int((dx * dx + dy * dy) ** 0.5))
        for i in range(0, total, length * 2):
            t1 = i / total
            t2 = min(total, i + length) / total
            draw.line((x1 + dx * t1, y1 + dy * t1, x1 + dx * t2, y1 + dy * t2), fill=color, width=width)
    else:
        draw.line((x1, y1, x2, y2), fill=color, width=width)
    angle = math.atan2(y2 - y1, x2 - x1)
    size = 9
    p1 = (x2 - size * math.cos(angle - 0.5), y2 - size * math.sin(angle - 0.5))
    p2 = (x2 - size * math.cos(angle + 0.5), y2 - size * math.sin(angle + 0.5))
    draw.polygon([(x2, y2), p1, p2], fill=color)


def routed_arrow(draw, points, color=(40, 40, 50), width=2, dashed=False):
    for start, end in zip(points, points[1:-1]):
        draw.line((start[0], start[1], end[0], end[1]), fill=color, width=width)
    arrow(draw, points[-2], points[-1], color=color, width=width, dashed=dashed)


def box(draw, xy, title, lines=(), fill=(255, 244, 190), outline=(60, 60, 70), radius=8):
    x1, y1, x2, y2 = xy
    draw.rounded_rectangle(xy, radius=radius, fill=fill, outline=outline, width=2)
    draw.text((x1 + 8, y1 + 6), title, font=font(14, True), fill=(20, 20, 30))
    y = y1 + 28
    for line in lines:
        draw.text((x1 + 8, y), line, font=font(11), fill=(30, 30, 40))
        y += 16


def multi_box(draw, xy, lines, fill=(255, 230, 160), outline=(60, 70, 85)):
    x1, y1, x2, y2 = xy
    draw.rounded_rectangle(xy, radius=14, fill=fill, outline=outline, width=2)
    for index, line in enumerate(lines):
        draw.text((x1 + 16, y1 + 10 + index * 19), line,
                  font=font(13 if index == 0 else 12, index == 0), fill=(25, 30, 40))


def diamond(draw, cx, cy, w, h, text, fill=(205, 225, 245)):
    points = [(cx, cy - h // 2), (cx + w // 2, cy), (cx, cy + h // 2), (cx - w // 2, cy)]
    draw.polygon(points, fill=fill, outline=(50, 70, 100))
    draw.line(points + [points[0]], fill=(50, 70, 100), width=2)
    used_font = font(12, True)
    bbox = draw.textbbox((0, 0), text, font=used_font)
    draw.text((cx - (bbox[2] - bbox[0]) / 2, cy - (bbox[3] - bbox[1]) / 2 - 2),
              text, font=used_font, fill=(20, 30, 50))


def package(draw, xy, title):
    x1, y1, x2, y2 = xy
    draw.rounded_rectangle(xy, radius=12, fill=(248, 250, 252), outline=(120, 130, 145), width=2)
    draw.text((x1 + 14, y1 + 8), title, font=font(15, True), fill=(70, 80, 95))


def class_diagram():
    img = Image.new('RGB', (3200, 1900), 'white')
    d = ImageDraw.Draw(img)
    d.text((40, 20), 'Diagramme de classes - Jeu de la vie (version finale)', font=font(24, True), fill=(20, 30, 50))

    package(d, (40, 80, 2360, 1300), 'Logique metier')
    package(d, (2400, 80, 3160, 500), 'Entrees / Sorties')
    package(d, (2400, 540, 3160, 1300), 'Affichage')
    package(d, (40, 1340, 2360, 1840), 'Hors paquets')

    def place(x1, y1, width, title, lines, fill=(255, 244, 190)):
        x2 = x1 + width
        y2 = y1 + 36 + len(lines) * 16
        box(d, (x1, y1, x2, y2), title, lines, fill)
        return x1, y1, x2, y2

    place(70, 120, 560, 'Game', [
        '- grid : Grid',
        '- rule : unique_ptr<Rule>',
        '- iteration, maxIterations : int',
        '- lastChanged : bool',
        '+ Game(grid, rule, max)',
        '+ step() : bool',
        '+ run(renderer) : void',
        '+ isFinished() : bool',
        '+ getGrid() : const Grid&',
        '+ grid() : const Grid&',
        '+ getIteration() : int',
    ])
    place(680, 120, 660, 'Grid', [
        '- rows : std::size_t',
        '- cols : std::size_t',
        '- cells : vector<Cell>',
        '- neighborhood : unique_ptr<Neighborhood>',
        '+ Grid(rows, cols, neighborhood)',
        '+ getRows() : std::size_t',
        '+ getCols() : std::size_t',
        '+ rows() : std::size_t',
        '+ cols() : std::size_t',
        '+ at(r, c) : Cell&',
        '+ isAlive(r, c) : bool',
        '+ setCell(r, c, unique_ptr<CellState>)',
        '+ setNeighborhood(unique_ptr<Neighborhood>)',
        '+ countAliveNeighbors(r, c) : int',
        '+ nextGeneration(rule) : Grid',
        '+ operator==(other) : bool',
        '+ operator!=(other) : bool',
    ])
    place(1400, 120, 560, 'Cell', [
        '- state : unique_ptr<CellState>',
        '+ Cell(unique_ptr<CellState>)',
        '+ state() : const CellState&',
        '+ isAlive() : bool',
        '+ isFixed() : bool',
        '+ setState(unique_ptr<CellState>)',
        '+ nextState(rule, n) : unique_ptr<CellState>',
    ])
    place(70, 450, 560, 'Rule', [
        '+ nextState(alive, n) : bool = 0',
        '+ clone() : unique_ptr<Rule> = 0',
    ], (205, 225, 245))
    place(680, 450, 560, 'CellState', [
        '+ isAlive() : bool = 0',
        '+ isFixed() : bool',
        '+ code() : int = 0',
        '+ clone() : unique_ptr<CellState> = 0',
    ], (205, 225, 245))
    place(1400, 450, 600, 'Neighborhood', [
        '+ neighbors(r, c, rows, cols) : vector<Position> = 0',
        '+ clone() : unique_ptr<Neighborhood> = 0',
    ], (205, 225, 245))
    place(70, 650, 400, 'ConwayRule', [
        '+ nextState(alive, n) : bool',
        '+ clone() : unique_ptr<Rule>',
    ])
    place(680, 650, 340, 'DeadState', [
        '+ isAlive(): false',
        '+ code(): int',
        '+ clone()',
    ])
    place(1060, 650, 340, 'AliveState', [
        '+ isAlive(): true',
        '+ code(): int',
        '+ clone()',
    ])
    place(1440, 650, 380, 'ObstacleState', [
        '- alive : bool',
        '+ isFixed(): true',
        '+ code(): int',
        '+ clone()',
    ])
    place(680, 850, 400, 'BoundedNeighborhood', [
        '+ neighbors(r, c, rows, cols)',
        '+ clone() : unique_ptr<Neighborhood>',
    ])
    place(1120, 850, 400, 'ToroidalNeighborhood', [
        '+ neighbors(r, c, rows, cols)',
        '+ clone() : unique_ptr<Neighborhood>',
    ])
    place(2440, 120, 340, 'GridLoader <<utility>>', [
        '+ load(path) : Grid {static}',
        '+ load(stream) : Grid {static}',
    ])
    place(2810, 120, 340, 'GridWriter <<utility>>', [
        '+ write(grid, path) {static}',
        '+ write(grid, stream) {static}',
    ])
    place(2440, 540, 340, 'Renderer', [
        '+ render(grid, iteration) : void = 0',
        '+ isRunning() : bool = 0',
        '+ shouldStep() : bool',
    ], (205, 225, 245))
    place(2810, 540, 340, 'ConsoleRenderer', [
        '- outputDirectory : path',
        '+ ConsoleRenderer(outputDirectory)',
        '+ render(grid, iteration) : void',
        '+ isRunning() : true',
        '+ outputDirectory() : const path&',
    ])
    place(2810, 760, 340, 'SFMLRenderer', [
        '- cellSize : std::size_t',
        '- delay : sf::Time',
        '- paused : bool',
        '- manualStep : bool',
        '- window : unique_ptr<sf::RenderWindow>',
        '+ SFMLRenderer(cellSize, delay)',
        '+ render(grid, iteration) : void',
        '+ isRunning() : bool',
        '+ shouldStep() : bool',
    ])
    place(70, 1380, 600, 'Application', [
        '+ run(argc, argv) : int',
        'parse CLI, choisit le Renderer',
    ])
    place(720, 1380, 600, 'GameTest <<utility>>', [
        '+ check(initial, iterations, expected) {static}',
        '+ runAllUnitTests(output) : bool {static}',
    ])

    arrow(d, (630, 200), (680, 200))
    d.text((635, 175), '1', font=font(11), fill=(70, 70, 90))
    arrow(d, (1340, 200), (1400, 200))
    d.text((1345, 175), '1..*', font=font(11), fill=(70, 70, 90))
    arrow(d, (1680, 268), (1680, 450))
    d.text((1690, 350), '1', font=font(11), fill=(70, 70, 90))
    routed_arrow(d, [(70, 250), (30, 250), (30, 480), (70, 480)], dashed=True)
    d.text((35, 330), 'rule', font=font(11), fill=(70, 70, 90))
    routed_arrow(d, [(1010, 396), (1010, 425), (630, 425), (630, 480)], dashed=True)
    d.text((640, 405), 'nextGeneration(rule)', font=font(11), fill=(70, 70, 90))
    arrow(d, (1010, 396), (1700, 450))
    d.text((1230, 410), '1', font=font(11), fill=(70, 70, 90))
    routed_arrow(d, [(1500, 120), (1500, 95), (640, 95), (640, 480), (630, 480)], dashed=True)
    d.text((700, 100), 'nextState(rule)', font=font(11), fill=(70, 70, 90))
    routed_arrow(d, [(600, 316), (650, 316), (650, 610), (2440, 610)], dashed=True)
    d.text((900, 585), 'run(renderer)', font=font(11), fill=(70, 70, 90))
    arrow(d, (850, 650), (850, 566), dashed=True)
    arrow(d, (1230, 650), (1100, 566), dashed=True)
    arrow(d, (1630, 650), (1200, 566), dashed=True)
    arrow(d, (270, 650), (270, 518), dashed=True)
    routed_arrow(d, [(880, 850), (880, 830), (2060, 830), (2060, 520), (2000, 520)], dashed=True)
    routed_arrow(d, [(1320, 850), (1320, 810), (2080, 810), (2080, 540), (2000, 540)], dashed=True)
    arrow(d, (2810, 600), (2780, 600), dashed=True)
    routed_arrow(d, [(2980, 760), (2980, 740), (2610, 740), (2610, 608)], dashed=True)
    routed_arrow(d, [(2440, 150), (2380, 150), (2380, 100), (1300, 100), (1300, 120)], dashed=True)
    routed_arrow(d, [(2980, 180), (2980, 540)], dashed=True)
    routed_arrow(d, [(670, 1400), (2380, 1400), (2380, 180), (2440, 180)], dashed=True)
    routed_arrow(d, [(70, 1400), (30, 1400), (30, 300), (70, 300)], dashed=True)
    routed_arrow(d, [(670, 1450), (2380, 1450), (2380, 620), (2440, 620)], dashed=True)
    routed_arrow(d, [(720, 1420), (660, 1420), (660, 330), (630, 330)], dashed=True)

    d.text((70, 1560), 'Fleches tirees : dependance ou heritage | fleches pleines : association ou composition',
           font=font(14), fill=(70, 70, 80))
    d.text((70, 1595), 'unique_ptr : Game->Rule | Grid->Neighborhood | Cell->CellState | SFMLRenderer->RenderWindow',
           font=font(14), fill=(70, 70, 80))
    d.text((70, 1630), 'Grid->Rule : nextGeneration(rule) | rows/cols utilisent std::size_t',
           font=font(14), fill=(70, 70, 80))
    img.save(OUT / 'class.png')


def activity_diagram():
    img = Image.new('RGB', (1700, 2000), 'white')
    d = ImageDraw.Draw(img)
    d.text((40, 20), 'Diagramme d activite - lancement, simulation, arret', font=font(24, True), fill=(20, 30, 50))

    def rounded(x1, y1, x2, y2, text, fill=(255, 244, 190)):
        d.rounded_rectangle((x1, y1, x2, y2), radius=14, fill=fill, outline=(60, 70, 85), width=2)
        d.text((x1 + 16, y1 + 12), text, font=font(13, True), fill=(25, 30, 40))

    d.ellipse((80, 80, 200, 140), fill=(210, 240, 210), outline=(50, 100, 60), width=2)
    d.text((110, 98), 'Debut', font=font(14, True), fill=(20, 60, 30))
    rounded(270, 80, 640, 140, 'Lire les arguments (CLI)')
    arrow(d, (200, 110), (270, 110))
    diamond(d, 770, 110, 180, 90, 'Valides ?')
    arrow(d, (640, 110), (680, 110))
    d.rounded_rectangle((900, 70, 1220, 150), radius=10, fill=(255, 215, 220), outline=(150, 50, 60), width=2)
    d.text((920, 88), 'Afficher usage / erreur', font=font(13, True), fill=(120, 30, 40))
    d.text((920, 112), 'et quitter (code 1)', font=font(13), fill=(120, 30, 40))
    arrow(d, (860, 110), (900, 110))

    rounded(270, 240, 640, 300, 'Charger grille (GridLoader)')
    arrow(d, (770, 155), (455, 240))
    diamond(d, 770, 270, 180, 90, 'Valide ?')
    arrow(d, (640, 270), (680, 270))
    arrow(d, (860, 270), (900, 270))
    d.rounded_rectangle((900, 230, 1220, 310), radius=10, fill=(255, 215, 220), outline=(150, 50, 60), width=2)
    d.text((920, 250), 'Afficher erreur', font=font(13, True), fill=(120, 30, 40))
    d.text((920, 274), 'et quitter (code 1)', font=font(13), fill=(120, 30, 40))

    rounded(270, 390, 640, 450, 'Creer Game (grille, regle, max)')
    arrow(d, (770, 315), (455, 390))
    diamond(d, 770, 420, 180, 90, 'Mode ?')
    arrow(d, (640, 420), (680, 420))

    rounded(170, 520, 600, 580, 'Choisir ConsoleRenderer (pas de dossier)', (230, 235, 255))
    rounded(750, 520, 1180, 580, 'Choisir SFMLRenderer (pas de fenetre)', (230, 235, 255))
    d.text((330, 492), 'console', font=font(12), fill=(60, 60, 80))
    d.text((930, 492), 'graphique', font=font(12), fill=(60, 60, 80))
    arrow(d, (720, 420), (385, 520))
    arrow(d, (820, 420), (965, 520))

    multi_box(d, (450, 650, 1050, 730), [
        'render() initial : premiere creation des ressources',
        'console : dossier _out | graphique : fenetre SFML',
    ])
    d.line((385, 580, 385, 620, 750, 620, 750, 650), fill=(60, 70, 90), width=2)
    d.line((965, 580, 965, 620, 850, 620, 850, 650), fill=(60, 70, 90), width=2)
    arrow(d, (750, 620), (750, 650))
    d.text((760, 628), 'premier render()', font=font(11), fill=(60, 70, 90))

    diamond(d, 800, 800, 320, 100, '!isFinished() && isRunning() ?')
    arrow(d, (750, 730), (800, 750))
    d.text((815, 762), 'oui', font=font(12), fill=(40, 70, 40))
    diamond(d, 800, 940, 240, 90, 'shouldStep() ?')
    arrow(d, (800, 850), (800, 895))

    multi_box(d, (600, 1070, 1050, 1150), [
        'step() : nextGeneration(rule) et comparaison',
        'remplacer grille, iteration++',
    ])
    arrow(d, (800, 985), (800, 1070))
    d.text((815, 1000), 'oui', font=font(12), fill=(40, 70, 40))
    rounded(1150, 900, 1550, 970, 'render(): etat courant', (255, 230, 160))
    arrow(d, (920, 940), (1150, 940))
    d.text((1020, 910), 'non', font=font(12), fill=(120, 40, 40))

    diamond(d, 800, 1220, 240, 90, 'grille changee ?')
    arrow(d, (800, 1150), (800, 1175))
    rounded(600, 1340, 1050, 1410, 'render(): etat courant', (255, 230, 160))
    arrow(d, (800, 1265), (800, 1340))
    d.text((815, 1280), 'oui', font=font(12), fill=(40, 70, 40))
    multi_box(d, (600, 1510, 1050, 1590), [
        'render(): etat final uniquement sur !step()',
        'grille stable, puis break',
    ], (255, 215, 220), (150, 50, 60))
    routed_arrow(d, [(800, 1265), (560, 1265), (560, 1550), (600, 1550)])
    d.text((620, 1290), 'non', font=font(12), fill=(120, 40, 40))

    d.line((1050, 1375, 1450, 1375, 1450, 800, 960, 800), fill=(60, 70, 90), width=2)
    arrow(d, (1450, 800), (960, 800))
    d.line((1550, 935, 1600, 935, 1600, 800, 960, 800), fill=(60, 70, 90), width=2)
    arrow(d, (1600, 800), (960, 800))
    d.text((1350, 810), 'boucle', font=font(12), fill=(60, 70, 90))

    multi_box(d, (150, 1180, 520, 1270), [
        'Conditions d arret',
        'stable | max iterations | fenetre fermee',
    ], (230, 235, 255), (60, 70, 85))

    diamond(d, 800, 1680, 280, 100, 'mode console ?')
    d.line((640, 800, 120, 800, 120, 1680, 660, 1680), fill=(60, 70, 90), width=2)
    arrow(d, (120, 1680), (660, 1680))
    d.text((150, 1580), 'non / break', font=font(12), fill=(120, 40, 40))
    d.line((600, 1550, 120, 1550, 120, 1680), fill=(60, 70, 90), width=2)

    rounded(600, 1810, 1050, 1880, 'afficher chemin de sortie uniquement', (230, 235, 255))
    arrow(d, (800, 1730), (800, 1810))
    d.text((815, 1750), 'oui', font=font(12), fill=(40, 70, 40))
    d.ellipse((1320, 1810, 1450, 1880), fill=(210, 240, 210), outline=(50, 100, 60), width=2)
    d.text((1342, 1828), 'Fin (code 0)', font=font(13, True), fill=(20, 60, 30))
    arrow(d, (1050, 1845), (1320, 1845))
    routed_arrow(d, [(940, 1680), (1385, 1680), (1385, 1810)])
    d.text((1180, 1700), 'non', font=font(12), fill=(120, 40, 40))

    d.text((40, 1930), 'console : aucun compteur d iterations ni motif d arret affiche',
           font=font(14), fill=(70, 70, 80))
    img.save(OUT / 'activity.png')


def sequence_diagram():
    img = Image.new('RGB', (2600, 1950), 'white')
    d = ImageDraw.Draw(img)
    d.text((40, 20), 'Diagramme de sequence - lancement et iterations', font=font(24, True), fill=(20, 30, 50))

    names = ['User', 'main', 'Application', 'GridLoader', 'Game', 'Grid', 'Cell', 'CellState', 'Rule', 'Renderer']
    xs = [130 + index * 240 for index in range(len(names))]
    for x, name in zip(xs, names):
        d.rounded_rectangle((x - 95, 80, x + 95, 125), radius=8, fill=(205, 225, 245), outline=(50, 70, 100), width=2)
        d.text((x - 88, 92), name, font=font(13, True), fill=(20, 30, 50))
        for y in range(125, 1830, 12):
            d.line((x, y, x, y + 6), fill=(150, 160, 175), width=1)

    messages = [
        (0, 1, 165, '1. ./life-gui samples/demo.txt (ou ./life-console samples/demo.txt)'),
        (1, 2, 215, '2. run(argc, argv)'),
        (2, 3, 265, '3. load(path)'),
        (3, 2, 315, '4. Grid'),
        (2, 4, 365, '5. Game(Grid, ConwayRule, maxIterations)'),
        (2, 4, 415, '6. run(renderer)'),
        (4, 9, 465, '7. render(grid, iteration)'),
        (4, 4, 515, '8. while !isFinished() && isRunning()'),
        (4, 9, 565, '9. isRunning()'),
        (9, 4, 615, '10. true (window open / console)'),
        (4, 9, 665, '11. shouldStep()'),
        (9, 4, 715, '12. true'),
        (4, 4, 765, '13. step()'),
        (4, 5, 815, '14. nextGeneration(rule)'),
        (5, 6, 865, '15. nextState(rule, aliveNeighbors)'),
        (6, 7, 915, '16. isFixed()'),
        (7, 6, 965, '17. false'),
        (6, 7, 1015, '18. isAlive()'),
        (7, 6, 1065, '19. alive'),
        (6, 8, 1115, '20. nextState(alive, aliveNeighbors)'),
        (8, 6, 1165, '21. bool'),
        (6, 5, 1215, '22. unique_ptr<CellState>'),
        (5, 4, 1265, '23. new Grid'),
        (4, 5, 1315, '24. operator==(new Grid)'),
        (5, 4, 1365, '25. changed or not'),
        (4, 4, 1415, '26. replace grid, iteration++'),
        (4, 9, 1465, '27. render(grid, iteration)'),
        (4, 4, 1515, '28. if !step() : stable grid'),
        (4, 9, 1565, '29. render(grid, iteration) final'),
        (4, 2, 1615, '30. end of Game::run()'),
        (2, 1, 1665, '31. return 0'),
        (1, 0, 1715, '32. return code 0'),
    ]
    label_font = font(11)
    for src, dst, y, label in messages:
        color = (40, 60, 90)
        arrow(d, (xs[src], y), (xs[dst], y), color=color, width=2, dashed=(src > dst))
        mid = (xs[src] + xs[dst]) // 2
        bbox = d.textbbox((0, 0), label, font=label_font)
        width = bbox[2] - bbox[0]
        d.rectangle((mid - width / 2 - 6, y - 13, mid + width / 2 + 6, y + 3), fill='white')
        d.text((mid - width / 2, y - 14), label, font=label_font, fill=(30, 40, 60))

    d.rectangle((750, 490, 2470, 1600), outline=(110, 130, 160), width=2)
    d.text((765, 498), 'loop : tant que !isFinished() et isRunning()', font=font(12, True), fill=(70, 90, 120))
    d.rectangle((1160, 840, 1900, 1245), outline=(150, 120, 90), width=2)
    d.text((1175, 848), 'loop : pour chaque cellule', font=font(12, True), fill=(110, 80, 50))

    d.text((40, 1860), 'Application appelle Game::run(renderer) | Cell::nextState appelle isFixed() et Rule::nextState | retour final 0',
           font=font(14), fill=(70, 70, 80))
    img.save(OUT / 'sequence.png')


class_diagram()
activity_diagram()
sequence_diagram()
print('diagrams generated')
