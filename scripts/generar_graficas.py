import os
import pandas as pd
import matplotlib.pyplot as plt

def main():
    os.makedirs("resultados", exist_ok=True)

    # 1. Gráfica comparativa BFS vs. Dijkstra (Clase P)
    ruta_rutas = "resultados/comparativa_rutas.csv"
    df_rutas = pd.read_csv(ruta_rutas)

    resumen = df_rutas.groupby("algoritmo")[["tiempo_min", "paradas", "nodos_explorados", "tiempo_ejec_us"]].mean()
    print("=== Promedios BFS vs. Dijkstra ===")
    print(resumen.round(3))

    fig, axes = plt.subplots(1, 3, figsize=(14, 4.5))
    colores = ["#2b6cb0", "#dd6b20"]

    resumen["tiempo_min"].plot(kind="bar", ax=axes[0], color=colores, rot=0)
    axes[0].set_title("Tiempo medio de ruta (min)")
    axes[0].set_ylabel("Minutos")
    axes[0].set_xlabel("")
    axes[0].grid(axis="y", linestyle="--", alpha=0.5)

    resumen["paradas"].plot(kind="bar", ax=axes[1], color=colores, rot=0)
    axes[1].set_title("Número medio de paradas")
    axes[1].set_ylabel("Paradas")
    axes[1].set_xlabel("")
    axes[1].grid(axis="y", linestyle="--", alpha=0.5)

    resumen["nodos_explorados"].plot(kind="bar", ax=axes[2], color=colores, rot=0)
    axes[2].set_title("Nodos explorados (media)")
    axes[2].set_ylabel("Nodos")
    axes[2].set_xlabel("")
    axes[2].grid(axis="y", linestyle="--", alpha=0.5)

    fig.suptitle("Comparativa BFS vs. Dijkstra en la red del Metro de Madrid (50 consultas)", fontsize=13)
    plt.tight_layout()
    salida_rutas = "resultados/grafica_bfs_vs_dijkstra.png"
    plt.savefig(salida_rutas, dpi=150)
    plt.close()
    print(f"Gráfica guardada en {salida_rutas}")

    # 2. Gráfica de explosión combinatoria: TSP Exacto vs. Heurística (NP-completo)
    ruta_tsp = "resultados/comparativa_tsp.csv"
    df_tsp = pd.read_csv(ruta_tsp)

    fig, (ax1, ax2) = plt.subplots(1, 2, figsize=(12, 4.8))

    ax1.plot(df_tsp["k_estaciones"], df_tsp["tiempo_exacto_us"], marker="o", label="TSP Exacto (Backtracking + poda)", color="#c53030")
    ax1.plot(df_tsp["k_estaciones"], df_tsp["tiempo_heuristica_us"], marker="s", label="Heurística (Vecino más cercano)", color="#2f855a")
    ax1.set_yscale("log")
    ax1.set_title("Tiempo de ejecución (escala logarítmica)")
    ax1.set_xlabel("Número de estaciones turísticas (k)")
    ax1.set_ylabel("Tiempo (µs)")
    ax1.legend()
    ax1.grid(True, which="both", linestyle="--", alpha=0.4)

    ax2.plot(df_tsp["k_estaciones"], df_tsp["coste_exacto_min"], marker="o", label="Óptimo exacto", color="#c53030")
    ax2.plot(df_tsp["k_estaciones"], df_tsp["coste_heuristica_min"], marker="s", label="Heurística voraz", color="#2f855a")
    ax2.set_title("Calidad de la ruta obtenida")
    ax2.set_xlabel("Número de estaciones turísticas (k)")
    ax2.set_ylabel("Tiempo total del ciclo (min)")
    ax2.legend()
    ax2.grid(True, linestyle="--", alpha=0.4)

    fig.suptitle("Explosión combinatoria en TSP: búsqueda exacta vs. heurística voraz", fontsize=13)
    plt.tight_layout()
    salida_tsp = "resultados/grafica_tsp_np.png"
    plt.savefig(salida_tsp, dpi=150)
    plt.close()
    print(f"Gráfica guardada en {salida_tsp}")

if __name__ == "__main__":
    main()
