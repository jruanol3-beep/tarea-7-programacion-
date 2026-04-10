#include <iostream>
#include <cstring>
#include <cstdio>
#include <cstdlib>

using namespace std;

const char *NOMBRE_ARCHIVO = "archivo.dat";
const char *ARCHIVO_TEMP   = "archivo_temp.dat";

struct Estudiante {
    int  codigo;
    char nombres[50];
    char apellidos[50];
    char telefono[15];   // string para soportar +502-XXXX-XXXX
};


void menu();
void leer();
void crear();
void actualizar();
void borrar();
void buscarPorCodigo();
void buscarPorID();
void limpiarBuffer();
bool archivoExiste();

int main() {
    menu();
    return 0;
}

bool archivoExiste() {
    FILE *archivo = fopen(NOMBRE_ARCHIVO, "rb");
    if (!archivo) return false;
    fclose(archivo);
    return true;
}

void limpiarBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void menu() {
    int opcion;
    do {
        system("cls");
        cout << "+----------------------------------+" << endl;
        cout << "¦   SISTEMA DE GESTION ESTUDIANTES CRUD ¦" << endl;
        cout << "¦---------------------------------------¦" << endl;
        cout << "¦  1. Ver todos los estudiantes         ¦" << endl;
        cout << "¦  2. Agregar estudiante                ¦" << endl;
        cout << "¦  3. Modificar estudiante              ¦" << endl;
        cout << "¦  4. Eliminar estudiante               ¦" << endl;
        cout << "¦  5. Buscar por Codigo                 ¦" << endl;
        cout << "¦  6. Buscar por ID                     ¦" << endl;
        cout << "¦  0. Salir                             ¦" << endl;
        cout << "+---------------------------------------+" << endl;
        cout << "Seleccione una opcion: ";
        cin  >> opcion;
        limpiarBuffer();

        switch (opcion) {
            case 1: leer();            break;
            case 2: crear();           break;
            case 3: actualizar();      break;
            case 4: borrar();          break;
            case 5: buscarPorCodigo(); break;
            case 6: buscarPorID();     break;
            case 0: cout << "Saliendo..." << endl; break;
            default: cout << "Opcion invalida." << endl;
        }

        if (opcion != 0) {
            cout << "\nPresione ENTER para continuar...";
            limpiarBuffer();
        }

    } while (opcion != 0);
}

//registros 
void leer() {
    system("cls");

    if (!archivoExiste()) {
        cout << "No existe el archivo de datos aun." << endl;
        return;
    }

    FILE *archivo = fopen(NOMBRE_ARCHIVO, "rb");
    if (!archivo) {
        cout << "Error al abrir el archivo." << endl;
        return;
    }

    Estudiante est;
    int id = 0;
    bool hayRegistros = false;

    cout << "---------------------------------------------------------------" << endl;
    cout << " ID  | Codigo |       Nombres      |      Apellidos     | Telefono      " << endl;
    cout << "---------------------------------------------------------------" << endl;

    while (fread(&est, sizeof(Estudiante), 1, archivo) == 1) {
        printf(" %-4d| %-6d | %-18s | %-18s | %-13s\n",
               id, est.codigo, est.nombres, est.apellidos, est.telefono);
        id++;
        hayRegistros = true;
    }

    if (!hayRegistros)
        cout << "  No hay estudiantes registrados." << endl;

    cout << "---------------------------------------------------------------" << endl;
    fclose(archivo);
}

// agregar mas regristros
void crear() {
    system("cls");
    FILE *archivo = fopen(NOMBRE_ARCHIVO, "ab");
    if (!archivo) {
        cout << "Error al abrir el archivo." << endl;
        return;
    }

    char res;
    Estudiante est;

    do {
        cout << "\n-- Nuevo Estudiante ------------------" << endl;

        cout << "Codigo   : ";
        cin  >> est.codigo;
        limpiarBuffer();

        cout << "Nombres  : ";
        cin.getline(est.nombres, 50);

        cout << "Apellidos: ";
        cin.getline(est.apellidos, 50);

        cout << "Telefono : ";
        cin.getline(est.telefono, 15);

        fwrite(&est, sizeof(Estudiante), 1, archivo);
        cout << "? Estudiante guardado correctamente." << endl;

        cout << "¿Desea ingresar otro estudiante? (s/n): ";
        cin  >> res;
        limpiarBuffer();

    } while (res == 's' || res == 'S');

    fclose(archivo);
    leer();
}

