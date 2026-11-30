from pathlib import Path
import posixpath
import re
import shutil
import xml.etree.ElementTree as ET
from zipfile import ZipFile, ZIP_DEFLATED

from docx import Document
from docx.enum.text import WD_ALIGN_PARAGRAPH
from docx.oxml.ns import qn
from docx.shared import Inches

ROOT = Path(__file__).resolve().parent.parent
DOWNLOADS = ROOT.parent
DOCS = ROOT / 'docs'
DIAGRAMS = DOCS / 'diagrams'


def iter_paragraphs(document):
    for paragraph in document.paragraphs:
        yield paragraph
    for table in document.tables:
        for row in table.rows:
            for cell in row.cells:
                yield from cell.paragraphs
    for section in document.sections:
        for container in (section.header, section.footer):
            for table in container.tables:
                for row in table.rows:
                    for cell in row.cells:
                        yield from cell.paragraphs
            yield from container.paragraphs


def replace_text(document, old, new):
    for paragraph in iter_paragraphs(document):
        if old in paragraph.text:
            paragraph.text = paragraph.text.replace(old, new)


def find_paragraph(document, needle):
    for paragraph in document.paragraphs:
        if needle in paragraph.text:
            return paragraph
    return None


def find_table(document, needle):
    for table in document.tables:
        if needle in ' '.join(cell.text for cell in table.rows[0].cells):
            return table
    return None


def table_contains(table, needle):
    return any(needle in cell.text for row in table.rows for cell in row.cells)


def set_cell(cell, value):
    cell.text = value


def set_row(table, key, values):
    for row in table.rows:
        if key in row.cells[0].text:
            for index, value in enumerate(values):
                if index < len(row.cells):
                    set_cell(row.cells[index], value)
            return


def set_column(table, key, column, value):
    for row in table.rows:
        if key in row.cells[0].text:
            if column < len(row.cells):
                set_cell(row.cells[column], value)
            return


def remove_images(document):
    for drawing in document.element.body.findall('.//' + qn('w:drawing')):
        drawing.getparent().remove(drawing)


def insert_image_after(paragraph, path, width):
    new_paragraph = paragraph._parent.add_paragraph()
    new_paragraph.alignment = WD_ALIGN_PARAGRAPH.CENTER
    new_paragraph.add_run().add_picture(str(path), width=Inches(width))
    paragraph._p.addnext(new_paragraph._p)


def prune_unused_images(path):
    rel_ns = 'http://schemas.openxmlformats.org/package/2006/relationships'
    office_rel_ns = 'http://schemas.openxmlformats.org/officeDocument/2006/relationships'
    ET.register_namespace('', rel_ns)
    with ZipFile(path, 'r') as archive:
        names = archive.namelist()
        data = {name: archive.read(name) for name in names}

    referenced = set()
    for name in names:
        if name.startswith('word/') and name.endswith('.xml'):
            root = ET.fromstring(data[name])
            for element in root.iter():
                for attribute, value in element.attrib.items():
                    if attribute.startswith('{' + office_rel_ns + '}') and value:
                        referenced.add(value)

    removed = set()
    for name in list(names):
        if not (name.startswith('word/_rels/') and name.endswith('.rels')):
            continue
        root = ET.fromstring(data[name])
        changed = False
        for relation in list(root):
            if not relation.attrib.get('Type', '').endswith('/image'):
                continue
            rid = relation.attrib.get('Id')
            target = relation.attrib.get('Target', '').lstrip('/')
            if target.startswith('word/'):
                media_path = target
            else:
                media_path = posixpath.normpath(posixpath.join('word', target))
            if rid in referenced:
                continue
            root.remove(relation)
            removed.add(media_path)
            changed = True
        if changed:
            data[name] = ET.tostring(root, encoding='utf-8', xml_declaration=True)

    for media_path in removed:
        data.pop(media_path, None)

    with ZipFile(path, 'w', ZIP_DEFLATED) as archive:
        for name in names:
            if name in data:
                archive.writestr(name, data[name])


