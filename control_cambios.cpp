#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <sstream>
#include <ctime>
#include <iomanip>

using namespace std;

// Estructura para almacenar un cambio
struct Cambio {
    int numero;
    string fecha;
    string descripcion;
    string seccion;
    string versionAnterior;
    string versionNueva;
    string responsable;
    string estado; // "Aprobado" o "Pendiente"
};

const string ARCHIVO = "control_cambios.txt";

// Función para obtener la fecha actual
string obtenerFechaActual() {
    time_t ahora = time(0);
    struct tm *tiempoLocal = localtime(&ahora);
    stringstream ss;
    ss << put_time(tiempoLocal, "%Y-%m-%d");
    return ss.str();
}

// Función auxiliar para limpiar espacios
string limpiar(string str) {
    if (str.length() > 0 && str[0] == ' ') {
        return str.substr(1);
    }
    return str;
}

// Función para cargar cambios del archivo
vector<Cambio> cargarCambios() {
    vector<Cambio> cambios;
    ifstream archivo(ARCHIVO);
    
    if (!archivo.is_open()) {
        return cambios; // Archivo no existe, retorna vector vacío
    }
    
    string linea;
    while (getline(archivo, linea)) {
        if (linea.empty()) continue;
        
        try {
            Cambio cambio;
            stringstream ss(linea);
            string token;
            int indice = 0;
            
            while (getline(ss, token, '|')) {
                token = limpiar(token); // Elimina espacio inicial si existe
                
                switch(indice) {
                    case 0: cambio.numero = stoi(token); break;
                    case 1: cambio.fecha = token; break;
                    case 2: cambio.descripcion = token; break;
                    case 3: cambio.seccion = token; break;
                    case 4: cambio.versionAnterior = token; break;
                    case 5: cambio.versionNueva = token; break;
                    case 6: cambio.responsable = token; break;
                    case 7: cambio.estado = token; break;
                }
                indice++;
            }
            
            // Solo agrega si tiene todos los campos
            if (indice == 8) {
                cambios.push_back(cambio);
            }
        } catch (const exception& e) {
            // Ignora líneas mal formadas
            cerr << "Advertencia: Línea mal formada ignorada: " << linea << endl;
            continue;
        }
    }
    
    archivo.close();
    return cambios;
}

// Función para guardar cambios en archivo
void guardarCambios(const vector<Cambio>& cambios) {
    ofstream archivo(ARCHIVO);
    
    if (!archivo.is_open()) {
        cout << "Error: No se pudo abrir el archivo para guardar." << endl;
        return;
    }
    
    for (const auto& cambio : cambios) {
        archivo << cambio.numero << "|" 
                << cambio.fecha << "|"
                << cambio.descripcion << "|"
                << cambio.seccion << "|"
                << cambio.versionAnterior << "|"
                << cambio.versionNueva << "|"
                << cambio.responsable << "|"
                << cambio.estado << endl;
    }
    
    archivo.close();
}

// Función para obtener el próximo número de cambio
int obtenerProximoNumero(const vector<Cambio>& cambios) {
    if (cambios.empty()) return 1;
    return cambios.back().numero + 1;
}

// Función para agregar un nuevo cambio
void agregarCambio(vector<Cambio>& cambios) {
    cout << "\n=== AGREGAR NUEVO CAMBIO ===" << endl;
    
    Cambio nuevoCambio;
    nuevoCambio.numero = obtenerProximoNumero(cambios);
    
    cout << "Número de cambio (asignado automáticamente): " << nuevoCambio.numero << endl;
    
    cout << "Fecha (YYYY-MM-DD) [Enter para hoy (" << obtenerFechaActual() << ")]: ";
    getline(cin, nuevoCambio.fecha);
    if (nuevoCambio.fecha.empty()) {
        nuevoCambio.fecha = obtenerFechaActual();
    }
    
    cout << "Descripción del cambio: ";
    getline(cin, nuevoCambio.descripcion);
    
    cout << "Sección/Apartado afectado: ";
    getline(cin, nuevoCambio.seccion);
    
    cout << "Versión anterior: ";
    getline(cin, nuevoCambio.versionAnterior);
    
    cout << "Versión nueva: ";
    getline(cin, nuevoCambio.versionNueva);
    
    cout << "Responsable: ";
    getline(cin, nuevoCambio.responsable);
    
    cout << "Estado (Aprobado/Pendiente): ";
    getline(cin, nuevoCambio.estado);
    if (nuevoCambio.estado != "Aprobado" && nuevoCambio.estado != "Pendiente") {
        nuevoCambio.estado = "Pendiente";
    }
    
    cambios.push_back(nuevoCambio);
    guardarCambios(cambios);
    
    cout << "\n✓ Cambio agregado exitosamente." << endl;
}