// actualizar resgistro por id
void actualizar() {
    system("cls");
    leer();

    FILE *archivo = fopen(NOMBRE_ARCHIVO, "r+b");
    if (!archivo) {
        cout << "Error al abrir el archivo." << endl;
        return;
    }

    // total de registros
    fseek(archivo, 0, SEEK_END);
    long total = ftell(archivo) / sizeof(Estudiante);

    if (total == 0) {
        cout << "No hay registros para modificar." << endl;
        fclose(archivo);
        return;
    }

    int id;
    cout << "\nIngrese el ID a modificar (0 - " << total - 1 << "): ";
    cin  >> id;
    limpiarBuffer();

    if (id < 0 || id >= total) {
        cout << "ID invalido." << endl;
        fclose(archivo);
        return;
    }

    Estudiante est;
    cout << "\n-- Nuevos Datos ----------------------" << endl;

    cout << "Codigo   : ";
    cin  >> est.codigo;
    limpiarBuffer();

    cout << "Nombres  : ";
    cin.getline(est.nombres, 50);

    cout << "Apellidos: ";
    cin.getline(est.apellidos, 50);

    cout << "Telefono : ";
    cin.getline(est.telefono, 15);

    fseek(archivo, id * sizeof(Estudiante), SEEK_SET);
    fwrite(&est, sizeof(Estudiante), 1, archivo);

    cout << "? Registro actualizado correctamente." << endl;
    fclose(archivo);
    leer();
}

//eliminar por id 
void borrar() {
    system("cls");
    leer();

    FILE *archivo = fopen(NOMBRE_ARCHIVO, "rb");
    if (!archivo) {
        cout << "Error al abrir el archivo." << endl;
        return;
    }

    fseek(archivo, 0, SEEK_END);
    long total = ftell(archivo) / sizeof(Estudiante);

    if (total == 0) {
        cout << "No hay registros para eliminar." << endl;
        fclose(archivo);
        return;
    }

    int id;
    cout << "\nIngrese el ID a eliminar (0 - " << total - 1 << "): ";
    cin  >> id;
    limpiarBuffer();

    if (id < 0 || id >= total) {
        cout << "ID invalido." << endl;
        fclose(archivo);
        return;
    }

    // Confirmar eliminacin
    char conf;
    cout << "¿Confirma la eliminacion del ID " << id << "? (s/n): ";
    cin  >> conf;
    limpiarBuffer();
    if (conf != 's' && conf != 'S') {
        cout << "Operacion cancelada." << endl;
        fclose(archivo);
        return;
    }

    FILE *temp = fopen(ARCHIVO_TEMP, "wb");
    if (!temp) {
        cout << "Error al crear archivo temporal." << endl;
        fclose(archivo);
        return;
    }

    Estudiante est;
    int id_n = 0;
    fseek(archivo, 0, SEEK_SET);

    while (fread(&est, sizeof(Estudiante), 1, archivo) == 1) {
        if (id_n != id)
            fwrite(&est, sizeof(Estudiante), 1, temp);
        id_n++;
    }

    fclose(archivo);
    fclose(temp);

    // Reemplazar archivo original con el temporal
    remove(NOMBRE_ARCHIVO);
    rename(ARCHIVO_TEMP, NOMBRE_ARCHIVO);

    cout << "? Registro eliminado correctamente." << endl;
    leer();
}

// buscar por codigo
void buscarPorCodigo() {
    system("cls");

    FILE *archivo = fopen(NOMBRE_ARCHIVO, "rb");
    if (!archivo) {
        cout << "No existe el archivo de datos." << endl;
        return;
    }

    int cod;
    cout << "Ingrese el Codigo a buscar: ";
    cin  >> cod;
    limpiarBuffer();

    Estudiante est;
    int id = 0;
    bool encontrado = false;

    cout << "\n-------------------------------------------" << endl;
    while (fread(&est, sizeof(Estudiante), 1, archivo) == 1) {
        if (est.codigo == cod) {
            cout << " ID       : " << id        << endl;
            cout << " Codigo   : " << est.codigo    << endl;
            cout << " Nombres  : " << est.nombres   << endl;
            cout << " Apellidos: " << est.apellidos << endl;
            cout << " Telefono : " << est.telefono  << endl;
            cout << "-------------------------------------------" << endl;
            encontrado = true;
        }
        id++;
    }

    if (!encontrado)
        cout << "No se encontro ningun estudiante con ese codigo." << endl;

    fclose(archivo);
}

// buscar por id
void buscarPorID() {
    system("cls");

    FILE *archivo = fopen(NOMBRE_ARCHIVO, "rb");
    if (!archivo) {
        cout << "No existe el archivo de datos." << endl;
        return;
    }

    fseek(archivo, 0, SEEK_END);
    long total = ftell(archivo) / sizeof(Estudiante);

    if (total == 0) {
        cout << "No hay registros." << endl;
        fclose(archivo);
        return;
    }

    int pos;
    cout << "Ingrese el ID a buscar (0 - " << total - 1 << "): ";
    cin  >> pos;
    limpiarBuffer();

    if (pos < 0 || pos >= total) {
        cout << "ID invalido." << endl;
        fclose(archivo);
        return;
    }

    Estudiante est;
    fseek(archivo, pos * sizeof(Estudiante), SEEK_SET);
    fread(&est, sizeof(Estudiante), 1, archivo);

    cout << "\n-------------------------------------------" << endl;
    cout << " ID       : " << pos           << endl;
    cout << " Codigo   : " << est.codigo    << endl;
    cout << " Nombres  : " << est.nombres   << endl;
    cout << " Apellidos: " << est.apellidos << endl;
    cout << " Telefono : " << est.telefono  << endl;
    cout << "-------------------------------------------" << endl;

    fclose(archivo);
}
