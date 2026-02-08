#include <iostream>
#include <string>
#include <vector>
using namespace std;

    //arbol aplicado al productos

struct Producto {
    string nombre;
    float precio;
    Producto* izq;
    Producto* der;

    Producto(string n, float p) : nombre(n), precio(p), izq(nullptr), der(nullptr) {}
};

Producto* insertar(Producto* raiz, string nombre, float precio) {
    if (!raiz) return new Producto(nombre, precio);

    if (nombre < raiz->nombre)
        raiz->izq = insertar(raiz->izq, nombre, precio);
    else
        raiz->der = insertar(raiz->der, nombre, precio);

    return raiz;
}

Producto* buscar(Producto* raiz, string nombre) {
    if (!raiz) return nullptr;
    if (raiz->nombre == nombre) return raiz;

    if (nombre < raiz->nombre)
        return buscar(raiz->izq, nombre);
    else
        return buscar(raiz->der, nombre);
}

    //grafo para las categorias
    //grafo no dirigido, no ponderado
    //lista de adyacencia
    //no usa recorridos(BFS o DFS)
    //almacena categorias y las conecta


struct Categoria {
    string nombre;
    vector<string> productos;
    vector<Categoria*> enlaces;

    Categoria(string n) : nombre(n) {}
};

void conectar(Categoria* a, Categoria* b) {
    a->enlaces.push_back(b);
    b->enlaces.push_back(a);
}

void mostrarCategoria(Categoria* c) {
    cout << "\nCategoria: " << c->nombre << "\nProductos:\n";
    for (auto& p : c->productos)
        cout << " - " << p << "\n";
}

int main() {

    //creador de categorias

    Producto* raiz = nullptr;
    
    Categoria lacteos("Lacteos");
    Categoria frutas("Frutas");
    Categoria limpieza("Limpieza");

    //conector de nodos

    conectar(&lacteos, &frutas);
    conectar(&frutas, &limpieza);

    struct BaseProd { string nombre; float precio; string categoria; };

    //placeholder de productos

    BaseProd iniciales[] = {
        {"Leche", 1.50, "Lacteos"},
        {"Queso", 3.20, "Lacteos"},
        {"Yogurt", 2.10, "Lacteos"},
        {"Manzana", 0.50, "Frutas"},
        {"Banana", 0.40, "Frutas"},
        {"Naranja", 0.60, "Frutas"},
        {"Jabon", 1.00, "Limpieza"},
        {"Detergente", 2.50, "Limpieza"},
        {"Cloro", 1.80, "Limpieza"}
    };

    


    for (auto& prod : iniciales) {
        raiz = insertar(raiz, prod.nombre, prod.precio);

        if (prod.categoria == "Lacteos") lacteos.productos.push_back(prod.nombre);
        else if (prod.categoria == "Frutas") frutas.productos.push_back(prod.nombre);
        else if (prod.categoria == "Limpieza") limpieza.productos.push_back(prod.nombre);
    }

    //todo lo que esta arriba de este comentario es el funcionamineto basico de los arboles y grafos

    //esto ya seria la logica basica del menu

    int choice;
    do {
        cout << "\n===== OPCIONES =====\n";
        cout << "1- agregar producto\n";
        cout << "2- buscar producto\n";
        cout << "3- mostrar productos por categoria\n";
        cout << "4- salir\n";
        cout << "seleccione una opcion: ";
        cin >> choice;

        //agregar producto

        if (choice == 1) {



            string nombre, categoria;
            float precio;

            cout << "nombre del producto: ";
            cin >> nombre;
            cout << "precio: ";
            cin >> precio;

            //bucle simple para que pide categoria hasta recibir una categoria valida, aplicaple a choice==3
           while (true) { 
                cout << "categoria (Lacteos/Frutas/Limpieza): ";
                cin >> categoria;
                if(categoria == "Lacteos" || categoria == "Frutas" || categoria == "Limpieza" )
                    break;
                else{
                    cout<<"ingrese una categoria valida\n";
                }
            }

            raiz = insertar(raiz, nombre, precio);

            if (categoria == "Lacteos") lacteos.productos.push_back(nombre);
            else if (categoria == "Frutas") frutas.productos.push_back(nombre);
            else if (categoria == "Limpieza") limpieza.productos.push_back(nombre);

            cout << "producto agregado.\n";
        }

        else if (choice == 2) {
            string nombre;
            cout << "ingrese nombre del producto a buscar: ";
            cin >> nombre;

            Producto* p = buscar(raiz, nombre);
            if (p)
                cout << "encontrado: " << p->nombre << " - $" << p->precio << "\n";
            else
                cout << "producto no encontrado.\n";
                /*no se aplico una muestra de categoria por aumentar mucho la complejidad y el numero de opraciones
                
                else if (choice == 2) {
                string nombre;
                cout << "Ingrese nombre del producto a buscar: ";
                cin >> nombre;

                Producto* p = buscar(raiz, nombre);
                if (p) {
                    // Buscar categoría del producto
                    string categoriaEncontrada = "Desconocida";

                    if (find(lacteos.productos.begin(), lacteos.productos.end(), nombre) != lacteos.productos.end())
                        categoriaEncontrada = "Lacteos";
                    else if (find(frutas.productos.begin(), frutas.productos.end(), nombre) != frutas.productos.end())
                        categoriaEncontrada = "Frutas";
                    else if (find(limpieza.productos.begin(), limpieza.productos.end(), nombre) != limpieza.productos.end())
                        categoriaEncontrada = "Limpieza";

                    // Mostrar todo junto
                    cout << "\nProducto encontrado:\n";
                    cout << "Nombre: " << p->nombre << "\n";
                    cout << "Precio: $" << p->precio << "\n";
                    cout << "Categoria: " << categoriaEncontrada << "\n";
                }
                else {
                    cout << "Producto no encontrado.\n";
                }
            }*/

        }

        else if (choice == 3) {
            string cat;
            cout << "categoria a mostrar (Lacteos/Frutas/Limpieza): ";
            cin >> cat;

            if (cat == "Lacteos") mostrarCategoria(&lacteos);
            else if (cat == "Frutas") mostrarCategoria(&frutas);
            else if (cat == "Limpieza") mostrarCategoria(&limpieza);
            else cout << "categoria no valida.\n";
        }

    } while (choice != 4);

    return 0;
}
