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
