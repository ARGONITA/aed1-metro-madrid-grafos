import os

# 60 estaciones representativas del núcleo central del Metro de Madrid
ESTACIONES = [
    # Línea 1 (eje norte-sur)
    "Plaza de Castilla", "Valdeacederas", "Tetuán", "Estrecho", "Alvarado",
    "Cuatro Caminos", "Ríos Rosas", "Iglesia", "Bilbao", "Tribunal",
    "Gran Vía", "Sol", "Tirso de Molina", "Antón Martín", "Estación del Arte",
    "Atocha", "Menéndez Pelayo", "Pacífico", "Puente de Vallecas", "Nueva Numancia",
    # Línea 2 (eje este-oeste)
    "Ventas", "Manuel Becerra", "Goya", "Príncipe de Vergara", "Retiro",
    "Banco de España", "Sevilla", "Ópera", "Santo Domingo", "Noviciado",
    "San Bernardo", "Quevedo", "Canal",
    # Línea 3 (eje central-sur)
    "Moncloa", "Argüelles", "Ventura Rodríguez", "Plaza de España", "Callao",
    "Lavapiés", "Embajadores", "Palos de la Frontera", "Delicias", "Legazpi",
    # Línea 4 y 5 (conexiones noreste-suroeste)
    "Alonso Martínez", "Colón", "Serrano", "Velázquez", "Lista",
    "Diego de León", "Avenida de América", "Núñez de Balboa", "Rubén Darío",
    "Chueca", "Acacias", "Pirámides", "Marqués de Vadillo",
    # Línea 6 (circular) y accesos oeste/este
    "Nuevos Ministerios", "Príncipe Pío", "Lago", "Batán",
]

# Aseguramos exactamente 60 estaciones únicas
assert len(ESTACIONES) == 60, f"Se esperaban 60 estaciones y hay {len(ESTACIONES)}"

