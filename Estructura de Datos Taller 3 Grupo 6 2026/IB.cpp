#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <queue>
#include <algorithm>
#include <sstream>
#include <limits>

using namespace std;

// ESTRUCTURA DEL NODO
struct Nodo {
    int   dato;
    int   altura;
    bool  activo;
    Nodo* izq;
    Nodo* der;

    Nodo(int d) : dato(d), altura(1), activo(true), izq(nullptr), der(nullptr) {}
};

// CLASE ARBOL AVL
class ArbolAVL {
private:

    Nodo* raiz;

    // --- Utilidades internas ---
    int altura(Nodo* n) {
        return n ? n->altura : 0;
    }

    int factorBalance(Nodo* n) {
        return n ? altura(n->izq) - altura(n->der) : 0;
    }

    void actualizarAltura(Nodo* n) {
        if (n)
            n->altura = 1 + max(altura(n->izq), altura(n->der));
    }

    // --- Rotaciones ---
    Nodo* rotarDerecha(Nodo* y) {
        cout << "[ROTACION] Simple Derecha sobre nodo " << y->dato << "\n";
        Nodo* x  = y->izq;
        Nodo* T2 = x->der;
        x->der = y;
        y->izq = T2;
        actualizarAltura(y);
        actualizarAltura(x);
        return x;
    }

    Nodo* rotarIzquierda(Nodo* x) {
        cout << "[ROTACION] Simple Izquierda sobre nodo " << x->dato << "\n";
        Nodo* y  = x->der;
        Nodo* T2 = y->izq;
        y->izq = x;
        x->der = T2;
        actualizarAltura(x);
        actualizarAltura(y);
        return y;
    }

    // --- Balanceo ---
    Nodo* balancear(Nodo* n) {
        actualizarAltura(n);
        int fb = factorBalance(n);

        if (fb > 1 && factorBalance(n->izq) >= 0)          // LL
            return rotarDerecha(n);

        if (fb > 1 && factorBalance(n->izq) < 0) {         // LR
            cout << "[ROTACION] Doble Izquierda-Derecha sobre nodo " << n->dato << "\n";
            n->izq = rotarIzquierda(n->izq);
            return rotarDerecha(n);
        }

        if (fb < -1 && factorBalance(n->der) <= 0)         // RR
            return rotarIzquierda(n);

        if (fb < -1 && factorBalance(n->der) > 0) {        // RL
            cout << "[ROTACION] Doble Derecha-Izquierda sobre nodo " << n->dato << "\n";
            n->der = rotarDerecha(n->der);
            return rotarIzquierda(n);
        }

        return n;
    }

    // --- Insertar ---
    Nodo* insertar(Nodo* n, int dato) {
        if (!n) return new Nodo(dato);

        if (dato < n->dato)
            n->izq = insertar(n->izq, dato);
        else if (dato > n->dato)
            n->der = insertar(n->der, dato);
        else {
            if (!n->activo) {
                n->activo = true;
                cout << "Nodo " << dato << " reactivado.\n";
            } else {
                cout << "El valor " << dato << " ya existe en el arbol.\n";
            }
            return n;
        }
        return balancear(n);
    }

    // --- Nodo minimo ---
    Nodo* minimoNodo(Nodo* n) {
        while (n->izq) n = n->izq;
        return n;
    }

    // --- Eliminar fisico ---
    Nodo* eliminar(Nodo* n, int dato, bool& encontrado) {
        if (!n) return nullptr;

        if (dato < n->dato)
            n->izq = eliminar(n->izq, dato, encontrado);
        else if (dato > n->dato)
            n->der = eliminar(n->der, dato, encontrado);
        else {
            encontrado = true;
            if (!n->izq || !n->der) {
                Nodo* temp = n->izq ? n->izq : n->der;
                if (!temp) { delete n; return nullptr; }
                *n = *temp;
                delete temp;
            } else {
                Nodo* sucesor = minimoNodo(n->der);
                n->dato   = sucesor->dato;
                n->activo = sucesor->activo;
                n->der    = eliminar(n->der, sucesor->dato, encontrado);
            }
        }
        return balancear(n);
    }

    // --- Desactivar logico ---
    Nodo* desactivar(Nodo* n, int dato, bool& encontrado) {
        if (!n) return nullptr;
        if (dato < n->dato)
            n->izq = desactivar(n->izq, dato, encontrado);
        else if (dato > n->dato)
            n->der = desactivar(n->der, dato, encontrado);
        else {
            encontrado = true;
            n->activo  = false;
        }
        return n;
    }

    // --- Buscar ---
    Nodo* buscar(Nodo* n, int dato) {
        if (!n) return nullptr;
        if (dato == n->dato) return n;
        return (dato < n->dato) ? buscar(n->izq, dato) : buscar(n->der, dato);
    }

    // --- Recorridos ---
    void preOrden(Nodo* n, vector<string>& res) {
        if (!n) return;
        string s = to_string(n->dato);
        if (!n->activo) s = "(" + s + ")";
        res.push_back(s);
        preOrden(n->izq, res);
        preOrden(n->der, res);
    }

