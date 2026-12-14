// Planificador de cursos de ABCU - Bastian Garcia
// Se eligió como estructura el vector de objetos Curso

#include <cctype>   // números de curso a mayúsculas con std::toupper
#include <cstddef>  // std::size_t para tamaños e índices
#include <fstream>  // abrir y leer el archivo CSV
#include <iostream> // datos y consola
#include <string>   // cadenas de texto
#include <vector>   // almacenar dinámicamente los cursos y sus prerrequisitos

// Cada objeto representa una línea del archivo de entrada
struct Curso {
    std::string numero;
    std::string titulo;
    std::vector<std::string> prerrequisitos;
};

// Quita espacios de los extremos y el retorno de carro de archivos CRLF
std::string Recortar(const std::string& texto) {
    // Busca la posición del primer carácter que NO pertenezca a este conjunto
    const auto inicio = texto.find_first_not_of(" \t\r\n");

    if (inicio == std::string::npos) {
        return "";
    }

    const auto fin = texto.find_last_not_of(" \t\r\n");

    // substr recibe la posición inicial y la cantidad de caracteres que copiará
    return texto.substr(inicio, fin - inicio + 1);
}

// Elimina espacios de los extremos y convierte el número de curso a mayúsculas
std::string NormalizarNumero(const std::string& texto) {
    std::string numero = Recortar(texto);

    // Recorre la cadena y convierte cada carácter a mayúsculas
    for (char& caracter : numero) {
        caracter = static_cast<char>(
            std::toupper(static_cast<unsigned char>(caracter)));
    }

    return numero;
}

// Separa el formato simple del CSV adjunto y conserva los campos vacíos
std::vector<std::string> DividirCampos(const std::string& linea) {
    std::vector<std::string> campos;
    std::size_t inicio = 0;

    // Extrae cada campo y avanza hasta que no quedan más comas
    while (true) {
        const auto coma = linea.find(',', inicio);
        campos.push_back(Recortar(linea.substr(inicio, coma - inicio)));

        if (coma == std::string::npos) {
            break;
        }

        inicio = coma + 1;
    }
    return campos;
}

// Búsqueda secuencial, devuelve nullptr cuando el curso no existe
const Curso* BuscarCurso(const std::vector<Curso>& cursos, const std::string& numero) {

    // Recorre el vector y compara cada número de curso con el solicitado
    for (const Curso& curso : cursos) {
        if (curso.numero == numero) {
            return &curso;
        }
    }
    return nullptr;
}

