#include <iostream>
#include <string>
#include <limits>

using namespace std;

class Alumno {
private:
    string nombres;
    string apellidos;
    string carnet;
    string email;
    string telefono;
    double notas[5];

public:
    void pedirDatos() {
        cout << "\n--- Ingrese Datos del Alumno ---\n";
        cout << "Nombres: ";
        getline(cin, nombres);
        cout << "Apellidos: ";
        getline(cin, apellidos);
        cout << "Carnet: ";
        getline(cin, carnet);
        cout << "Email: ";
        getline(cin, email);
        cout << "Telefono: ";
        getline(cin, telefono);

        for (int i = 0; i < 5; i++) {
            while (true) {
                cout << "  Ingrese nota " << (i + 1) << " (0-10): ";
                if (cin >> notas[i] && notas[i] >= 0 && notas[i] <= 10) {
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    break;
                }
                cout << "  [Error] La nota debe estar entre 0 y 10 puntos. Intente de nuevo.\n";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
            }
        }
    }

    double calcularPromedio() const {
        double suma = 0;
        for (int i = 0; i < 5; i++) {
            suma += notas[i];
        }
        return suma / 5.0;
    }

    void mostrarInformacion() const {
        cout << "---------------------------------------------------------\n";
        cout << "Carnet:    " << carnet << "\n";
        cout << "Alumno:    " << nombres << " " << apellidos << "\n";
        cout << "Email:     " << email << "\n";
        cout << "Telefono:  " << telefono << "\n";
        cout << "Notas:     [";
        for (int i = 0; i < 5; i++) {
            cout << notas[i] << (i < 4 ? ", " : "");
        }
        cout << "]\n";
        cout << "Promedio:  " << calcularPromedio() << "\n";
    }
};

struct Nodo {
    Alumno objetoAlumno;
    Nodo* siguiente;
};

int main() {
    Nodo* inicio = nullptr;
    Nodo* ultimo = nullptr;
    char respuesta;

    do {
        Nodo* nuevoNodo = new Nodo();

        nuevoNodo->objetoAlumno.pedirDatos();
        nuevoNodo->siguiente = nullptr;

        if (inicio == nullptr) {
            inicio = nuevoNodo;
            ultimo = nuevoNodo;
        }
        else {
            ultimo->siguiente = nuevoNodo;
            ultimo = nuevoNodo;
        }

        cout << "\nDesea agregar otro alumno (S/N)? ";
        cin >> respuesta;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

    } while (respuesta == 'S' || respuesta == 's');

    cout << "\n=========================================================\n";
    cout << "           REPORTE FINAL DE ALUMNOS REGISTRADOS          \n";
    cout << "=========================================================\n";

    Nodo* temporal = inicio;
    while (temporal != nullptr) {
        temporal->objetoAlumno.mostrarInformacion();
        temporal = temporal->siguiente;
    }
    cout << "---------------------------------------------------------\n";

    while (inicio != nullptr) {
        Nodo* aEliminar = inicio;
        inicio = inicio->siguiente;
        delete aEliminar;
    }

    cout << "\nMemoria dinamica liberada con exito. Programa finalizado.\n";

    return 0;
}