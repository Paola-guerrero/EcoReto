
#include <iostream>
#include <vector>
#include <string>
#include <sstream>
#include <stdexcept>
#include <fstream>
#include <map>
#include <cctype>

using namespace std;

// Estructura para almacenar los datos de cada residuo
struct Residuo {
    string nombre;
    string categoria;
    double cantidad;
};

// Prototipo de la funcion
void registrarResiduo(vector<Residuo>& residuos);
void consultarResiduos(const vector<Residuo>& residuos);
void buscarResiduo(const vector<Residuo>& residuos);
void mostrarEstadisticas(const vector<Residuo>& residuos);
void consultarPuntos(const vector<Residuo>& residuos);
void guardarResiduos(const vector<Residuo>& residuos);
void cargarResiduos(vector<Residuo>& residuos);
double calcularPesoRecursivo(const vector<Residuo>& residuos, size_t indice);

int main() {

    vector<Residuo> residuos;
    cargarResiduos(residuos);

    int opcion;

    do {

        cout << "\n========== ECORETO ==========" << endl;
        cout << "1. Registrar residuo" << endl;
        cout << "2. Consultar residuos" << endl;
        cout << "3. Buscar residuo" << endl;
        cout << "4. Mostrar estadisticas" << endl;
        cout << "5. Consultar puntos ecologicos" << endl;
        cout << "6. Salir" << endl;
        cout << "=============================" << endl;

        cout << "Seleccione una opcion: ";
        cin >> opcion;

        // Validar que la entrada sea numerica
        if (cin.fail()) {
            cin.clear();
            cin.ignore(1000, '\n');

            cout << "Entrada incorrecta. Ingrese un numero del 1 al 6." << endl;
            continue;
}

        switch (opcion) {

            case 1:
                registrarResiduo(residuos);
                guardarResiduos(residuos);
                break;

            case 2:
                consultarResiduos(residuos);
                break;

            case 3:
                buscarResiduo(residuos);
                break;

            case 4:
                mostrarEstadisticas(residuos);
                break;

            case 5:
                consultarPuntos(residuos);
                break;

            case 6:
                guardarResiduos(residuos);
                cout << "Gracias por utilizar EcoReto." << endl;
                break;

            default:
                cout << "Opcion no valida. Intente nuevamente." << endl;
        }

    } while (opcion != 6);

    return 0;
}

// Funcion para registrar residuos
void registrarResiduo(vector<Residuo>& residuos) {

    Residuo nuevo;

    // Solicitar el nombre del residuo
    cout << "\nIngrese el nombre del residuo: ";
    cin.ignore();
    getline(cin, nuevo.nombre);

    while (nuevo.nombre.find_first_not_of(" \t") == string::npos) {
        cout << "El nombre no puede estar vacio ni contener solo espacios. Intente nuevamente: ";
        getline(cin, nuevo.nombre);
    }

    // Seleccionar la categoria
    int categoria;

    do {

        cout << "\nSeleccione la categoria del residuo:" << endl;
        cout << "1. Plastico" << endl;
        cout << "2. Papel y carton" << endl;
        cout << "3. Vidrio" << endl;
        cout << "4. Metal" << endl;
        cout << "5. Otros" << endl;

        cout << "Seleccione una opcion: ";
        cin >> categoria;
        if (cin.fail()) {
         cin.clear();
         cin.ignore(1000, '\n');
         categoria = 0;

         cout << "Entrada incorrecta. Ingrese un numero del 1 al 5." << endl;
         continue;
        }

        switch (categoria) {

            case 1:
                nuevo.categoria = "Plastico";
                break;

            case 2:
                nuevo.categoria = "Papel y carton";
                break;

            case 3:
                nuevo.categoria = "Vidrio";
                break;

            case 4:
                nuevo.categoria = "Metal";
                break;

            case 5:
                nuevo.categoria = "Otros";
                break;

            default:
                cout << "Categoria no valida. Intente nuevamente." << endl;
        }

    } while (categoria < 1 || categoria > 5);

    
    // Solicitar la cantidad en kilogramos
    string cantidadTexto;
    bool cantidadValida = false;

    do {
        cout << "Ingrese la cantidad en kg: ";
        cin >> cantidadTexto;

        // Reemplazar la coma decimal por un punto
        for (size_t i = 0; i < cantidadTexto.length(); i++) {
            if (cantidadTexto[i] == ',') {
                cantidadTexto[i] = '.';
            }
        }

        // Convertir el texto a numero
        try {
            size_t posicion;
            double cantidad = stod(cantidadTexto, &posicion);

            // Comprobar que toda la entrada sea un numero positivo
            if (posicion == cantidadTexto.length() && cantidad > 0) {
                nuevo.cantidad = cantidad;
                cantidadValida = true;
            } else {
                cout << "Cantidad no valida. Ingrese un numero positivo." << endl;
            }

        } catch (const invalid_argument&) {
            cout << "Entrada incorrecta. Ingrese un numero." << endl;

        } catch (const out_of_range&) {
            cout << "La cantidad ingresada esta fuera del rango permitido." << endl;
        }

    } while (!cantidadValida);

    // Agregar el residuo al vector
    residuos.push_back(nuevo);

    cout << "\nResiduo registrado correctamente." << endl;
}

 // Funcion para consultar los residuos registrados
