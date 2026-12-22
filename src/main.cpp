#include "GrafoMetro.h"
#include <iostream>
#include <fstream>   // Exportación a ficheros CSV (ofstream)
#include <random>    // Generador pseudoaleatorio
#include <iomanip>   // Formateo de decimales (setprecision)

using namespace std;

int main() {
    GrafoMetro metro;
    // [Tema 4, 14] Carga el dataset normalizado en listas de adyacencia; aborta si falta el fichero
    if (!metro.cargarDesdeFichero("datos/metro_madrid.txt")) {
        cerr << "Error: ejecuta primero python3 scripts/preparar_datos.py" << endl;
        return 1;
    }

    cout << "=== RED CARGADA: " << metro.getNumEstaciones() << " estaciones ===" << endl;

    // [Tema 4, 22-23 y 45-53] EXPERIMENTO 1 (Clase P): Comparativa BFS vs Dijkstra sobre 50 consultas
    ofstream csvRutas("resultados/comparativa_rutas.csv");
    csvRutas << "consulta,origen,destino,algoritmo,tiempo_min,paradas,nodos_explorados,tiempo_ejec_us\n";

    // Semilla fija (42) para reproducibilidad
    mt19937 gen(42);
    uniform_int_distribution<int> distEst(0, metro.getNumEstaciones() - 1);

    for (int i = 0; i < 50; ++i) {
        int u = distEst(gen);
        int v = distEst(gen);
        if (u == v) continue;  // Descarta pares con origen == destino

        auto rBFS = metro.bfs(u, v);
        auto rDij = metro.dijkstra(u, v);

        // Volcado de métricas de BFS al CSV
        csvRutas << i << "," << metro.getNombre(u) << "," << metro.getNombre(v) << ",BFS,"
                 << rBFS.tiempoTotal << "," << rBFS.numParadas << ","
                 << rBFS.nodosExplorados << "," << rBFS.tiempoEjecucionUs << "\n";

        // Volcado de métricas de Dijkstra al CSV
        csvRutas << i << "," << metro.getNombre(u) << "," << metro.getNombre(v) << ",Dijkstra,"
                 << rDij.tiempoTotal << "," << rDij.numParadas << ","
                 << rDij.nodosExplorados << "," << rDij.tiempoEjecucionUs << "\n";
    }
    csvRutas.close();

    // [Tema 4, 77-81] EXPERIMENTO 2 (Clase P): Puntos de articulación (estaciones críticas)
    vector<int> criticas = metro.puntosArticulacion();
    cout << "\n--- Estaciones criticas (Puntos de Articulacion): " << criticas.size() << " ---" << endl;
    for (int id : criticas) {
        cout << " * " << metro.getNombre(id) << endl;
    }

    // [Tema 4, 40-43] EXPERIMENTO 3 (Clase P): Árbol de Expansión Mínimo (Kruskal)
    vector<AristaPonderada> mst;
    double costeMST = metro.kruskalMST(mst);
    cout << "\n--- Kruskal MST: " << mst.size() << " tramos esenciales, coste total = "
         << costeMST << " min ---" << endl;

    // [Tema 4, 86-87] EXPERIMENTO 4 (NP-completo): Explosión combinatoria en TSP Exacto vs Heurística
    ofstream csvTSP("resultados/comparativa_tsp.csv");
    csvTSP << "k_estaciones,coste_exacto_min,tiempo_exacto_us,coste_heuristica_min,tiempo_heuristica_us,desviacion_pct\n";

    cout << "\n--- Experimento NP-completo: TSP Exacto vs Heuristica ---" << endl;
    // Aumenta progresivamente k desde 4 hasta 12 estaciones
    for (int k = 4; k <= 12; ++k) {
        vector<int> turisticas;
        for (int i = 0; i < k; ++i) turisticas.push_back(i * 3);  // Selección espaciada

        auto resEx = metro.tspExacto(turisticas);
        auto resHe = metro.tspHeuristica(turisticas);

        // Desviación porcentual de la heurística respecto al óptimo exacto
        double desv = ((resHe.tiempoRutaMin - resEx.tiempoRutaMin) / resEx.tiempoRutaMin) * 100.0;

        csvTSP << k << "," << resEx.tiempoRutaMin << "," << resEx.tiempoEjecucionUs << ","
               << resHe.tiempoRutaMin << "," << resHe.tiempoEjecucionUs << "," << fixed << setprecision(2) << desv << "\n";

        cout << "k=" << k << " | Exacto: " << resEx.tiempoRutaMin << " min (" << resEx.tiempoEjecucionUs
             << " us) | Heuristica: " << resHe.tiempoRutaMin << " min (" << resHe.tiempoEjecucionUs
             << " us, +" << desv << "%)" << endl;
    }
    csvTSP.close();

    return 0;
}