// Carga y valida los cursos del CSV, conservando los datos anteriores si falla
bool CargarCursos(const std::string& rutaArchivo, std::vector<Curso>& cursos) {
    std::ifstream archivo(rutaArchivo);

    if (!archivo.is_open()) {
        std::cout << "Error: no se pudo abrir el archivo: " << rutaArchivo << '\n';
        return false;
    }

    // La carga temporal conserva el catálogo anterior si ocurre un error
    std::vector<Curso> temporales;
    std::string linea;
    std::size_t numeroLinea = 0;

    // Lee y procesa cada línea del archivo para crear los objetos Curso
    while (std::getline(archivo, linea)) {
        ++numeroLinea;

        // Admite también un archivo UTF-8 que comience con una marca BOM
        if (numeroLinea == 1 && linea.compare(0, 3, "\xEF\xBB\xBF") == 0) {
            linea.erase(0, 3);
        }

        const std::vector<std::string> campos = DividirCampos(linea);

        if (campos.size() < 2 || campos[0].empty() || campos[1].empty()) {
            std::cout << "Error en la linea " << numeroLinea << ": se requieren numero y titulo del curso.\n";
            return false;
        }

        Curso curso;
        curso.numero = NormalizarNumero(campos[0]);
        curso.titulo = campos[1];

        if (BuscarCurso(temporales, curso.numero) != nullptr) {
            std::cout << "Error en la linea " << numeroLinea << ": curso duplicado: " << curso.numero << '\n';
            return false;
        }

        // Las columnas vacías indican prerrequisitos opcionales
        // Número y título son obligatorios
        // Recorre los campos restantes y agrega los prerrequisitos no vacíos
        for (std::size_t i = 2; i < campos.size(); ++i) {
            const std::string requisito = NormalizarNumero(campos[i]);

            if (!requisito.empty()) {
                curso.prerrequisitos.push_back(requisito);
            }
        }

        temporales.push_back(curso);
    }

    if (archivo.bad()) {
        std::cout << "Error durante la lectura del archivo.\n";
        return false;
    }

    archivo.close();

    if (temporales.empty()) {
        std::cout << "Error: el archivo no contiene cursos.\n";
        return false;
    }

    // Validar después de leer todo permite referencias a cursos que aparecen en líneas posteriores del archivo
    for (const Curso& curso : temporales) {

        // Comprueba que cada prerrequisito exista y sea distinto del propio curso
        for (const std::string& requisito : curso.prerrequisitos) {
            if (requisito == curso.numero) {
                std::cout << "Error: " << curso.numero << " no puede ser su propio prerrequisito.\n";
                return false;
            }

            if (BuscarCurso(temporales, requisito) == nullptr) {
                std::cout << "Error: el prerrequisito " << requisito << " de " << curso.numero << " no existe en el archivo.\n";
                return false;
            }
        }
    }

    // Sustituir, en lugar de acumular, evita duplicados al volver a cargar
    cursos.swap(temporales);

    std::cout << "Se cargaron " << cursos.size() << " cursos correctamente.\n";
    return true;
}

// Mezcla dos intervalos ordenados según el número de curso
// Se ordenan referencias para conservar los objetos del vector original
void MezclarPorNumero(std::vector<const Curso*>& lista,
    std::vector<const Curso*>& auxiliar,
    std::size_t inicio,
    std::size_t medio,
    std::size_t fin) {
    std::size_t i = inicio;
    std::size_t j = medio;
    std::size_t k = inicio;

    // Compara ambas partes y copia al auxiliar el curso con el número menor
    while (i < medio && j < fin) {
        if (lista[i]->numero <= lista[j]->numero) {
            auxiliar[k++] = lista[i++];
        }
        else {
            auxiliar[k++] = lista[j++];
        }
    }

    // Copia los elementos pendientes de la primera parte
    while (i < medio) {
        auxiliar[k++] = lista[i++];
    }

    // Copia los elementos pendientes de la segunda parte
    while (j < fin) {
        auxiliar[k++] = lista[j++];
    }

    // Copia el tramo ordenado del vector auxiliar a la lista
    for (std::size_t posicion = inicio; posicion < fin; ++posicion) {
        lista[posicion] = auxiliar[posicion];
    }
}

// Ordena los cursos por número mediante Merge Sort en O(n log n)
void OrdenarPorNumero(std::vector<const Curso*>& lista,
    std::vector<const Curso*>& auxiliar,
    std::size_t inicio,
    std::size_t fin) {

    // Una parte con cero o un elemento ya está ordenada
    if (fin - inicio <= 1) {
        return;
    }

    const std::size_t medio = inicio + (fin - inicio) / 2;

    // Ordena las dos mitades y después las combina
    OrdenarPorNumero(lista, auxiliar, inicio, medio);
    OrdenarPorNumero(lista, auxiliar, medio, fin);
    MezclarPorNumero(lista, auxiliar, inicio, medio, fin);
}

// Muestra todos los cursos en orden alfanumérico, incluidos los de matemáticas
void ImprimirListaVector(const std::vector<Curso>& cursos) {
    std::vector<const Curso*> lista;

    // Guarda punteros a los cursos para ordenarlos sin copiar sus datos
    for (const Curso& curso : cursos) {
        lista.push_back(&curso);
    }

    std::vector<const Curso*> auxiliar(lista.size());
    OrdenarPorNumero(lista, auxiliar, 0, lista.size());

    std::cout << "A continuacion se muestra la lista de cursos:\n\n";

    // Imprime el número y el título de cada curso en el orden obtenido
    for (const Curso* curso : lista) {
        std::cout << curso->numero << ", " << curso->titulo << '\n';
    }
}