void consultarResiduos(const vector<Residuo>& residuos) {

    // Verificar si existen residuos registrados
    if (residuos.empty()) {
        cout << "\nNo hay residuos registrados todavia." << endl;
        return;
    }

    cout << "\n===== RESIDUOS REGISTRADOS =====" << endl;

    // Recorrer el vector y mostrar cada residuo
    for (size_t i = 0; i < residuos.size(); i++) {

        cout << "\nResiduo #" << i + 1 << endl;
        cout << "Nombre: " << residuos[i].nombre << endl;
        cout << "Categoria: " << residuos[i].categoria << endl;
        cout << "Cantidad: " << residuos[i].cantidad << " kg" << endl;
    }

    cout << "\n================================" << endl;
}


// Funcion para buscar residuos por nombre
void buscarResiduo(const vector<Residuo>& residuos) {

    // Verificar si existen residuos registrados
    if (residuos.empty()) {
        cout << "\nNo hay residuos registrados para buscar." << endl;
        return;
    }

    string nombreBuscado;
    bool encontrado = false;

    // Solicitar el nombre del residuo
    cout << "\nIngrese el nombre del residuo que desea buscar: ";
    cin.ignore();
    getline(cin, nombreBuscado);
    // Convertir el nombre buscado a minusculas
    for (char& caracter : nombreBuscado) {
         caracter = static_cast<char>(
             tolower(static_cast<unsigned char>(caracter))
        );
   }

    // Recorrer el vector para buscar coincidencias
    for (size_t i = 0; i < residuos.size(); i++) {

        // Convertir el nombre del residuo a minusculas
        string nombreResiduo = residuos[i].nombre;
        for (char& caracter : nombreResiduo) {
            caracter = static_cast<char>(
                tolower(static_cast<unsigned char>(caracter))
            );
        }

        // Comparar los nombres
        if (nombreResiduo == nombreBuscado) {
            cout << "\nResiduo encontrado:" << endl;
            cout << "Nombre: " << residuos[i].nombre << endl;
            cout << "Categoria: " << residuos[i].categoria << endl;
            cout << "Cantidad: " << residuos[i].cantidad << " kg" << endl;
            encontrado = true;
        }
    }

    // Mostrar mensaje si no se encontro el residuo
    if (!encontrado) {
        cout << "\nNo se encontro ningun residuo con ese nombre." << endl;
    }
}

// Funcion para mostrar estadisticas de los residuos
void mostrarEstadisticas(const vector<Residuo>& residuos) {

    // Verificar si existen residuos registrados
    if (residuos.empty()) {
        cout << "\nNo hay residuos registrados para calcular estadisticas." << endl;
        return;
    }

    // Arreglo con los nombres de las categorias
    string categorias[5] = {
        "Plastico",
        "Papel y carton",
        "Vidrio",
        "Metal",
        "Otros"
    };

    // Arreglos para almacenar los resultados
    double estadisticas[5][2] = {};

    double pesoTotal = calcularPesoRecursivo(residuos, 0);

    // Recorrer todos los residuos registrados
    for (size_t i = 0; i < residuos.size(); i++) {


        // Identificar la categoria de cada residuo
        for (int j = 0; j < 5; j++) {

            if (residuos[i].categoria == categorias[j]) {
                estadisticas[j][0]++;
                estadisticas[j][1] += residuos[i].cantidad;
            }
        }
    }

    // Mostrar los resultados generales
    cout << "\n======= ESTADISTICAS DE ECORETO =======" << endl;

    cout << "\nNumero total de registros: "
         << residuos.size() << endl;

    cout << "Peso total recolectado: "
         << pesoTotal << " kg" << endl;

    // Mostrar los resultados por categoria
    cout << "\n--- RESUMEN POR CATEGORIA ---" << endl;

    for (int i = 0; i < 5; i++) {

        cout << "\n" << categorias[i] << ":" << endl;
        cout << "Numero de registros: "
             << estadisticas[i][0] << endl;

        cout << "Peso acumulado: "
             << estadisticas[i][1] << " kg" << endl;
    }

    // Identificar la categoria con mayor peso
    int categoriaMayor = 0;

    for (int i = 1; i < 5; i++) {

        if (estadisticas[i][1] > estadisticas[categoriaMayor][1]) {
            categoriaMayor = i;
        }
    }

    cout << "\nCategoria con mayor cantidad de material: "
         << categorias[categoriaMayor] << endl;

    cout << "Peso acumulado: "
         << estadisticas[categoriaMayor][1] << " kg" << endl;

    cout << "\n======================================" << endl;
}



