#include "GrafoMetro.h"
#include <fstream>    // Lectura de ficheros (ifstream)
#include <sstream>    // Manipulación de cadenas
#include <queue>      // Colas FIFO (BFS) y de prioridad (Dijkstra)
#include <limits>     // Infinito (numeric_limits<double>::infinity())
#include <algorithm>  // std::sort, std::reverse y std::min
#include <chrono>     // Medición de tiempos en microsegundos

using namespace std;

// [Tema 3, 25-31/78] Bosque Union-Find con compresión de caminos y unión por rango.
// Detecta en tiempo casi constante O(α(V)) si añadir una arista en Kruskal forma ciclo.
struct UnionFind {
    vector<int> padre, rango;

    // [Tema 3, 27/78] Crear: parent[i] = i, rank[i] = 0 (cada vértice es su propio conjunto)
    UnionFind(int n) : padre(n), rango(n, 0) {
        for (int i = 0; i < n; ++i) padre[i] = i;
    }

    // [Tema 3, 28/78] Find con compresión de caminos: devuelve el representante de 'x'
    int find(int x) {
        if (padre[x] != x) padre[x] = find(padre[x]);
        return padre[x];
    }

    // [Tema 3, 29/78] Union balanceando por rank; false si ya estaban en la misma componente
    bool unite(int x, int y) {
        int rx = find(x), ry = find(y);
        if (rx == ry) return false;
        if (rango[rx] < rango[ry]) swap(rx, ry);
        padre[ry] = rx;
        if (rango[rx] == rango[ry]) rango[rx]++;
        return true;
    }
};

// Constructor: inicializa el grafo vacío
GrafoMetro::GrafoMetro() : numEstaciones(0) {}

// [Tema 4, 14] Carga el grafo etiquetado desde el fichero de Python en listas de adyacencia
bool GrafoMetro::cargarDesdeFichero(const string& ruta) {
    ifstream fich(ruta);
    if (!fich.is_open()) return false;

    int numTramos;
    fich >> numEstaciones >> numTramos;  // Cabecera: |V| y |E|
    string salto;
    getline(fich, salto);  // Consume el salto de línea restante

    nombres.assign(numEstaciones, "");
    ady.assign(numEstaciones, vector<Arista>());

    // Nombres de las estaciones (formato "id;Nombre")
    for (int i = 0; i < numEstaciones; ++i) {
        string linea;
        getline(fich, linea);
        size_t pos = linea.find(';');
        if (pos != string::npos) {
            int id = stoi(linea.substr(0, pos));
            nombres[id] = linea.substr(pos + 1);
        }
    }

    // [Tema 4, 3] Grafo no dirigido: (u, v) = (v, u), se añade en ambos sentidos
    for (int i = 0; i < numTramos; ++i) {
        int u, v;
        double w;
        fich >> u >> v >> w;
        ady[u].push_back({v, w});
        ady[v].push_back({u, w});
    }
    fich.close();
    return true;
}

int GrafoMetro::getNumEstaciones() const { return numEstaciones; }
string GrafoMetro::getNombre(int id) const { return nombres[id]; }

// [Tema 4, 22-26] 1. BFS con cola FIFO en O(|V| + |E|): camino con menor nº de paradas
ResultadoRuta GrafoMetro::bfs(int origen, int destino) const {
    auto t0 = chrono::high_resolution_clock::now();

    vector<bool> visitado(numEstaciones, false);    // Evita revisitar estaciones
    vector<int> padre(numEstaciones, -1);           // Reconstrucción del camino
    vector<double> tiempoAcum(numEstaciones, 0.0);  // Minutos acumulados de la ruta
    queue<int> cola;                                // Cola FIFO por niveles

    visitado[origen] = true;
    cola.push(origen);
    int explorados = 0;

    while (!cola.empty()) {
        int u = cola.front();
        cola.pop();
        explorados++;

        if (u == destino) break;  // Al llegar por primera vez, el nº de aristas es mínimo

        // Explora vecinos directos de 'u'
        for (const auto& ar : ady[u]) {
            int v = ar.destino;
            if (!visitado[v]) {
                visitado[v] = true;
                padre[v] = u;
                tiempoAcum[v] = tiempoAcum[u] + ar.tiempoMin;
                cola.push(v);
            }
        }
    }

    // Reconstrucción desde destino hasta origen
    vector<int> camino;
    if (visitado[destino]) {
        for (int curr = destino; curr != -1; curr = padre[curr]) {
            camino.push_back(curr);
        }
        reverse(camino.begin(), camino.end());
    }

    auto t1 = chrono::high_resolution_clock::now();
    double us = chrono::duration<double, micro>(t1 - t0).count();

    return {
        visitado[destino] ? tiempoAcum[destino] : -1.0,
        visitado[destino] ? (int)camino.size() - 1 : -1,
        explorados,
        us,
        camino
    };
}