// Busca un curso y muestra su número, título y prerrequisitos
void BuscarYMostrarCurso(const std::vector<Curso>& cursos,
    const std::string& numeroBuscado) {
    const std::string numero = NormalizarNumero(numeroBuscado);

    if (numero.empty()) {
        std::cout << "Error: ingrese un número de curso.\n";
        return;
    }

    const Curso* curso = BuscarCurso(cursos, numero);

    if (curso == nullptr) {
        std::cout << "No se encontro el curso solicitado: " << numero << '\n';
        return;
    }

    std::cout << curso->numero << ", " << curso->titulo << '\n';

    if (curso->prerrequisitos.empty()) {
        std::cout << "Prerrequisitos: ninguno.\n";
        return;
    }

    std::cout << "Prerrequisitos: ";

    // Imprime los números de los prerrequisitos separados por comas
    for (std::size_t i = 0; i < curso->prerrequisitos.size(); ++i) {
        if (i > 0) {
            std::cout << ", ";
        }
        std::cout << curso->prerrequisitos[i];
    }

    std::cout << '\n';

    // Busca cada prerrequisito para mostrar también su título
    for (const std::string& requisito : curso->prerrequisitos) {
        const Curso* previo = BuscarCurso(cursos, requisito);

        if (previo != nullptr) {
            std::cout << "  " << previo->numero
                << ", " << previo->titulo << '\n';
        }
    }
}

// Muestra las opciones disponibles y solicita una selección al usuario
void MostrarMenu() {
    std::cout 
        << "\n1. Cargar la estructura de datos.\n"
        << "2. Imprimir lista de curso.\n"
        << "3. Imprimir el curso.\n"
        << "9. Salir\n\n"
        << "Que le gustaria hacer? ";
}

// Inicia el programa y coordina la carga, el listado y las consultas de cursos mediante switch
int main() {
    std::vector<Curso> cursos;
    bool datosCargados = false;
    bool continuar = true;
    std::string opcion;

    std::cout << "Bienvenido al planificador de cursos.\n";

    // Repite el menú mientras el programa permanezca activo
    while (continuar) {
        MostrarMenu();

        if (!std::getline(std::cin, opcion)) {
            break;
        }

        opcion = Recortar(opcion);

        // Las entradas que no contienen un único carácter van a default
        const char seleccion = opcion.size() == 1 ? opcion[0] : '\0';

        switch (seleccion) {

        case '1': {
            std::string rutaArchivo;
            std::cout << "Ingrese el nombre o la ruta del archivo CSV (con .csv al final): ";

            if (!std::getline(std::cin, rutaArchivo)) {
                continuar = false;
                break;
            }

            if (CargarCursos(Recortar(rutaArchivo), cursos)) {
                datosCargados = true;
            }

            break;
        }

        case '2': {
            if (!datosCargados) {
                std::cout << "Primero debe cargar los datos con la opcion 1.\n";
                break;
            }

            ImprimirListaVector(cursos);
            break;
        }

        case '3': {
            if (!datosCargados) {
                std::cout << "Primero debe cargar los datos con la opcion 1.\n";
                break;
            }

            std::string numeroBuscado;
            std::cout << "Sobre que curso desea informacion? ";

            if (!std::getline(std::cin, numeroBuscado)) {
                continuar = false;
                break;
            }

            BuscarYMostrarCurso(cursos, numeroBuscado);
            break;
        }

        case '9': {
            continuar = false;
            break;
        }

        default: {
            std::cout << (opcion.empty() ? "La entrada vacia" : opcion) << " no es una opcion valida.\n";
            break;
        }
        }
    }

    std::cout << "Gracias por usar el planificador de cursos!\n";
    return 0;
}