// Función para listar todos los cambios
void listarCambios(const vector<Cambio>& cambios) {
    cout << "\n=== LISTA DE CAMBIOS ===" << endl;
    
    if (cambios.empty()) {
        cout << "No hay cambios registrados." << endl;
        return;
    }
    
    cout << left << setw(4) << "No." 
         << setw(12) << "Fecha" 
         << setw(20) << "Descripción" 
         << setw(15) << "Sección" 
         << setw(15) << "Responsable" 
         << setw(12) << "Estado" << endl;
    cout << string(90, '-') << endl;
    
    for (const auto& cambio : cambios) {
        cout << left << setw(4) << cambio.numero
             << setw(12) << cambio.fecha
             << setw(20) << (cambio.descripcion.length() > 19 ? 
                             cambio.descripcion.substr(0, 16) + "..." : cambio.descripcion)
             << setw(15) << (cambio.seccion.length() > 14 ? 
                             cambio.seccion.substr(0, 11) + "..." : cambio.seccion)
             << setw(15) << (cambio.responsable.length() > 14 ? 
                             cambio.responsable.substr(0, 11) + "..." : cambio.responsable)
             << setw(12) << cambio.estado << endl;
    }
}

// Función para buscar cambios
void buscarCambios(const vector<Cambio>& cambios) {
    cout << "\n=== BUSCAR CAMBIOS ===" << endl;
    cout << "Buscar por: " << endl;
    cout << "1. Número" << endl;
    cout << "2. Descripción" << endl;
    cout << "3. Responsable" << endl;
    cout << "4. Estado" << endl;
    cout << "Selecciona una opción: ";
    
    int opcion;
    cin >> opcion;
    cin.ignore();
    
    vector<Cambio> resultados;
    
    switch (opcion) {
        case 1: {
            int numero;
            cout << "Ingresa el número de cambio: ";
            cin >> numero;
            cin.ignore();
            
            for (const auto& cambio : cambios) {
                if (cambio.numero == numero) {
                    resultados.push_back(cambio);
                }
            }
            break;
        }
        case 2: {
            string descripcion;
            cout << "Ingresa parte de la descripción: ";
            getline(cin, descripcion);
            
            for (const auto& cambio : cambios) {
                if (cambio.descripcion.find(descripcion) != string::npos) {
                    resultados.push_back(cambio);
                }
            }
            break;
        }
        case 3: {
            string responsable;
            cout << "Ingresa el responsable: ";
            getline(cin, responsable);
            
            for (const auto& cambio : cambios) {
                if (cambio.responsable.find(responsable) != string::npos) {
                    resultados.push_back(cambio);
                }
            }
            break;
        }
        case 4: {
            string estado;
            cout << "Ingresa el estado (Aprobado/Pendiente): ";
            getline(cin, estado);
            
            for (const auto& cambio : cambios) {
                if (cambio.estado == estado) {
                    resultados.push_back(cambio);
                }
            }
            break;
        }
        default:
            cout << "Opción inválida." << endl;
            return;
    }
    
    if (resultados.empty()) {
        cout << "No se encontraron resultados." << endl;
    } else {
        cout << "\n=== RESULTADOS ===" << endl;
        for (const auto& cambio : resultados) {
            cout << "\nNúmero: " << cambio.numero << endl;
            cout << "Fecha: " << cambio.fecha << endl;
            cout << "Descripción: " << cambio.descripcion << endl;
            cout << "Sección: " << cambio.seccion << endl;
            cout << "Versión anterior: " << cambio.versionAnterior << endl;
            cout << "Versión nueva: " << cambio.versionNueva << endl;
            cout << "Responsable: " << cambio.responsable << endl;
            cout << "Estado: " << cambio.estado << endl;
        }
    }
}

// Función para editar un cambio
void editarCambio(vector<Cambio>& cambios) {
    cout << "\n=== EDITAR CAMBIO ===" << endl;
    
    int numero;
    cout << "Ingresa el número de cambio a editar: ";
    cin >> numero;
    cin.ignore();
    
    for (auto& cambio : cambios) {
        if (cambio.numero == numero) {
            cout << "\nDatos actuales:" << endl;
            cout << "Descripción: " << cambio.descripcion << endl;
            cout << "Responsable: " << cambio.responsable << endl;
            cout << "Estado: " << cambio.estado << endl;
            
            cout << "\nDejar en blanco para no cambiar." << endl;
            
            string temp;
            cout << "Nueva descripción: ";
            getline(cin, temp);
            if (!temp.empty()) cambio.descripcion = temp;
            
            cout << "Nuevo responsable: ";
            getline(cin, temp);
            if (!temp.empty()) cambio.responsable = temp;
            
            cout << "Nuevo estado (Aprobado/Pendiente): ";
            getline(cin, temp);
            if (!temp.empty()) cambio.estado = temp;
            
            guardarCambios(cambios);
            cout << "\n✓ Cambio actualizado exitosamente." << endl;
            return;
        }
    }
    
    cout << "Cambio no encontrado." << endl;
}