// [Tema 4, 45-53] 2. Dijkstra (SSSP, pesos positivos) en O((|V| + |E|) log |V|): camino más rápido
ResultadoRuta GrafoMetro::dijkstra(int origen, int destino) const {
    auto t0 = chrono::high_resolution_clock::now();

    const double INF = numeric_limits<double>::infinity();
    vector<double> dist(numEstaciones, INF);  // Mejor tiempo provisional desde 'origen'
    vector<int> padre(numEstaciones, -1);     // Predecesor en la ruta óptima

    // Montículo de mínimos: (distancia_acumulada, id_estacion)
    using Par = pair<double, int>;
    priority_queue<Par, vector<Par>, greater<Par>> pq;

    dist[origen] = 0.0;
    pq.push({0.0, origen});
    int explorados = 0;

    while (!pq.empty()) {
        double d = pq.top().first;
        int u = pq.top().second;
        pq.pop();

        // Ignora entradas obsoletas peores que la distancia confirmada
        if (d > dist[u]) continue;
        explorados++;

        if (u == destino) break;  // Distancia al destino ya es óptima

        // [Tema 4, 50] Relajación de las aristas salientes de 'u'
        for (const auto& ar : ady[u]) {
            int v = ar.destino;
            double nd = dist[u] + ar.tiempoMin;
            if (nd < dist[v]) {
                dist[v] = nd;
                padre[v] = u;
                pq.push({nd, v});
            }
        }
    }

    // [Tema 4, 51] Recuperación de la ruta óptima con el array de padres
    vector<int> camino;
    if (dist[destino] < INF) {
        for (int curr = destino; curr != -1; curr = padre[curr]) {
            camino.push_back(curr);
        }
        reverse(camino.begin(), camino.end());
    }

    auto t1 = chrono::high_resolution_clock::now();
    double us = chrono::duration<double, micro>(t1 - t0).count();

    return {
        dist[destino] < INF ? dist[destino] : -1.0,
        dist[destino] < INF ? (int)camino.size() - 1 : -1,
        explorados,
        us,
        camino
    };
}

// [Tema 4, 79-81] 3. Puntos de articulación (Tarjan, DFS en O(|V| + |E|))
// nbpp[u]: orden de descubrimiento en preorden.
// bajo[u]: menor nbpp alcanzable desde el subárbol de u con a lo sumo un arco de retroceso.
void GrafoMetro::dfsArticulacion(int u, int padre, int& reloj,
                                 vector<int>& nbpp, vector<int>& bajo,
                                 vector<bool>& visitado, vector<bool>& esCritica) const {
    visitado[u] = true;
    nbpp[u] = bajo[u] = ++reloj;
    int hijos = 0;  // Hijos directos en el árbol DFS

    for (const auto& ar : ady[u]) {
        int v = ar.destino;
        if (v == padre) continue;  // Ignora la arista padre

        if (visitado[v]) {
            // [Tema 4, 20 y 80] Arco de retroceso hacia ancestro visitado
            bajo[u] = min(bajo[u], nbpp[v]);
        } else {
            // Arco de árbol hacia vértice no descubierto
            hijos++;
            dfsArticulacion(v, u, reloj, nbpp, bajo, visitado, esCritica);
            bajo[u] = min(bajo[u], bajo[v]);

            // [Tema 4, 80] Nodo interno crítico si el subárbol de 'v' no sube por encima de 'u'
            if (padre != -1 && bajo[v] >= nbpp[u]) {
                esCritica[u] = true;
            }
        }
    }
    // [Tema 4, 80] Raíz crítica si tiene >= 2 subárboles independientes
    if (padre == -1 && hijos > 1) {
        esCritica[u] = true;
    }
}

// [Tema 4, 78-81] Ejecuta la detección de puntos de articulación en todo el grafo
vector<int> GrafoMetro::puntosArticulacion() const {
    vector<int> nbpp(numEstaciones, 0), bajo(numEstaciones, 0);
    vector<bool> visitado(numEstaciones, false), esCritica(numEstaciones, false);
    int reloj = 0;

    for (int i = 0; i < numEstaciones; ++i) {
        if (!visitado[i]) {
            dfsArticulacion(i, -1, reloj, nbpp, bajo, visitado, esCritica);
        }
    }

    vector<int> criticas;
    for (int i = 0; i < numEstaciones; ++i) {
        if (esCritica[i]) criticas.push_back(i);
    }
    return criticas;
}

// [Tema 4, 40-43] 4. Árbol de expansión mínimo (Kruskal con Union-Find) en O(|E| log |E|)
double GrafoMetro::kruskalMST(vector<AristaPonderada>& arbolResultado) const {
    // Extrae aristas sin duplicar (solo u < v)
    vector<AristaPonderada> todas;
    for (int u = 0; u < numEstaciones; ++u) {
        for (const auto& ar : ady[u]) {
            if (u < ar.destino) {
                todas.push_back({u, ar.destino, ar.tiempoMin});
            }
        }
    }
    // Ordena por tiempo ascendente
    sort(todas.begin(), todas.end());

    UnionFind uf(numEstaciones);
    arbolResultado.clear();
    double costeTotal = 0.0;

    // Estrategia voraz: añade la arista más barata si no forma ciclo
    for (const auto& ar : todas) {
        if (uf.unite(ar.u, ar.v)) {
            arbolResultado.push_back(ar);
            costeTotal += ar.peso;
        }
    }
    return costeTotal;
}

