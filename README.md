# CS 300: Estructuras de datos y algoritmos

Diseño y la implementación de un planificador de cursos para la Universidad ABC (ABCU). El proyecto permite cargar un catálogo desde un archivo CSV, imprimir los cursos en orden alfanumérico y consultar sus prerrequisitos mediante una aplicación de consola en C++.

- **Proyecto final I:** análisis del tiempo de ejecución y la memoria de un vector, una tabla hash y un árbol binario de búsqueda, junto con la justificación de la estructura seleccionada.
- **Proyecto final II:** implementación del planificador en C++, que utiliza un vector de objetos `Curso` y Merge Sort para ordenar e imprimir el catálogo, incluidos los cursos de matemáticas.

## ¿Cuál fue el problema que estaba resolviendo en los proyectos de este curso?

El problema consistía en facilitar el acceso de los asesores académicos a la información de los cursos de ABCU. Los datos se encontraban en un archivo CSV y era necesario transformarlos en objetos que permitieran consultar el número, el título y los prerrequisitos de cada curso. Además, el programa debía presentar una lista ordenada de todo el catálogo y manejar situaciones como archivos inexistentes, datos incompletos y opciones inválidas del menú.

## ¿Cómo abordé el problema y por qué es importante comprender las estructuras de datos?

Primero desarrollé pseudocódigo y comparé el tiempo de ejecución, el uso de memoria y las ventajas y desventajas de las tres estructuras. Elegí el vector por su sencillez y almacenamiento compacto para el catálogo proporcionado. Después implementé la solución en C++ con búsqueda secuencial y Merge Sort, cuya ordenación tiene un costo de O(n log n). Con esto se comprende que la estructura de datos influye en las operaciones disponibles, el rendimiento y la complejidad del programa, por lo que su elección debe responder a las necesidades del problema.

## ¿Cómo superé los obstáculos que encontré durante las actividades o el proyecto?

Algunos campos vacíos representaban prerrequisitos opcionales y debían aceptarse, mientras que el número y el título seguían siendo obligatorios. También separé la lectura de la validación de prerrequisitos para permitir referencias a cursos que aparecían más adelante en el archivo. Para facilitar las consultas, eliminé espacios de los extremos y convertí los identificadores a mayúsculas. Finalmente, utilicé un vector temporal para que una carga con errores conservara el catálogo anterior y para evitar acumular cursos al recargar el archivo.

## ¿De qué manera este proyecto amplió mi enfoque en el diseño de software y el desarrollo de programas?

Aprendí a definir el formato de entrada, identificar las validaciones necesarias y analizar los costos de las operaciones antes de elegir una implementación. También presté más atención al uso de memoria, ya que para ordenar el listado utilicé punteros a los cursos, conservando los objetos originales sin duplicar sus títulos y prerrequisitos.

## ¿Cómo evolucionó mi forma de escribir programas de fácil mantenimiento, legibles y adaptables?

Organicé el programa en funciones con responsabilidades específicas para recortar texto, normalizar identificadores, separar campos, cargar datos, buscar cursos y ordenar e imprimir el catálogo. Utilicé nombres descriptivos, comentarios breves y un menú con `switch` para que el flujo del programa fuera más fácil de seguir. Las validaciones y los mensajes de error también ayudan a localizar problemas con los datos de entrada. De esta forma facilitamos la modificación de una parte del programa, ya que no concentramos toda la lógica en `main`.