def finalize_conception():
    source = DOWNLOADS / 'Conception_Jeu_de_la_vie.docx'
    target = DOCS / 'Conception_Jeu_de_la_vie.docx'
    shutil.copy2(source, target)

    document = Document(target)
    remove_images(document)

    replace_text(document, 'version prototype du 28 novembre 2026',
                 'version finale du 30 novembre 2026')
    replace_text(document, 'Statut : prototype. Ces diagrammes servent de base pour écrire une première version du code. Ils seront revus et optimisés à partir du code réel avant la version définitive. Les valeurs marquées « proposition » sont des choix de départ à valider en binôme.',
                 'Statut : version finale. Les diagrammes ont été revus à partir du code réel livré. Ils décrivent les classes, les échanges et le déroulement réellement implémentés.')
    replace_text(document, 'Les valeurs marquées « proposition » sont des choix de départ à valider en binôme.',
                 'Les choix techniques décrits sont ceux de la version finale livrée.')
    replace_text(document, 'Figure 1 : diagramme de classes (bleu : abstraite ou interface, gris : bonus)',
                 'Figure 1 : diagramme de classes final (bleu : abstraite ou interface, jaune : classe concrète)')
    replace_text(document, "Figure 2 : diagramme d'activité, du lancement à la fin du programme",
                 "Figure 2 : diagramme d'activité final, du lancement à la fin du programme")
    replace_text(document, 'Figure 3 : diagramme de séquence du lancement et des itérations (mode graphique)',
                 'Figure 3 : diagramme de séquence final du lancement et des itérations')
    replace_text(document, "Pistes d'optimisation pour la version finale",
                 "Pistes d'optimisation possibles")
    replace_text(document, 'Choix (proposition)', 'Choix final')
    replace_text(document, './life examples/planeur.txt --gui', './life-gui samples/demo.txt --toroidal')
    replace_text(document, 'dossier de conception (prototype)', 'dossier de conception (version finale)')

    files_table = find_table(document, 'Classe(s)')
    if files_table:
        rows = [
            ('Game', 'Game.hpp / Game.cpp', 'A'),
            ('Grid, Cell', 'Grid.hpp/.cpp, Cell.hpp/.cpp', 'A'),
            ('CellState et filles', 'CellState.hpp / CellState.cpp', 'A'),
            ('Rule, ConwayRule', 'Rule.hpp / Rule.cpp', 'B'),
            ('Neighborhood et filles', 'Neighborhood.hpp / Neighborhood.cpp', 'A'),
            ('GridLoader, GridWriter', 'GridLoader.hpp/.cpp, GridWriter.hpp/.cpp', 'B'),
            ('Renderer, ConsoleRenderer', 'Renderer.hpp/.cpp, ConsoleRenderer.hpp/.cpp', 'B'),
            ('SFMLRenderer', 'SFMLRenderer.hpp / SFMLRenderer.cpp', 'A'),
            ('Application, main', 'Application.hpp/.cpp, main.cpp', 'B'),
            ('GameTest', 'GameTest.hpp / GameTest.cpp', 'A'),
        ]
        for index, values in enumerate(rows, start=1):
            if index < len(files_table.rows):
                for column, value in enumerate(values):
                    set_cell(files_table.rows[index].cells[column], value)

    choices_table = find_table(document, 'Sujet')
    if choices_table:
        rows = [
            ('Sujet', 'Choix final'),
            ('Syntaxe de lancement', './life-console <fichier> [--max N] ou ./life-gui <fichier> [--delay MS --cell-size PX]'),
            ('Mode par défaut', 'console dans life-console, graphique dans life-gui'),
            ('Maximum par défaut', '1000 itérations (--max, --iterations ou -n)'),
            ('Codes de retour', '0 = fin normale, 1 = erreur d’arguments ou de fichier'),
            ('Dossier de sortie', '<nom_du_fichier>_out, créé dans le répertoire courant'),
            ('Fichiers de sortie', 'iteration_000000.txt, iteration_000001.txt, etc., au même format que l’entrée'),
            ('Vitesse en mode graphique', '200 ms au départ ; flèche haut / bas, entre 10 ms et 2 s'),
            ('Messages d’erreur', 'sur std::cerr, avec un message précis'),
        ]
        for index, values in enumerate(rows):
            if index < len(choices_table.rows):
                for column, value in enumerate(values):
                    set_cell(choices_table.rows[index].cells[column], value)

    sequence_table = find_table(document, 'N°')
    if sequence_table:
        set_column(sequence_table, '1', 2, './life-gui samples/demo.txt --toroidal')

    for needle, image, width in [
        ('Figure 1', DIAGRAMS / 'class.png', 6.2),
        ('Figure 2', DIAGRAMS / 'activity.png', 5.0),
        ('Figure 3', DIAGRAMS / 'sequence.png', 6.2),
    ]:
        paragraph = find_paragraph(document, needle)
        if paragraph:
            insert_image_after(paragraph, image, width)

    document.save(target)
    prune_unused_images(target)


