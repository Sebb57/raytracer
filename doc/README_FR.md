# Raytracer

[English version](../README.md)

Projet de raytracing développé en C++20 avec architecture modulaire, système de plugins dynamiques pour les shapes et rendu interactif en temps réel.
Le moteur intègre une abstraction graphique permettant d’utiliser n’importe quelle bibliothèque de rendu. Une implémentation basée sur SFML est actuellement fournie.
Le projet permet également la création, la modification et la suppression d’objets directement via l’interface graphique tout en offrant une navigation libre dans la scène 3D.

## Dépendances

* CMake `>= 3.16`
* SFML `2.5`
* libconfig++ (`config++`)
* `dl` (Linux)

### Installation rapide (Ubuntu/Debian)

```bash
sudo apt install cmake libsfml-dev libconfig++-dev
```

---

## Compilation

### Build classique

```bash
cmake -S . -B build
cmake --build build -j
```

### Build debug

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build -j
```

L’exécutable `raytracer` sera généré à la racine du projet, et les plugins dans le dossier `plugins/`.

---

## Structure rapide du projet

```txt
src/
├── Graphics/        # GUI, preview et gestion SFML
├── Math/            # Vecteurs, points et maths 3D
├── RayTracer/       # Core du raytracer
│   ├── BVH/         # Accélération BVH
│   ├── Lights/      # Gestion des lumières
│   └── Shapes/      # Shapes chargées dynamiquement
├── utils/           # Parsing et utilitaires
└── main.cpp
```

### Plugins disponibles

* Sphere
* Plane
* Cone
* Cone infini
* Cylindre
* Cylindre infini
* Torus
* TangleCube

---

## Contrôles

### Déplacements

| Touche  | Action                                        |
| ------- | --------------------------------------------- |
| ZQSD    | Déplacement                                   |
| Espace  | Monter                                        |
| Shift   | Descendre                                     |
| Flèches | Orientation caméra                            |
| A / E   | Rotation gauche / droite                      |
| P       | sauvegarde d’un screenshot au format `PPM P6` |

---

## GUI

### Création d’objets

* Cliquer sur une fenêtre de création pour l’ouvrir
* Toute l’interaction se fait à la souris
* `Échap` ferme la fenêtre de création

### Suppression d’un objet

* Clic droit sur une shape
* Appuyer sur `Suppr`
