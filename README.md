# Análisis de Grafos — Metro de Madrid (AED I)

Proyecto de la **Actividad del Tema 4 (Grafos)** de *Algoritmos y Estructuras de Datos I* (Grado en Ingeniería Informática, Universidad de Murcia — Curso 2026/2027).

**Autor:** José Manuel Nortes García

## Descripción

Modelado del núcleo central del **Metro de Madrid** como un grafo no dirigido y ponderado (`|V| = 60` estaciones, `|E| = 82` tramos bidireccionales), representado en memoria mediante listas de adyacencia (`O(|V| + |E|)`).

El proyecto utiliza un dataset simplificado y sintético inspirado en la topología real de la red (líneas radiales, intercambiadores principales y la Línea 6 circular) con tiempos de trayecto estimados en minutos, lo que permite reproducir los experimentos sin dependencias externas ni descargas pesadas.

## Estructura del proyecto

```text
aed1-metro-madrid-grafos/
├── datos/
│   └── metro_madrid.txt            # Grafo normalizado (generado automáticamente)
├── scripts/
│   ├── preparar_datos.py           # Preprocesamiento y normalización de datos
│   └── generar_graficas.py         # Lectura de CSV y generación de gráficas PNG
├── src/
│   ├── GrafoMetro.h                # Declaración de estructuras y algoritmos
│   ├── GrafoMetro.cpp              # Implementación de BFS, Dijkstra, Tarjan, Kruskal y TSP
│   └── main.cpp                    # Ejecución de experimentos (semilla fija: 42)
├── resultados/
│   ├── comparativa_rutas.csv       # Métricas BFS vs. Dijkstra (50 consultas)
│   ├── comparativa_tsp.csv         # Métricas TSP exacto vs. heurística (k = 4..12)
│   ├── grafica_bfs_vs_dijkstra.png # Gráfica comparativa de rutas
│   └── grafica_tsp_np.png          # Gráfica de explosión combinatoria en TSP
└── Makefile                        # Reglas de compilación (g++ -O2 -std=c++17 -Wall)
```

## Algoritmos implementados

* **BFS (clase P, `O(|V| + |E|)`):** Camino con menor número de paradas.
* **Dijkstra (clase P, `O((|V| + |E|) log |V|)`):** Camino con menor tiempo real en minutos.
* **Tarjan (clase P, `O(|V| + |E|)`):** Detección de puntos de articulación (estaciones críticas).
* **Kruskal con Union-Find (clase P, `O(|E| log |E|)`):** Árbol de expansión mínimo (MST).
* **TSP exacto (NP-completo, `O((k - 1)!)`):** Backtracking con poda sobre `k` estaciones turísticas (`k = 4..12`).
* **TSP heurística voraz (aprox., `O(k²)`):** Estrategia del vecino más cercano.

## Requisitos

* `g++` (compatible con C++17) y `make`
* `python3` con `pandas` y `matplotlib`

## Cómo reproducir los experimentos

Desde la raíz del proyecto en Linux/WSL:

```bash
# 1. Instalar librerías de Python necesarias
pip install pandas matplotlib

# 2. Generar el grafo de entrada (datos/metro_madrid.txt)
python3 scripts/preparar_datos.py

# 3. Compilar el núcleo en C++
make

# 4. Ejecutar los experimentos y volcar los CSV en resultados/
./metro_exp

# 5. Generar las gráficas comparativas en resultados/
python3 scripts/generar_graficas.py
```

Para limpiar los archivos objeto y el ejecutable:

```bash
make clean
```

## Resumen de resultados

* **BFS vs. Dijkstra (50 consultas):** BFS logra menos paradas medias (`4,417` frente a `4,917`), mientras que Dijkstra reduce el tiempo medio de trayecto en torno a un 9,8 % (`9,542 min` frente a `10,583 min`).
* **Estaciones críticas (Tarjan):** 3 puntos de articulación detectados (`Pacífico`, `Puente de Vallecas` y `Pirámides`).
* **MST (Kruskal):** 59 tramos esenciales con un coste acumulado total de `107 min`.
* **TSP (`k = 4..12`):** El tiempo del método exacto pasa de `0,809 µs` a `117.308 µs`, mientras que la heurística voraz se mantiene por debajo de `1 µs` con una desviación máxima del `+4,79 %` (`k = 12`).
