#include <iostream>
#include <string>
#include <limits>   
#include <iomanip>  

using namespace std;

class Alumno {
public:
    
    string nombres;   
    string apellidos; 
    string carnet;
    string email;
    string telefono;
    float notas[5]; 

    float calcularPromedio() const {
        float suma = 0;
        for (int i = 0; i < 5; i++) {
            suma += notas[i];
        }
        return suma / 5.0f;
    }
};

struct Nodo {
    Alumno dato; 
    Nodo* sig; 
};

int main() {
    
    Nodo* lista = nullptr;
    char respuesta;

    cout << "desea iniciar el ingreso de alumnos? (S / N): ";
    cin >> respuesta;

    while (respuesta == 'S' || respuesta == 's') {

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        Nodo* nuevoNodo = new Nodo();
        nuevoNodo->sig = nullptr;

        cout << "\n--- ingrese los datos del alumno ---" << endl;

        cout << "nombres: ";
        getline(cin, nuevoNodo->dato.nombres);

        cout << "apellidos: ";
        getline(cin, nuevoNodo->dato.apellidos);

        do {
            cout << "carnet (5 digitos): ";
            cin >> nuevoNodo->dato.carnet;
            if (nuevoNodo->dato.carnet.length() != 5) {
                cout << "Error: El carnet debe tener exactamente 5 digitos.\n";
            }
        } while (nuevoNodo->dato.carnet.length() != 5);

        cout << "email: ";
        cin >> nuevoNodo->dato.email;

        cout << "telefono: ";
        cin >> nuevoNodo->dato.telefono;

        cout << "\n--- ingreso de Notas (5 tareas, rango 0-10) ---" << endl;
        for (int i = 0; i < 5; i++) {
            float notaTemporal;
            bool entradaValida = false;

            do {
                cout << "nota de tarea " << (i + 1) << ": ";

                if (!(cin >> notaTemporal)) {
                    cout << "Error: Entrada no valida (ingrese un numero).\n";
                    cin.clear(); 
                    cin.ignore(numeric_limits<streamsize>::max(), '\n'); 
                }
                else {
                    if (notaTemporal < 0 || notaTemporal > 10) {
                        cout << "Error: La nota debe estar entre 0 y 10 puntos.\n";
                    }
                    else {
                        entradaValida = true; 
                    }
                }
            } while (!entradaValida); 

            nuevoNodo->dato.notas[i] = notaTemporal;
        }

        if (lista == nullptr) {
            lista = nuevoNodo;
        }
        else {
            Nodo* auxiliar = lista;
            
            while (auxiliar->sig != nullptr) {
                auxiliar = auxiliar->sig;
            }
            auxiliar->sig = nuevoNodo;
        }
        cout << "\nAlumno '" << nuevoNodo->dato.nombres << "' registrado.\n";

        cout << "desea ingresar otro alumno? (S / N): ";
        cin >> respuesta;
    }

    cout << "\n========================================================" << endl;
    cout << "           reporte final de alumnos registrados" << endl;
    cout << "========================================================" << endl;

    Nodo* actual = lista;
    if (actual == nullptr) {
        cout << "no se ingresaron alumnos a la lista." << endl;
    }
    else {
        int contador = 1;
        while (actual != nullptr) {
            cout << "registro #" << contador << endl;

            cout << "carnet:    " << actual->dato.carnet << endl;
            cout << "alumno:    " << actual->dato.nombres << " " << actual->dato.apellidos << endl;
            cout << "email:     " << actual->dato.email << endl;
            cout << "telefono:  " << actual->dato.telefono << endl;

            cout << "Desglose de Notas:" << endl;
            for (int i = 0; i < 5; i++) {
                cout << "  tarea " << (i + 1) << ": " << actual->dato.notas[i] << " pts." << endl;
            }

            cout << fixed << setprecision(2);
            cout << "promedio:  " << actual->dato.calcularPromedio() << " pts." << endl;
            cout << "--------------------------------------------------------" << endl;

            actual = actual->sig;
            contador++;
        }
    }

    while (lista != nullptr) {
        Nodo* temporal = lista;
        lista = lista->sig;
        delete temporal;
    }

    cout << "\nmemoria dinamica liberada. programa finalizado correctamente." << endl;

    return 0;
}