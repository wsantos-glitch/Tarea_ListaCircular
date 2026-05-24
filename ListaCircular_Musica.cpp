#include <iostream>
#include <string>
#include <conio.h> // Para detectar flechas (_getch)

using namespace std;

//info canciones
struct Cancion {
    string nombre;
    string autor;
    string duracion;
    string fechaLanzamiento;

    Cancion* siguiente;
    Cancion* anterior;
};
// Clase lista circular doble enlazada
class Reproductor {
private:
    Cancion* primero;
    Cancion* ultimo;
    Cancion* actual;

public:
    Reproductor() {
        primero = nullptr;
        ultimo = nullptr;
        actual = nullptr;
    }
    // liberamos toda la memoria automáticamente
    ~Reproductor() {
        if (primero != nullptr) {
            Cancion* temp = primero;
            Cancion* siguienteNodo;

            // Rompemos el ciclo circular para evitar un bucle infinito
            ultimo->siguiente = nullptr;

            while (temp != nullptr) {
                siguienteNodo = temp->siguiente;
                delete temp; // Liberamos la memoria en canciones
                temp = siguienteNodo;
            }
        }
    }
    // agregar una canción al final de la lista
    void agregarCancion() {
        string nombre, autor, duracion, fecha;

        cout << "\nNombre de la cancion: ";
        getline(cin, nombre);
        cout << "Autor: ";
        getline(cin, autor);
        cout << "Duracion: ";
        getline(cin, duracion);
        cout << "Fecha de lanzamiento: ";
        getline(cin, fecha);
        Cancion* nueva = new Cancion();
        nueva->nombre = nombre;
        nueva->autor = autor;
        nueva->duracion = duracion;
        nueva->fechaLanzamiento = fecha;

        if (primero == nullptr) {
            primero = nueva;
            ultimo = nueva;
            primero->siguiente = primero;
            primero->anterior = primero;
        }
        else {
            ultimo->siguiente = nueva;
            nueva->anterior = ultimo;
            nueva->siguiente = primero;
            primero->anterior = nueva;
            ultimo = nueva;
        }
        cout << "\nCancion agregada correctamente\n";
    }
void mostrarListaCompleta() {
    if (primero == nullptr) {
        cout << "\nLa lista de reproduccion esta vacia.\n";
        cout << "\n";
        return;
    }

    Cancion* temp = primero;
    int contador = 1;
    cout << "\n=========================================\n";
    cout << "====      LISTA DE CANCIONES         ====  \n";
    cout << "=========================================\n";
    do {
        cout << " [" << contador << "] ---------------------------------\n";
        cout << "     Cancion:     " << temp->nombre << "\n";
        cout << "     Autor:     " << temp->autor << "\n";
        cout << "     Duracion:    " << temp->duracion << "\n";
        cout << "     Lanzamiento: " << temp->fechaLanzamiento << "\n";

        temp = temp->siguiente;
        contador++;
    } while (temp != primero);

    cout << "=========================================\n";
}
void reproducirPlaylist() {
    if (primero == nullptr) {
        cout << "\nLa lista esta vacia. Agegar canciones primero.\n";
        cout << "\n";
        return;
    }
    actual = primero;

    char tecla;
    bool enReproduccion = true;
     
    while (enReproduccion) {
        system("cls"); // Limpia la pantalla en cada cambio de cancion

        cout << "|||||||||||||||||||||||||||||||||||||||||\n";
        cout << "|||       REPRODUCIENDO PLAYLIST      |||\n";
        cout << "|||||||||||||||||||||||||||||||||||||||||\n";
        cout << " Nombre:        " << actual->nombre << "\n";
        cout << " Autor:       " << actual->autor << "\n";
        cout << " Duracion:      " << actual->duracion << "\n";
        cout << " Fecha de Lanzamiento:   " << actual->fechaLanzamiento << "\n";
        cout << "^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n";
        cout << "^^^    [->] Siguiente | [<-] Anterior | [ESC] Menu   ^^^\n";
        cout << "^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n";

        tecla = _getch(); // Captura el teclado

        // Control de Flechas en Windows 
        if (tecla == 0 || tecla == -32) {
            tecla = _getch(); // Lee las flechas

            if (tecla == 77) {       // Flecha Derecha -> Siguiente (y de última pasa a primera)
                actual = actual->siguiente;
            }
            else if (tecla == 75) { // Flecha Izquierda -> Anterior (y de primera pasa a última)
                actual = actual->anterior;
            }
        }
        //ESC (Código ASCII 27) regresa al menú principal
        else if (tecla == 27) {
            enReproduccion = false;
            cout << "\nRegresando al menu principal...\n";
        }
    }
}
void iniciar() {
    int opcion;
    do {
        cout << "|||||||||||||||||||||||||||||||||||||||||\n";
        cout << "||||        MENU REPRODUCTOR          ||| \n";
        cout << "|||||||||||||||||||||||||||||||||||||||||\n";
        cout << "1. Agregar cancion\n";
        cout << "2. Mostrar lista completa\n";
        cout << "3. Reproducir playlist\n";
        cout << "4. Salir\n";
        cout << "Seleccione una opcion: ";
        cin >> opcion;
        cin.ignore();

        switch (opcion) {
        case 1: agregarCancion(); break;
        case 2: mostrarListaCompleta(); break;
        case 3: reproducirPlaylist(); break;
        case 4: cout << "\nPrograma finalizado y memoria liberada.\n"; break;
        default: cout << "\nOpcion invalida. Intente de nuevo.\n";
        }
     } while (opcion != 4);
    }
};

int main() {
    Reproductor miPlaylist;
    miPlaylist.iniciar();
    return 0;
}