// [Tema 4, 86-87] 5. TSP exacto (NP-completo): backtracking con poda por cota superior en O((k-1)!)
void GrafoMetro::tspBacktracking(int actual, int visitadosCount, double costeActual,
                                 const vector<int>& subconjunto,
                                 const vector<vector<double>>& distMatriz,
                                 vector<bool>& usado, vector<int>& caminoActual,
                                 double& mejorCoste, vector<int>& mejorCamino) const {
    int k = subconjunto.size();
    // Poda si el coste parcial iguala o supera la mejor ruta conocida
    if (costeActual >= mejorCoste) return;

    // Caso base: k estaciones visitadas; cierra el ciclo volviendo al origen
    if (visitadosCount == k) {
        double costeVuelta = costeActual + distMatriz[actual][0];
        if (costeVuelta < mejorCoste) {
            mejorCoste = costeVuelta;
            mejorCamino = caminoActual;
            mejorCamino.push_back(subconjunto[0]);
        }
        return;
    }

    // Explora estaciones aún no visitadas
    for (int sig = 1; sig < k; ++sig) {
        if (!usado[sig]) {
            usado[sig] = true;
            caminoActual.push_back(subconjunto[sig]);
            tspBacktracking(sig, visitadosCount + 1, costeActual + distMatriz[actual][sig],
                            subconjunto, distMatriz, usado, caminoActual, mejorCoste, mejorCamino);
            // Backtrack: deshace la elección
            caminoActual.pop_back();
            usado[sig] = false;
        }
    }
}

// [Tema 4, 65] Matriz APSP con k x Dijkstra + [86-87] llamada al TSP exacto
ResultadoTSP GrafoMetro::tspExacto(const vector<int>& estacionesTuristicas) const {
    int k = estacionesTuristicas.size();
    vector<vector<double>> distMatriz(k, vector<double>(k, 0.0));
    for (int i = 0; i < k; ++i) {
        for (int j = 0; j < k; ++j) {
            if (i != j) {
                distMatriz[i][j] = dijkstra(estacionesTuristicas[i], estacionesTuristicas[j]).tiempoTotal;
            }
        }
    }

    auto t0 = chrono::high_resolution_clock::now();
    vector<bool> usado(k, false);
    usado[0] = true;  // Primera estación fija como inicio y fin
    vector<int> caminoActual = {estacionesTuristicas[0]};
    vector<int> mejorCamino;
    double mejorCoste = numeric_limits<double>::infinity();

    tspBacktracking(0, 1, 0.0, estacionesTuristicas, distMatriz, usado, caminoActual, mejorCoste, mejorCamino);

    auto t1 = chrono::high_resolution_clock::now();
    double us = chrono::duration<double, micro>(t1 - t0).count();

    return {mejorCoste, us, mejorCamino};
}

// [Tema 4, 87 y 91] 6. Heurística voraz (vecino más cercano) para TSP en O(k^2)
ResultadoTSP GrafoMetro::tspHeuristica(const vector<int>& estacionesTuristicas) const {
    int k = estacionesTuristicas.size();
    vector<vector<double>> distMatriz(k, vector<double>(k, 0.0));
    for (int i = 0; i < k; ++i) {
        for (int j = 0; j < k; ++j) {
            if (i != j) {
                distMatriz[i][j] = dijkstra(estacionesTuristicas[i], estacionesTuristicas[j]).tiempoTotal;
            }
        }
    }

    auto t0 = chrono::high_resolution_clock::now();
    vector<bool> usado(k, false);
    int actual = 0;
    usado[0] = true;
    double costeTotal = 0.0;
    vector<int> ruta = {estacionesTuristicas[0]};

    // Elige en cada paso la estación no visitada más cercana
    for (int paso = 1; paso < k; ++paso) {
        int mejorSig = -1;
        double mejorDist = numeric_limits<double>::infinity();
        for (int cand = 0; cand < k; ++cand) {
            if (!usado[cand] && distMatriz[actual][cand] < mejorDist) {
                mejorDist = distMatriz[actual][cand];
                mejorSig = cand;
            }
        }
        usado[mejorSig] = true;
        costeTotal += mejorDist;
        ruta.push_back(estacionesTuristicas[mejorSig]);
        actual = mejorSig;
    }
    // Regreso a la estación inicial
    costeTotal += distMatriz[actual][0];
    ruta.push_back(estacionesTuristicas[0]);

    auto t1 = chrono::high_resolution_clock::now();
    double us = chrono::duration<double, micro>(t1 - t0).count();

    return {costeTotal, us, ruta};
}