def finalize_repartition():
    source = DOWNLOADS / 'repartition_travail.docx'
    target = DOCS / 'repartition_travail.docx'
    shutil.copy2(source, target)

    document = Document(target)

    replace_text(document, 'C++17, SFML 2.6.1, Ubuntu 24.04 sous WSL',
                 'C++17, SFML 2.6.2, Fedora Linux 44, VS Code')
    replace_text(document, 'Ce document fixe qui fait quoi, dans quel ordre, et comment on utilise Git pour ne jamais se marcher dessus. Le prof voit chaque push : l’objectif est un historique propre, régulier et équilibré entre les deux.',
                 'Ce document récapitule la répartition du travail, l’organisation Git prévue et l’état final des livrables. La version livrée contient le code C++17, les tests, les diagrammes et les deux documents Word.')
    replace_text(document, 'examples/*.txt', 'samples/*.txt')
    replace_text(document, 'Toutes les commandes se tapent dans le terminal Ubuntu (WSL), dans ~/projets/Jeu-de-la-vie.',
                 'Toutes les commandes se tapent dans le terminal Fedora Linux 44, depuis le dossier ~/Downloads/GUI-SFML (3).')
    replace_text(document, 'Remplace la section « AU QUOTIDIEN » de etapes_Issam.txt : on ne fait plus git add . puis git push sur main.',
                 'Organisation Git finale : une branche par tâche, une pull request par fonctionnalité, et jamais de git add . puis git push directement sur main.')

    for table in document.tables:
        first = ' '.join(cell.text for cell in table.rows[0].cells)
        if 'Tâche' in first and 'Quand' in first:
            set_cell(table.rows[0].cells[2], 'Statut final')
            statuses = {
                'Figer les': 'Terminé (interfaces .hpp)',
                'Tests unitaires': 'Terminé (6 tests dans GameTest.cpp)',
                'README': 'Terminé',
                'Commentaires': 'Code sans commentaires ; explications dans le README et le Word',
                'Mise à jour finale du diagramme d’activité': 'Terminé (PNG + PlantUML)',
                'Mise à jour finale du diagramme de séquence': 'Terminé (PNG + PlantUML)',
                'Mise à jour finale du diagramme de classes': 'Terminé (PNG + PlantUML)',
                'Rapport / dossier de conception': 'Terminé',
                'Rapport : parties': 'Terminé',
                'Rapport : introduction': 'Terminé',
                'Soutenance': 'À préparer le jour de la soutenance',
            }
            for key, status in statuses.items():
                set_column(table, key, 2, status)
        if 'Étape' in first and 'Durée' in first:
            set_cell(table.rows[0].cells[3], 'Statut')
            statuses = {
                '0': 'À valider sur GitHub',
                '1': 'Terminé',
                '2': 'Terminé',
                '3': 'Terminé',
                '4': 'Terminé',
                '5': 'Terminé',
                '6': 'À préparer',
            }
            for key, status in statuses.items():
                set_column(table, key, 3, status)

    for paragraph in document.paragraphs:
        paragraph.text = re.sub(r'\.h(?!pp)', '.hpp', paragraph.text)
    for table in document.tables:
        for row in table.rows:
            for cell in row.cells:
                for paragraph in cell.paragraphs:
                    paragraph.text = re.sub(r'\.h(?!pp)', '.hpp', paragraph.text)

    for table in document.tables:
        first = ' '.join(cell.text for cell in table.rows[0].cells)
        if table_contains(table, 'CellState (abstraite)') and table_contains(table, 'Fichiers'):
            set_row(table, 'GameTest', ['GameTest (test de l’énoncé)', 'include/GameTest.hpp, src/GameTest.cpp', 'moyen'])
            set_row(table, 'Tests unitaires', ['Tests unitaires de ses classes', 'src/GameTest.cpp (blinker, obstacle, toroidal)', 'moyen'])
        if table_contains(table, 'Rule (abstraite)'):
            set_row(table, 'Renderer', ['Renderer (interface), ConsoleRenderer', 'include/Renderer.hpp, src/Renderer.cpp, include/ConsoleRenderer.hpp, src/ConsoleRenderer.cpp', 'moyen'])
            set_row(table, 'Tests unitaires', ['Tests unitaires de ses classes', 'src/GameTest.cpp (glider, block)', 'moyen'])
        if 'Propriétaire' in first:
            set_row(table, 'samples', ['samples/*.txt (grilles de test)', 'les deux', 'A : blinker.txt, glider.txt, obstacle.txt ; B : demo.txt'])
        if 'Riad (A)' in first:
            set_row(table, 'Tests', ['Tests', 'GameTest.hpp / GameTest.cpp', 'GameTest.cpp'])

    document.add_paragraph()
    final = document.add_paragraph()
    final.add_run('Version finale livrée : ').bold = True
    final.add_run('code C++17 orienté objet, interface SFML 2.6.2, mode console, tests unitaires, '
                  'diagrammes class/activité/séquence et script make verify.')

    document.save(target)


finalize_conception()
finalize_repartition()
print('final Word documents generated')
