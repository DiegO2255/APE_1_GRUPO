#include <iostream>
#include <string>
using namespace std;

//Definicion de la clase "Nodo" usando plantillas para permitir cualquier dato
template<typename T>
class Nodo {
public:
    T info;
    Nodo<T>* sig;
	
	//Constructor que inicializa el nodo con un valor y pone el puntero siguiente en NULL
    Nodo(T valor) {
        info = valor;
        sig = NULL;
    }
};

//Clase ListaSimple que gestiona los nodos
template<typename T>
class ListaSimple {
private:
    Nodo<T>* primero;
    Nodo<T>* ultimo;

public:
	
    //Constructor de la lista que inicializa los punteros de control como vacios
    ListaSimple() {
        primero = ultimo = NULL;
    }

    //Metodo insertar un nueva cancion al inicio
    void insertarInicio(T valor) {
        Nodo<T>* nuevo = new Nodo<T>(valor);
        if (!primero) {
            primero = ultimo = nuevo;
        } else {
            nuevo->sig = primero;
            primero = nuevo;
        }
    }

    //Metodo para insertar cancion al final
    void insertarFinal(T valor) {
        Nodo<T>* nuevo = new Nodo<T>(valor);
        if (!primero) {
            primero = ultimo = nuevo;
        } else {
            ultimo->sig = nuevo;
            ultimo = nuevo;
        }
    }

    //Recorrido secuencial de la lista para imprimir cada elemento
    void mostrar() {
        Nodo<T>* aux = primero;
        while (aux) {
            cout << aux->info << " -> ";
            aux = aux->sig;
        }
        cout << "NULL\n";
    }

    //Metodo Buscar Cancion
    bool buscar(T valor) {
        Nodo<T>* aux = primero;
        while (aux) {
            if (aux->info == valor) return true;
            aux = aux->sig;
        }
        return false;
    }

    //Metodo para eliminar un nodo (Cancion)
    void eliminar(T valor) {
        Nodo<T>* aux = primero;
        Nodo<T>* ant = NULL;

        //Busqueda del nodo (cancion) a eliminar
        while (aux && aux->info != valor) {
            ant = aux;
            aux = aux->sig;
        }

        if (!aux) return; // Si no se encontro la cancion, termina la funcion

        //eliminar el primer elemento (cancion) de la lista(playlist)
        if (aux == primero) {
            primero = primero->sig;
            if (!primero) ultimo = NULL;
        } else {
            //Puentero
            ant->sig = aux->sig;
            if (aux == ultimo) ultimo = ant;
        }

        delete aux;
    }

    //Retorna la informacion del primer nodo si la lista no esta vacia
    T obtenerPrimero() {
        return primero ? primero->info : T();
    }

    //Retorna la informacion del ultimo nodo registrado en la lista
    T obtenerUltimo() {
        return ultimo ? ultimo->info : T();
    }
};

int main() {
    ListaSimple<string> playlist;
    int opcion;
    string cancion;

    //MENU
    do {
        cout << "\n=== PLAYLIST (Lista Simple) ===\n";
        cout << "1. Insertar al inicio\n";
        cout << "2. Insertar al final\n";
        cout << "3. Mostrar la lista\n";
        cout << "4. Buscar una cancion\n";
        cout << "5. Eliminar una cancion\n";
        cout << "6. Consultar primera y ultima cancion\n";
        cout << "0. Salir\n";
        cout << "Opcion: ";
        cin >> opcion;
        cin.ignore();

        switch(opcion) {
            case 1:
                cout << "Cancion: ";
                getline(cin, cancion);
                playlist.insertarInicio(cancion);
                break;
            case 2:
                cout << "Cancion: ";
                getline(cin, cancion);
                playlist.insertarFinal(cancion);
                break;
            case 3:
                playlist.mostrar();
                break;
            case 4:
                cout << "Buscar Cancion: ";
                getline(cin, cancion);
                cout << (playlist.buscar(cancion) ? "Cancion Encontrada\n" : "Cancion NO encontrada\n");
                break;
            case 5:
                cout << "Eliminar Cancion: ";
                getline(cin, cancion);
                playlist.eliminar(cancion);
                break;
            case 6:
                cout << "Primera Cancion: " << playlist.obtenerPrimero() << endl;
                cout << "Ultima Cancion: " << playlist.obtenerUltimo() << endl;
                break;
        }

    } while(opcion != 0);

    return 0;
}

