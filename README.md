*Este proyecto ha sido creado como parte del currículo de 42 por asanz-al, anmarti2.*

# Push_swap

Proyecto del Common Core de 42 Barcelona desarrollado conjuntamente por **asanz-al** y **anmarti2**.

## 📌 Descripción

El objetivo de **push_swap** es ordenar una pila de números enteros recibida por argumentos utilizando dos pilas (`a` y `b`) y un conjunto limitado de instrucciones, optimizando al máximo el número total de operaciones ejecutadas.

El programa recibe como parámetro la pila `a` formateada como una lista de enteros (el primer argumento es el que está encima de la pila) y calcula e imprime en la salida estándar la secuencia de instrucciones más corta posible para dejar los números ordenados de menor a mayor en la pila `a`. Si los parámetros ya están ordenados o no se reciben argumentos, el programa no imprime nada; en caso de error (argumentos no numéricos, duplicados o fuera del rango de un `int`), muestra `Error` por la salida de error estándar.

### 🕹️ Operaciones permitidas

| Operación | Descripción | 
| ----- | ----- | 
| `sa` / `sb` / `ss` | Intercambia los 2 primeros elementos del stack `a`, `b` o ambos a la vez. | 
| `pa` / `pb` | Toma el primer elemento del stack opuesto y lo pone encima (`pb` manda de `a` a `b`). | 
| `ra` / `rb` / `rr` | Rota el stack hacia arriba: el primer elemento pasa a ser el último. | 
| `rra` / `rrb` / `rrr` | Rota el stack hacia abajo: el último elemento pasa a ser el primero. | 

## 🚀 Instrucciones

### Requisitos previos

* Compilador de C (`cc` o `gcc`)

* `make`

### Compilación

El proyecto cuenta con un `Makefile` con las reglas habituales (`all`, `clean`, `fclean`, `re`). Clona el repositorio y compila el ejecutable con:

```
make

```

### Ejecución

Puedes ejecutar el programa pasando los números como argumentos individuales o dentro de una única cadena de texto entre comillas:

```
# Ejecutar con una lista de números
./push_swap 2 1 3 6 5 8

# Ejecutar pasando una cadena entre comillas
./push_swap "2 1 3 6 5 8"

```

*(Opcional)* Si dispones del binario `checker` proporcionado por 42, puedes verificar que la salida ordena correctamente la pila:

```
ARG="4 67 3 87 23"; ./push_swap $ARG | ./checker_OS $ARG

```

## 📚 Recursos

### Referencias y documentación

* **Algoritmos de ordenación y estructuras de datos:** Documentación general sobre pilas (*stacks*), listas doblemente enlazadas y complejidad algorítmica ($O(n \log n)$ vs $O(n^2)$).

* **Algoritmo Radix Sort:** Artículos y visualizadores de la comunidad de 42 sobre optimización de movimientos en `push_swap` (cálculo de costes de rotación y *chunks*).

* **Push Swap Visualizer:** Herramienta gráfica utilizada para depurar y observar el comportamiento de las pilas en tiempo real.

### Uso de Inteligencia Artificial

De acuerdo con las directrices del proyecto, se ha hecho un uso responsable de herramientas de IA como apoyo durante el desarrollo:

* **Comprensión conceptual:** Consulta de ejemplos teóricos sobre el funcionamiento y la complejidad de distintos algoritmos de ordenación adaptados a dos pilas.

* **Depuración y casos límite (Edge cases):** Generación de baterías de pruebas con números aleatorios y casos extremos (`INT_MAX`, `INT_MIN`, cadenas vacías, espacios múltiples) para validar el parseo de argumentos y evitar fugas de memoria (*memory leaks*).

* **Documentación:** Estructuración y redacción inicial de este archivo `README.md`.

*(Nota: Todo el código fuente en C ha sido diseñado, escrito y comprendido íntegramente por los autores).*

## 👥 Autores

* **Alberto Sanz Alonso** (`@asanz-al`)

* **Andreu Martins** (`@anmarti2`)