# 82 tramos bidireccionales: (origen, destino, tiempo_minutos)
TRAMOS_BRUTOS = [
    # Línea 1 (19 tramos)
    ("Plaza de Castilla", "Valdeacederas", 2.0),
    ("Valdeacederas", "Tetuán", 1.5),
    ("Tetuán", "Estrecho", 1.5),
    ("Estrecho", "Alvarado", 1.5),
    ("Alvarado", "Cuatro Caminos", 1.5),
    ("Cuatro Caminos", "Ríos Rosas", 2.0),
    ("Ríos Rosas", "Iglesia", 1.5),
    ("Iglesia", "Bilbao", 2.0),
    ("Bilbao", "Tribunal", 1.5),
    ("Tribunal", "Gran Vía", 1.5),
    ("Gran Vía", "Sol", 1.5),
    ("Sol", "Tirso de Molina", 1.5),
    ("Tirso de Molina", "Antón Martín", 1.5),
    ("Antón Martín", "Estación del Arte", 1.5),
    ("Estación del Arte", "Atocha", 2.0),
    ("Atocha", "Menéndez Pelayo", 2.0),
    ("Menéndez Pelayo", "Pacífico", 2.0),
    ("Pacífico", "Puente de Vallecas", 2.5),
    ("Puente de Vallecas", "Nueva Numancia", 2.0),
    # Línea 2 (13 tramos)
    ("Ventas", "Manuel Becerra", 2.5),
    ("Manuel Becerra", "Goya", 2.0),
    ("Goya", "Príncipe de Vergara", 1.5),
    ("Príncipe de Vergara", "Retiro", 2.0),
    ("Retiro", "Banco de España", 2.0),
    ("Banco de España", "Sevilla", 1.5),
    ("Sevilla", "Sol", 1.5),
    ("Sol", "Ópera", 2.0),
    ("Ópera", "Santo Domingo", 1.5),
    ("Santo Domingo", "Noviciado", 1.5),
    ("Noviciado", "San Bernardo", 1.5),
    ("San Bernardo", "Quevedo", 2.0),
    ("Quevedo", "Canal", 1.5),
    ("Canal", "Cuatro Caminos", 2.0),
    # Línea 3 (11 tramos)
    ("Moncloa", "Argüelles", 2.0),
    ("Argüelles", "Ventura Rodríguez", 1.5),
    ("Ventura Rodríguez", "Plaza de España", 1.5),
    ("Plaza de España", "Callao", 2.0),
    ("Callao", "Sol", 1.5),
    ("Sol", "Lavapiés", 2.0),
    ("Lavapiés", "Embajadores", 1.5),
    ("Embajadores", "Palos de la Frontera", 2.0),
    ("Palos de la Frontera", "Delicias", 2.0),
    ("Delicias", "Legazpi", 2.5),
    # Línea 4 (9 tramos)
    ("Argüelles", "San Bernardo", 2.5),
    ("San Bernardo", "Bilbao", 1.5),
    ("Bilbao", "Alonso Martínez", 2.0),
    ("Alonso Martínez", "Colón", 1.5),
    ("Colón", "Serrano", 2.0),
    ("Serrano", "Velázquez", 1.5),
    ("Velázquez", "Goya", 2.0),
    ("Goya", "Lista", 1.5),
    ("Lista", "Diego de León", 2.0),
    ("Diego de León", "Avenida de América", 2.0),
    # Línea 5 y enlaces (12 tramos)
    ("Alonso Martínez", "Chueca", 1.5),
    ("Chueca", "Gran Vía", 1.5),
    ("Gran Vía", "Callao", 1.5),
    ("Callao", "Ópera", 1.5),
    ("Ópera", "Embajadores", 3.5),
    ("Embajadores", "Acacias", 1.5),
    ("Acacias", "Pirámides", 2.0),
    ("Pirámides", "Marqués de Vadillo", 2.5),
    ("Núñez de Balboa", "Velázquez", 1.5),
    ("Núñez de Balboa", "Diego de León", 2.0),
    ("Núñez de Balboa", "Avenida de América", 2.5),
    ("Rubén Darío", "Alonso Martínez", 2.0),
    ("Rubén Darío", "Núñez de Balboa", 2.0),
    ("Rubén Darío", "Nuevos Ministerios", 3.0),
    # Línea 6 (circular) y ramales oeste (16 tramos)
    ("Moncloa", "Príncipe Pío", 3.5),
    ("Príncipe Pío", "Lago", 3.0),
    ("Lago", "Batán", 2.5),
    ("Batán", "Pirámides", 6.0),
    ("Pirámides", "Legazpi", 4.5),
    ("Legazpi", "Pacífico", 4.0),
    ("Pacífico", "Manuel Becerra", 6.0),
    ("Manuel Becerra", "Diego de León", 2.0),
    ("Diego de León", "Avenida de América", 2.0),  # duplicado intencionado para limpiar
    ("Avenida de América", "Nuevos Ministerios", 4.5),
    ("Nuevos Ministerios", "Cuatro Caminos", 2.5),
    ("Cuatro Caminos", "Moncloa", 5.5),
    ("Nuevos Ministerios", "Plaza de Castilla", 4.0),
    ("Príncipe Pío", "Plaza de España", 3.0),
    ("Príncipe Pío", "Ópera", 2.5),
    ("Goya", "Ventas", 3.5),
    ("Atocha", "Legazpi", 5.0),
    ("Embajadores", "Atocha", 3.5),
    ("Delicias", "Atocha", 3.0),
    ("Acacias", "Palos de la Frontera", 2.0),
    ("Iglesia", "Canal", 1.5),
]

def main():
    os.makedirs("datos", exist_ok=True)
    nombre_a_id = {nombre: i for i, nombre in enumerate(ESTACIONES)}

    # Eliminación de duplicados conservando el menor tiempo de trayecto
    aristas = {}
    for u_nom, v_nom, peso in TRAMOS_BRUTOS:
        u = nombre_a_id[u_nom]
        v = nombre_a_id[v_nom]
        clave = (min(u, v), max(u, v))
        if clave not in aristas or peso < aristas[clave]:
            aristas[clave] = peso

    ruta_salida = "datos/metro_madrid.txt"
    with open(ruta_salida, "w", encoding="utf-8") as f:
        f.write(f"{len(ESTACIONES)} {len(aristas)}\n")
        for i, nombre in enumerate(ESTACIONES):
            f.write(f"{i};{nombre}\n")
        for (u, v), peso in sorted(aristas.items()):
            f.write(f"{u} {v} {peso:.1f}\n")

    print(f"Generado {ruta_salida}: {len(ESTACIONES)} estaciones y {len(aristas)} tramos únicos.")

if __name__ == "__main__":
    main()