    void inOrden(Nodo* n, vector<string>& res) {
        if (!n) return;
        inOrden(n->izq, res);
        string s = to_string(n->dato);
        if (!n->activo) s = "(" + s + ")";
        res.push_back(s);
        inOrden(n->der, res);
    }

    void postOrden(Nodo* n, vector<string>& res) {
        if (!n) return;
        postOrden(n->izq, res);
        postOrden(n->der, res);
        string s = to_string(n->dato);
        if (!n->activo) s = "(" + s + ")";
        res.push_back(s);
    }

  
    string etiqueta(Nodo* n) {
        string s = to_string(n->dato);
        int fb = factorBalance(n);
        if (!n->activo) s = "(" + s + ")";
        s += "[" + to_string(fb) + "]";
        return s;
    }

    void imprimirNivel(const vector<pair<Nodo*, int>>& nivel,
                       int anchoLinea) {

        string linea(anchoLinea, ' ');
        for (auto& p : nivel) {
            Nodo*  n   = p.first;
            int    pos = p.second;
            string et  = etiqueta(n);
            int    ini = pos - (int)et.size() / 2;
            if (ini < 0) ini = 0;
            for (int i = 0; i < (int)et.size() && ini + i < anchoLinea; i++)
                linea[ini + i] = et[i];
        }
        cout << linea << "\n";
    }

    void imprimirConectores(const vector<pair<Nodo*, int>>& nivel,
                            int anchoLinea) {
        string linea(anchoLinea, ' ');
        for (auto& p : nivel) {
            Nodo* n   = p.first;
            int   pos = p.second;
            if (n->izq) {
                int hijoPos = pos - 2;
                if (hijoPos >= 0 && hijoPos < anchoLinea)
                    linea[hijoPos] = '/';
            }
            if (n->der) {
                int hijoPos = pos + 2;
                if (hijoPos >= 0 && hijoPos < anchoLinea)
                    linea[hijoPos] = '\\';
            }
        }
        cout << linea << "\n";
    }

    void visualizarPorNiveles() {
        if (!raiz) { cout << "(arbol vacio)\n"; return; }


        int alturaArbol = altura(raiz);
        int anchoLinea  = (1 << alturaArbol) * 3;


        queue<pair<Nodo*, int>> cola;
        int centroRaiz = anchoLinea / 2;
        cola.push({raiz, centroRaiz});

        int nivelActual = 0;
        int nodosEnNivel = 1;
        int nodosVistos  = 0;

        vector<pair<Nodo*, int>> nivelNodos;

        while (!cola.empty()) {
            auto [n, pos] = cola.front();
            cola.pop();
            nodosVistos++;
            nivelNodos.push_back({n, pos});

   
            int sep = max(2, anchoLinea / (1 << (nivelActual + 2)));

            if (n->izq) cola.push({n->izq, pos - sep});
            if (n->der) cola.push({n->der, pos + sep});

            if (nodosVistos == nodosEnNivel) {
         
                imprimirNivel(nivelNodos, anchoLinea);

                bool hayMas = false;
                for (auto& p : nivelNodos)
                    if (p.first->izq || p.first->der) { hayMas = true; break; }
                if (hayMas)
                    imprimirConectores(nivelNodos, anchoLinea);

 
                nivelNodos.clear();
                nivelActual++;
                nodosEnNivel = (int)cola.size();
                nodosVistos  = 0;
            }
        }
    }

    // --- Persistencia ---
    void guardarNodos(Nodo* n, ofstream& archivo) {
        if (!n) return;
        archivo << n->dato << " " << (n->activo ? 1 : 0) << "\n";
        guardarNodos(n->izq, archivo);
        guardarNodos(n->der, archivo);
    }

    // --- Destructor ---
    void destruir(Nodo* n) {
        if (!n) return;
        destruir(n->izq);
        destruir(n->der);
        delete n;
    }

public:
    ArbolAVL() : raiz(nullptr) {}
    ~ArbolAVL() { destruir(raiz); }

    // --- API publica ---

    void insertar(int dato) {
        cout << "\nInsertando " << dato << "...\n";
        raiz = insertar(raiz, dato);
    }

    void eliminarFisico(int dato) {
        bool enc = false;
        raiz = eliminar(raiz, dato, enc);
        cout << (enc ? "Nodo eliminado.\n" : "Valor no encontrado.\n");
    }

    void desactivarNodo(int dato) {
        bool enc = false;
        raiz = desactivar(raiz, dato, enc);
        cout << (enc ? "Nodo desactivado.\n" : "Valor no encontrado.\n");
    }

    bool buscarNodo(int dato) {
        Nodo* res = buscar(raiz, dato);
        if (!res) {
            cout << "Valor " << dato << " NO encontrado.\n";
            return false;
        }
        cout << "Valor " << dato
             << (res->activo ? " ENCONTRADO [activo]" : " ENCONTRADO [desactivado]")
             << "  altura=" << res->altura
             << "  fb=" << factorBalance(res) << "\n";
        return true;
    }