// Función para eliminar un cambio
void eliminarCambio(vector<Cambio>& cambios) {
    cout << "\n=== ELIMINAR CAMBIO ===" << endl;
    
    int numero;
    cout << "Ingresa el número de cambio a eliminar: ";
    cin >> numero;
    cin.ignore();
    
    for (int i = 0; i < cambios.size(); i++) {
        if (cambios[i].numero == numero) {
            cout << "¿Está seguro que desea eliminar este cambio? (S/N): ";
            char confirmacion;
            cin >> confirmacion;
            cin.ignore();
            
            if (confirmacion == 'S' || confirmacion == 's') {
                cambios.erase(cambios.begin() + i);
                guardarCambios(cambios);
                cout << "✓ Cambio eliminado exitosamente." << endl;
            } else {
                cout << "Operación cancelada." << endl;
            }
            return;
        }
    }
    
    cout << "Cambio no encontrado." << endl;
}

// Función para generar reporte
void generarReporte(const vector<Cambio>& cambios) {
    cout << "\n=== GENERAR REPORTE ===" << endl;
    
    string nombreArchivo;
    cout << "Nombre del archivo de reporte (sin extensión): ";
    getline(cin, nombreArchivo);
    nombreArchivo += ".txt";
    
    ofstream reporte(nombreArchivo);
    
    if (!reporte.is_open()) {
        cout << "Error: No se pudo crear el archivo de reporte." << endl;
        return;
    }
    
    reporte << "=====================================" << endl;
    reporte << "REPORTE DE CONTROL DE CAMBIOS" << endl;
    reporte << "=====================================" << endl;
    reporte << "Generado: " << obtenerFechaActual() << endl;
    reporte << "=====================================" << endl << endl;
    
    reporte << "RESUMEN:" << endl;
    int totalCambios = cambios.size();
    int aprobados = 0, pendientes = 0;
    
    for (const auto& cambio : cambios) {
        if (cambio.estado == "Aprobado") aprobados++;
        else pendientes++;
    }
    
    reporte << "Total de cambios: " << totalCambios << endl;
    reporte << "Aprobados: " << aprobados << endl;
    reporte << "Pendientes: " << pendientes << endl << endl;
    
    reporte << "=====================================" << endl;
    reporte << "DETALLE DE CAMBIOS" << endl;
    reporte << "=====================================" << endl << endl;
    
    for (const auto& cambio : cambios) {
        reporte << "Cambio #" << cambio.numero << endl;
        reporte << "Fecha: " << cambio.fecha << endl;
        reporte << "Descripción: " << cambio.descripcion << endl;
        reporte << "Sección: " << cambio.seccion << endl;
        reporte << "Versión anterior: " << cambio.versionAnterior << endl;
        reporte << "Versión nueva: " << cambio.versionNueva << endl;
        reporte << "Responsable: " << cambio.responsable << endl;
        reporte << "Estado: " << cambio.estado << endl;
        reporte << "-------------------------------------" << endl << endl;
    }
    
    reporte.close();
    cout << "\n✓ Reporte generado exitosamente en: " << nombreArchivo << endl;
}

// Menú principal
void mostrarMenu() {
    cout << "\n=====================================" << endl;
    cout << "SISTEMA DE CONTROL DE CAMBIOS" << endl;
    cout << "=====================================" << endl;
    cout << "1. Agregar nuevo cambio" << endl;
    cout << "2. Listar todos los cambios" << endl;
    cout << "3. Buscar cambios" << endl;
    cout << "4. Editar cambio" << endl;
    cout << "5. Eliminar cambio" << endl;
    cout << "6. Generar reporte" << endl;
    cout << "7. Salir" << endl;
    cout << "=====================================" << endl;
    cout << "Selecciona una opción: ";
}

// Función principal
int main() {
    vector<Cambio> cambios = cargarCambios();
    int opcion;
    
    while (true) {
        mostrarMenu();
        cin >> opcion;
        cin.ignore();
        
        switch (opcion) {
            case 1:
                agregarCambio(cambios);
                break;
            case 2:
                listarCambios(cambios);
                break;
            case 3:
                buscarCambios(cambios);
                break;
            case 4:
                editarCambio(cambios);
                break;
            case 5:
                eliminarCambio(cambios);
                break;
            case 6:
                generarReporte(cambios);
                break;
            case 7:
                cout << "\n¡Hasta luego!" << endl;
                return 0;
            default:
                cout << "Opción inválida. Intenta de nuevo." << endl;
        }
    }
    
    return 0;
}