// Funcion para consultar los puntos ecologicos

void consultarPuntos(const vector<Residuo>& residuos) {

    // Verificar si existen residuos registrados
    if (residuos.empty()) {
        cout << "\nNo hay residuos registrados para calcular puntos." << endl;
        return;
    }

    // Asignar los puntos por kilogramo de cada categoria
    map<string, double> puntosPorCategoria = {
        {"Plastico", 10},
        {"Papel y carton", 8},
        {"Vidrio", 6},
        {"Metal", 12},
        {"Otros", 5}
    };

    double puntosTotales = 0.0;

    // Recorrer los residuos registrados
    for (size_t i = 0; i < residuos.size(); i++) {

        double puntosPorKg = puntosPorCategoria[residuos[i].categoria];

        // Calcular los puntos de cada residuo
        puntosTotales += residuos[i].cantidad * puntosPorKg;
    }

    // Mostrar los puntos acumulados
    cout << "\n======= PUNTOS ECOLOGICOS =======" << endl;
    cout << "Total de puntos acumulados: "
         << puntosTotales << endl;
    cout << "=================================" << endl;
}

// Funcion para cargar los residuos desde un archivo
void cargarResiduos(vector<Residuo>& residuos) {

    ifstream archivo("residuos.txt");

    if (!archivo) {
        return;
    }

    Residuo nuevo;
    string cantidadTexto;

    while (getline(archivo, nuevo.nombre, '|') &&
           getline(archivo, nuevo.categoria, '|') &&
           getline(archivo, cantidadTexto)) {

        try {
            size_t posicion;

            double cantidad = stod(cantidadTexto, &posicion);

            // Comprobar que se haya convertido todo el texto
            if (posicion != cantidadTexto.length() || cantidad <= 0) {
                continue;
            }

            // Comprobar que el registro tenga información
            if (nuevo.nombre.empty() || nuevo.categoria.empty()) {
                continue;
            }

            // Comprobar que la categoría sea válida
            if (nuevo.categoria != "Plastico" &&
                nuevo.categoria != "Papel y carton" &&
                nuevo.categoria != "Vidrio" &&
                nuevo.categoria != "Metal" &&
                nuevo.categoria != "Otros") {
                continue;
            }

            nuevo.cantidad = cantidad;
            residuos.push_back(nuevo);

        } catch (const invalid_argument&) {
            continue;
        } catch (const out_of_range&) {
            continue;
        }
    }

    archivo.close();
}

void guardarResiduos(const vector<Residuo>& residuos) {

    ofstream archivo("residuos.txt");

    if (!archivo) {
        cout << "Error al abrir el archivo para guardar." << endl;
        return;
    }

    for (size_t i = 0; i < residuos.size(); i++) {
        archivo << residuos[i].nombre << "|"
                << residuos[i].categoria << "|"
                << residuos[i].cantidad << endl;
    }

    archivo.close();

    cout << "Registros guardados correctamente." << endl;
}

// Funcion recursiva para calcular el peso total
double calcularPesoRecursivo(const vector<Residuo>& residuos, size_t indice) {

    // Caso base: ya se recorrieron todos los residuos
    if (indice == residuos.size()) {
        return 0;
    }

    // Caso recursivo: sumar el peso actual con el siguiente
    return residuos[indice].cantidad +
           calcularPesoRecursivo(residuos, indice + 1);
}