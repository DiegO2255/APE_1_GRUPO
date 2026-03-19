#include <iostream>
#include <string>
using namespace std;

//Clase Nodo
template<typename T>
class Nodo {
public:
    T info; //Almacena el nodo
    Nodo<T>* sig; //Puntero al siguiente nodo
    Nodo<T>* ant; //Puntero al nodo anterior

//Constructor
    Nodo(T valor) {
        info = valor; //Guarda el valor
        sig = NULL; //Inicialmente no apunta a nadie como siguiente
        ant = NULL; //Inicialmente no apunta a nadie como anterior
    }
};

//Clase Lista doblemente enlazada
template<typename T>
class ListaDoble {
private:
    Nodo<T>* primero; //Apunta al primer nodo
    Nodo<T>* ultimo; //Apunta al ultimo nodo

public:
	//Constructor que inicializa la lista vacia
    ListaDoble() {
        primero = ultimo = NULL;
    }

//Insertar al inicio
    void insertarInicio(T valor) {
        Nodo<T>* nuevo = new Nodo<T>(valor); //Crea un nuevo nodo
        if (!primero) {
            primero = ultimo = nuevo; //Ambos apuntan al mismo nodo
        } else {
            nuevo->sig = primero; //El nuevo apunta al antes primero
            primero->ant = nuevo; //El antes primero apunta hacia atras al nuevo
            primero = nuevo; //Se actualiza el primero
        }
    }

//Insertar al final
    void insertarFinal(T valor) {
        Nodo<T>* nuevo = new Nodo<T>(valor); //Crea un nuevo nodo
        if (!ultimo) {
            primero = ultimo = nuevo;
        } else {
            ultimo->sig = nuevo; //El ultimo apunta al nuevo
            nuevo->ant = ultimo; //El nuevo apunta hacia atras
            ultimo = nuevo; //Se actualiza el ultimo
        }
    }

//Mostrar de inicio a fin
    void mostrarInicioFin() {
        Nodo<T>* aux = primero; //Empieza desde el primero
        while (aux) { //Recorre hasta el final
            cout << aux->info << " <-> ";
            aux = aux->sig;
        }
        cout << "NULL\n";
    }

//Mostrar de fin a inicio
    void mostrarFinInicio() {
        Nodo<T>* aux = ultimo; //Empieza desde el ultimo
        while (aux) { //Recorre hacia atras
            cout << aux->info << " <-> ";
            aux = aux->ant; //Retrocede
        }
        cout << "NULL\n";
    }

//Buscar una cancion
    bool buscar(T valor) {
        Nodo<T>* aux = primero;
        while (aux) {
            if (aux->info == valor) return true; //Si se encuentra la cancion
            aux = aux->sig;
        }
        return false; //Si no se encuentra la cancion
    }

//Eliminar una cancion
    void eliminar(T valor) {
        Nodo<T>* aux = primero;

//Buscar el nodo
        while (aux && aux->info != valor) {
            aux = aux->sig;
        }

        if (!aux) return; //Si no se encontro la cancion, salir

//Eliminar el primero
        if (aux == primero) {
            primero = aux->sig; //Avanza el primero
            if (primero) primero->ant = NULL;
            else ultimo = NULL; //La lista queda vacia
        //Eliminar el ultimo
        } else if (aux == ultimo) {
            ultimo = aux->ant; //Retrocede el ultimo

            if (ultimo) ultimo->sig = NULL; //Nuevo ultimo y no tiene siguiente
            
        //Eliminar en medio
        } else {
            aux->ant->sig = aux->sig; //Saltar nodo hacia adelante
            aux->sig->ant = aux->ant; //Saltar nodo hacia atras
        }

        delete aux; //Libera memoria
    }

//Ver primer elemento
    T obtenerPrimero() {
        return primero ? primero->info : T();
    }

//Ver ultimo elemento
    T obtenerUltimo() {
        return ultimo ? ultimo->info : T();
    }
};

//MENU
int main() {
    ListaDoble<string> playlist; //Lista de canciones
    int opcion;
    string cancion;

    do {
        cout << "\n=== PLAYLIST (Lista Doble) ===\n";
        cout << "1. Insertar  al inicio\n";
        cout << "2. Insertar al final\n";
        cout << "3. Mostrar de inicio a fin\n";
        cout << "4. Mostrar de fin a inicio\n";
        cout << "5. Buscar una cancion\n";
        cout << "6. Eliminar una cancion\n";
        cout << "7. Consultar primera y ultima cancion\n";
        cout << "8. Salir\n";
        cout << "Opcion: "; //Pide un opcion al usuario
        cin >> opcion;
        cin.ignore();

        switch(opcion) {
            case 1:
                cout << "Cancion: "; //Pide una cancion
                getline(cin, cancion);
                playlist.insertarInicio(cancion); //Insertar al inicio
                break;
            case 2:
                cout << "Cancion: ";
                getline(cin, cancion);
                playlist.insertarFinal(cancion); //Insertar al final
                break;
            case 3:
                playlist.mostrarInicioFin(); //Mostrar lista de incio a fin
                break;
            case 4:
                playlist.mostrarFinInicio(); //Mostrar lista de fin a inicio
                break;
            case 5:
                cout << "Buscar cancion: "; //Busca una cancion
                getline(cin, cancion);
                if (playlist.buscar(cancion)) //Busca
                cout << "Cancion encontrada\n";
                else
                cout << "Cancion no encontrada\n";
                break;
            case 6:
                cout << "Eliminar cancion: ";
                getline(cin, cancion);
                playlist.eliminar(cancion); //Elimina una cancion
                break;
            case 7:
                cout << "Primera cancion: " << playlist.obtenerPrimero() << endl; //Muestra la primera cancion
                cout << "Ultima cancion: " << playlist.obtenerUltimo() << endl; //Muestra la ultima cancion
                break;
            
			default:
            cout << "Opcion invalida\n"; 
        }

    } while(opcion != 8); //Repite el menu hasta que el usuario ingrese 8 (salir)

    return 0;
}
