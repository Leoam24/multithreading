# TP Multithreading - Léo AHMED MUSHTAQ - 5A SRI

Projet réalisé dans le cadre du cours KUSR9AC3 (UPSSITECH) : distribution de tâches de résolution de $Ax = b$ entre un `boss` Python, un `manager`, un `proxy` HTTP et un client `minion` en C++.

## Installation et compilation

### Python

```bash
uv sync
uv run python -m unittest
```

### C++ (`low_level`)

```bash
cmake -B build -S . -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
```

Sur macOS avec Homebrew (`libomp`) :

```bash
cmake -B build -S . -DCMAKE_BUILD_TYPE=Release -DOpenMP_ROOT=$(brew --prefix libomp)
cmake --build build -j
```

## Exécution de la chaîne complète

Dans 4 terminaux :

```bash
# T1 : serveur de queue
uv run python src/tp_multithreading/manager.py

# T2 : proxy HTTP
uv run python src/tp_multithreading/proxy.py

# T3 : minion C++
./build/low_level

# T4 : boss
uv run python src/tp_multithreading/boss.py
```

## Étude des performances

J'ai fais ces mesures sur Apple Silicon (8 threads OpenMP, moyenne sur 3 exécutions).

### 1. Comparaison des solveurs Eigen (`size = 1000`, Release `-O3`, 8 threads)

| Solveur Eigen | Temps (s) | Erreur relative ($\|Ax - b\| / \|b\|$) |
| --- | --- | --- |
| `partialPivLu()` | 0.0164 | 2.47e-13 |
| `householderQr()` | 0.0580 | 1.83e-14 |
| `colPivHouseholderQr()` | 0.1658 | 3.17e-14 |
| `fullPivLu()` | 0.2110 | 1.43e-13 |

`partialPivLu()` offre le meilleur compromis vitesse/précision.

### 2. Impact des optimisation de compilation (`size = 1000`, `partialPivLu`)

| Mode | Temps (s) |
| --- | --- |
| Debug (`-O0`) | 0.6725 |
| Release (`-O3`) | 0.0164 |

La compilation en `Release` est environ **40x plus rapide**.

### 3. Multithreading OpenMP (`size = 2000`, `partialPivLu`, Release `-O3`)

| `OMP_NUM_THREADS` | Temps (s) | Accélération |
| --- | --- | --- |
| 1 | 0.2074 | 1.0x |
| 2 | 0.1289 | 1.6x |
| 4 | 0.1062 | 2.0x |
| 8 | 0.0795 | 2.6x |

### 4. Comparaison avec NumPy (`np.linalg.solve`)

| Taille | NumPy (`np.linalg.solve`) | Eigen `partialPivLu` (`-O3`, 8 threads) |
| --- | --- | --- |
| 1000 | 0.0082 s | 0.0164 s |
| 2000 | 0.0625 s | 0.0795 s |

NumPy reste très performant car il appelle directement les routines BLAS/LAPACK optimisées du système (Apple Accelerate sur macOS). En revanche, sans `-O3`, Eigen est beaucoup plus lent que NumPy.
