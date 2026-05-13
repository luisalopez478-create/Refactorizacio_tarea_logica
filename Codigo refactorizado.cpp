#include <iostream>
#include <string>
#include <iomanip>


using namespace std;


// estructura Producto


struct Producto {
    string nombre;
    string codigo;
    int cantidad;
    float precio;
};


void mostrarMenu();
void agregarProducto(Producto inventario[], int& totalProductos, const int MAX_PRODUCTOS);
void listarInventario(Producto inventario[], int totalProductos);
void actualizarCantidad(Producto inventario[], int totalProductos);
void generarReporteBajoInventario(Producto inventario[], int totalProductos);
int buscarProducto(Producto inventario[], int totalProductos, const string& codigo);
void pausar();


// Función principal


int main() {
    const int MAX_PRODUCTOS = 100;
    Producto inventario[MAX_PRODUCTOS];
    int totalProductos = 0;
    int opcion;


    cout << "=== Sistema de Inventario ===\n" << endl;


    do {
        mostrarMenu();
        cin >> opcion;
        cin.ignore();  


        switch (opcion) {
            case 1:
                agregarProducto(inventario, totalProductos, MAX_PRODUCTOS);
                break;
            case 2:
                actualizarCantidad(inventario, totalProductos);
                break;
            case 3:
                generarReporteBajoInventario(inventario, totalProductos);
                break;
            case 4:
                listarInventario(inventario, totalProductos);
                break;
            case 5:
                cout << "\n¡Gracias por usar el sistema de inventario!\n";
                break;
            default:
                cout << "Opcion invalida. Intente nuevamente.\n";
        }


        if (opcion != 5) {
            pausar();
        }


    } while (opcion != 5);


    return 0;
}


// funciones


void mostrarMenu() {
    cout << "\nMENU PRINCIPAL\n";
    cout << "1. Agregar producto\n";
    cout << "2. Actualizar cantidad\n";
    cout << "3. Generar reporte de bajo inventario\n";
    cout << "4. Mostrar inventario completo\n";
    cout << "5. Salir\n";
    cout << "Seleccione una opcion: ";
}


int buscarProducto(Producto inventario[], int totalProductos, const string& codigo) {
    for (int i = 0; i < totalProductos; i++) {
        if (inventario[i].codigo == codigo) {
            return i;
        }
    }
    return -1;
}


void agregarProducto(Producto inventario[], int& totalProductos, const int MAX_PRODUCTOS) {
    if (totalProductos >= MAX_PRODUCTOS) {
        cout << "Inventario lleno. No se pueden agregar más productos.\n";
        return;
    }


    Producto p;
    cout << "\n Agregar Nuevo Producto \n";
    
    cout << "Codigo: ";
    getline(cin, p.codigo);


    // Verificar si ya existe
    if (buscarProducto(inventario, totalProductos, p.codigo) != -1) {
        cout << "Error: Ya existe un producto con el codigo " << p.codigo << endl;
        return;
    }


    cout << "Nombre: ";
    getline(cin, p.nombre);


    cout << "Cantidad: ";
    cin >> p.cantidad;
    cout << "Precio unitario: ";
    cin >> p.precio;
    cin.ignore();


    inventario[totalProductos] = p;
    totalProductos++;


    cout << "Producto agregado correctamente!\n";
}


void listarInventario(Producto inventario[], int totalProductos) {
    cout << "\n Inventario completo \n";
    
    if (totalProductos == 0) {
        cout << "No hay productos registrados.\n";
        return;
    }


    cout << left 
         << setw(5)  << "N°"
         << setw(15) << "Codigo"
         << setw(25) << "Nombre"
         << setw(10) << "Cantidad"
         << setw(10) << "Precio" << endl;
    cout << string(65, '-') << endl;


    for (int i = 0; i < totalProductos; i++) {
        cout << left
             << setw(5)  << (i + 1)
             << setw(15) << inventario[i].codigo
             << setw(25) << inventario[i].nombre
             << setw(10) << inventario[i].cantidad
             << "$" << fixed << setprecision(2) << inventario[i].precio << endl;
    }
}


void actualizarCantidad(Producto inventario[], int totalProductos) {
    if (totalProductos == 0) {
        cout << "El inventario esta vacio.\n";
        return;
    }


    string codigoBuscado;
    cout << "\n Actualizar Cantidad \n";
    cout << "Ingrese el codigo del producto: ";
    getline(cin, codigoBuscado);


    int indice = buscarProducto(inventario, totalProductos, codigoBuscado);


    if (indice == -1) {
        cout << "No se encontro ningun producto con el codigo: " << codigoBuscado << endl;
        return;
    }


    cout << "Producto encontrado: " << inventario[indice].nombre << endl;
    cout << "Cantidad actual: " << inventario[indice].cantidad << endl;


    int nuevaCantidad;
    cout << "Ingrese la nueva cantidad: ";
    cin >> nuevaCantidad;
    cin.ignore();


    if (nuevaCantidad >= 0) {
        inventario[indice].cantidad = nuevaCantidad;
        cout << "Cantidad actualizada correctamente a " << nuevaCantidad << " unidades.\n";
    } else {
        cout << "Error: La cantidad no puede ser negativa.\n";
    }
}


void generarReporteBajoInventario(Producto inventario[], int totalProductos) {
    cout << "\n Reporte de bajo inventario \n";
    
    bool hayBajoStock = false;


    for (int i = 0; i < totalProductos; i++) {
        if (inventario[i].cantidad < 5) {
            cout << "Codigo : " << inventario[i].codigo << endl;
            cout << "Nombre : " << inventario[i].nombre << endl;
            cout << "Cantidad: " << inventario[i].cantidad << " unidades" << endl;
            cout << "Precio : $" << fixed << setprecision(2) << inventario[i].precio << endl;
            cout << "-------------------------------------\n";
            hayBajoStock = true;
        }
    }


    if (!hayBajoStock) {
        cout << "No hay productos con bajo inventario (menos de 5 unidades).\n";
    }
}


void pausar() {
    cout << "\nPresione ENTER para continuar...";
    cin.get();
}


