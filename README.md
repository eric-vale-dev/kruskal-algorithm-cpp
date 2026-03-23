# 🌳 Kruskal's Minimum Spanning Tree (MST)

Este repositorio contiene una implementación eficiente en **C++** del algoritmo de Kruskal para encontrar el Árbol de Expansión Mínima (MST) en un grafo no dirigido y ponderado. 

## 📌 Arquitectura del Proyecto
El programa está diseñado para procesar grafos mediante la lectura dinámica de archivos de texto (`.txt`), separando la estructura de datos de la lógica del algoritmo. 

Una característica particular de esta implementación es el cálculo de costos personalizados: el algoritmo ordena y evalúa las aristas basándose en la suma del **peso de la arista** y un **costo adicional del vértice** asociado, ofreciendo una heurística adaptada a escenarios más complejos.

## Características Técnicas Destacadas
* **Disjoint Set (Union-Find):** Implementación de conjuntos disjuntos para la detección y prevención de ciclos al construir el árbol.
* **Path Compression:** Optimización aplicada en la operación `find` para aplanar la estructura del árbol, reduciendo la complejidad temporal de las búsquedas a casi $O(1)$.
* **File I/O:** Uso de la librería `<fstream>` para inyectar los datos del grafo en tiempo de ejecución de forma limpia y escalable.

## 🛠️ Tecnologías Utilizadas
* **Lenguaje:** C++
* **Conceptos:** Grafos, Árboles de Expansión Mínima, Union-Find, Manejo de Archivos, Ordenamiento (`std::sort`).

## 🚀 Cómo compilar y ejecutar
Para ejecutar este proyecto en entornos basados en Linux, abre tu terminal y sigue estos pasos:

1. Clona el repositorio y navega a la carpeta.
2. Asegúrate de que el archivo `grafo.txt` se encuentre en el mismo directorio que el código fuente.
3. Compila el código:
   ```bash
   g++ kruskal.cpp -o kruskal_app