    void modificarNodo(int viejo, int nuevo) {
        if (!buscar(raiz, viejo)) {
            cout << "Valor " << viejo << " no encontrado.\n";
            return;
        }
        bool enc = false;
        raiz = eliminar(raiz, viejo, enc);
        raiz = insertar(raiz, nuevo);
        cout << "Nodo " << viejo << " -> " << nuevo << "\n";
    }

    void mostrarArbol() {
        cout << "\n--- Arbol AVL ---\n";
        visualizarPorNiveles();
        cout << "-----------------\n";
        cout << "Formato nodo: dato[fb]  |  (dato)[fb] = inactivo\n\n";
    }

    void mostrarRecorridos() {
        vector<string> pre, in, post;
        preOrden(raiz,  pre);
        inOrden(raiz,   in);
        postOrden(raiz, post);

        auto imprimir = [](const string& nombre, vector<string>& v) {
            cout << nombre << ": ";
            for (size_t i = 0; i < v.size(); i++) {
                cout << v[i];
                if (i + 1 < v.size()) cout << " -> ";
            }
            cout << "\n";
        };

        cout << "--- Recorridos ---\n";
        imprimir("Pre-Orden  (raiz-izq-der)", pre);
        imprimir("In-Orden   (izq-raiz-der)", in);
        imprimir("Post-Orden (izq-der-raiz)", post);
        cout << "------------------\n";
    }

    void guardar(const string& archivo) {
        ofstream f(archivo);
        if (!f) { cout << "Error al abrir archivo.\n"; return; }
        guardarNodos(raiz, f);
        f.close();
        cout << "Datos guardados en '" << archivo << "'.\n";
    }

    void cargar(const string& archivo) {
        ifstream f(archivo);
        if (!f) { cout << "Archivo no encontrado: " << archivo << "\n"; return; }
        destruir(raiz);
        raiz = nullptr;
        int dato, activo;
        while (f >> dato >> activo) {
            raiz = insertar(raiz, dato);
            if (!activo) {
                bool enc = false;
                raiz = desactivar(raiz, dato, enc);
            }
        }
        f.close();
        cout << "Datos cargados desde '" << archivo << "'.\n";
    }
};

// MENU
void mostrarMenu() {
    cout << "\n=== MENU ===\n";
    cout << "1. Insertar nodo\n";
    cout << "2. Eliminar nodo (fisico)\n";
    cout << "3. Desactivar nodo (logico)\n";
    cout << "4. Buscar nodo\n";
    cout << "5. Modificar nodo\n";
    cout << "6. Mostrar arbol\n";
    cout << "7. Mostrar recorridos\n";
    cout << "8. Guardar datos\n";
    cout << "9. Cargar datos\n";
    cout << "0. Salir\n";
    cout << "Opcion: ";
}

int leerEntero(const string& msg) {
    int v;
    while (true) {
        cout << msg;
        if (cin >> v) { cin.ignore(); return v; }
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Ingrese un numero entero valido.\n";
    }
}

// MAIN
int main() {
    ArbolAVL arbol;
    const string ARCHIVO = "avl_datos.txt";

    cout << "PAA - Arbol AVL\n";
    cout << "Universidad Popular del Cesar - Estructura de Datos\n\n";

    cout << "Cargar datos desde archivo? (s/n): ";
    char resp;
    cin >> resp;
    cin.ignore();
    if (resp == 's' || resp == 'S') {
        arbol.cargar(ARCHIVO);
        arbol.mostrarArbol();
        arbol.mostrarRecorridos();
    }

    int opcion;
    do {
        mostrarMenu();
        if (!(cin >> opcion)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            opcion = -1;
        }
        cin.ignore();

        switch (opcion) {
            case 1: {
                int val = leerEntero("Valor a insertar: ");
                arbol.insertar(val);
                arbol.mostrarArbol();
                arbol.mostrarRecorridos();
                break;
            }
            case 2: {
                int val = leerEntero("Valor a eliminar: ");
                arbol.eliminarFisico(val);
                arbol.mostrarArbol();
                arbol.mostrarRecorridos();
                break;
            }
            case 3: {
                int val = leerEntero("Valor a desactivar: ");
                arbol.desactivarNodo(val);
                arbol.mostrarArbol();
                arbol.mostrarRecorridos();
                break;
            }
            case 4: {
                int val = leerEntero("Valor a buscar: ");
                arbol.buscarNodo(val);
                break;
            }
            case 5: {
                int viejo = leerEntero("Valor actual: ");
                int nuevo  = leerEntero("Nuevo valor : ");
                arbol.modificarNodo(viejo, nuevo);
                arbol.mostrarArbol();
                arbol.mostrarRecorridos();
                break;
            }
            case 6:
                arbol.mostrarArbol();
                break;
            case 7:
                arbol.mostrarRecorridos();
                break;
            case 8:
                arbol.guardar(ARCHIVO);
                break;
            case 9:
                arbol.cargar(ARCHIVO);
                arbol.mostrarArbol();
                arbol.mostrarRecorridos();
                break;
            case 0:
                cout << "Guardando datos...\n";
                arbol.guardar(ARCHIVO);
                cout << "Hasta luego.\n";
                break;
            default:
                cout << "Opcion invalida.\n";
        }
    } while (opcion != 0);

    return 0;
}
