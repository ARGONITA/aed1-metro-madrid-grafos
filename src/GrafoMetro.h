#ifndef GRAFO_METRO_H
#define GRAFO_METRO_H

#include <vector>  // Listas de adyacencia y vectores de resultados
#include <string>  // Nombres de las estaciones

// [Tema 4, 3 y 5] Grafo no dirigido y etiquetado G = (V, E, W): tramo saliente hacia una vecina
struct Arista {
    int destino;       // Identificador de la estación vecina
    double tiempoMin;  // Peso: tiempo de trayecto en minutos
};

// [Tema 4, 40] Tupla de arista no dirigida con ambos extremos para ordenar por peso en Kruskal
struct AristaPonderada {
    int u, v;          // Extremos de la arista
    double peso;       // Coste del tramo en minutos

    // Sobrecarga de '<' para ordenar ascendentemente con std::sort
    bool operator<(const AristaPonderada& otra) const {
        return peso < otra.peso;
    }
};

// [Tema 4, 22-23 y 44-51] Métricas devueltas por los recorridos y caminos mínimos
struct ResultadoRuta {
    double tiempoTotal;        // Suma de minutos (-1 si no hay ruta)
    int numParadas;            // Número de aristas recorridas
    int nodosExplorados;       // Estaciones extraídas de la cola
    double tiempoEjecucionUs;  // Tiempo de cómputo en microsegundos
    std::vector<int> camino;   // Secuencia ordenada de IDs desde origen a destino
};

// [Tema 4, 86-87] Métricas devueltas por el Problema del Viajante (TSP)
struct ResultadoTSP {
    double tiempoRutaMin;              // Tiempo total del recorrido circular en minutos
    double tiempoEjecucionUs;          // Tiempo de cómputo en microsegundos
    std::vector<int> ordenEstaciones;  // Secuencia de visita de las estaciones turísticas
};

// [Tema 4, 10-11] TAD Grafo no dirigido y ponderado que modela la red del Metro de Madrid
class GrafoMetro {
private:
    int numEstaciones;                          // Número total de vértices |V|
    std::vector<std::string> nombres;           // Asociación ID (0..|V|-1) -> nombre
    // [Tema 4, 14-15] Listas de adyacencia (menor memoria en grafos dispersos, |E| << |V|^2)
    std::vector<std::vector<Arista>> ady;       // ady[u] guarda los vecinos de u

    // [Tema 4, 79-81] DFS auxiliar de Tarjan (ndfs/nbpp y bajo) para puntos de articulación
    void dfsArticulacion(int u, int padre, int& reloj,
                         std::vector<int>& nbpp, std::vector<int>& bajo,
                         std::vector<bool>& visitado, std::vector<bool>& esCritica) const;

    // [Tema 4, 84-87] Backtracking con poda (NP-completo) para ciclo hamiltoniano / TSP exacto
    void tspBacktracking(int actual, int visitadosCount, double costeActual,
                         const std::vector<int>& subconjunto,
                         const std::vector<std::vector<double>>& distMatriz,
                         std::vector<bool>& usado, std::vector<int>& caminoActual,
                         double& mejorCoste, std::vector<int>& mejorCamino) const;

public:
    GrafoMetro();                                         // Constructor por defecto
    // [Tema 4, 14] Carga el grafo desde disco en las listas de adyacencia
    bool cargarDesdeFichero(const std::string& ruta);
    int getNumEstaciones() const;                         // Devuelve |V|
    std::string getNombre(int id) const;                  // Devuelve el nombre de la estación 'id'

    // Algoritmos de Clase P (tiempo polinomial)
    // [Tema 4, 22-23] Recorrido en anchura (BFS): mínimo nº de paradas
    ResultadoRuta bfs(int origen, int destino) const;
    // [Tema 4, 45-53] Dijkstra (SSSP): mínimo tiempo en minutos
    ResultadoRuta dijkstra(int origen, int destino) const;
    // [Tema 4, 77-81] Puntos de articulación (Tarjan) y componentes biconexos
    std::vector<int> puntosArticulacion() const;
    // [Tema 4, 34-35 y 40-43] Árbol de expansión mínimo (Kruskal)
    double kruskalMST(std::vector<AristaPonderada>& arbolResultado) const;

    // Problema NP-completo y su aproximación voraz
    // [Tema 4, 86-87] TSP exacto: O((k-1)!)
    ResultadoTSP tspExacto(const std::vector<int>& estacionesTuristicas) const;
    // [Tema 4, 87 y 91] Heurística voraz para TSP (vecino más cercano): O(k^2)
    ResultadoTSP tspHeuristica(const std::vector<int>& estacionesTuristicas) const;
};

#endif
