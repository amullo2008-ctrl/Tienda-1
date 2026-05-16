#include <stdio.h>

#define MAX_PRODUCTOS 5
#define MAX_NOMBRE 50

// Variables globales (arreglos paralelos)
char nombres[MAX_PRODUCTOS][MAX_NOMBRE];
int cantidades[MAX_PRODUCTOS];
float tiempoFabricacion[MAX_PRODUCTOS];
int recursosNecesarios[MAX_PRODUCTOS];
int numProductos = 0;

void limpiarBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void quitarSalto(char *cadena) {
    int i = 0;
    while (cadena[i] != '\0') i++;
    if (i > 0 && cadena[i - 1] == '\n') cadena[i - 1] = '\0';
}

void copiarCadena(char *destino, char *origen) {
    int i = 0;
    while (origen[i] != '\0') { destino[i] = origen[i]; i++; }
    destino[i] = '\0';
}

int esNombreValido(char *cadena) {
    int i = 0;
    if (cadena[0] == '\0') return 0;
    while (cadena[i] != '\0') {
        char c = cadena[i];
        if (!((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || c == ' ' || c == '-'))
            return 0;
        i++;
    }
    return 1;
}

// Lee un entero valido (solo digitos, >= minimo)
int leerEntero(const char *mensaje, int minimo) {
    char buf[20];
    int valor, valido;
    do {
        valido = 1;
        printf("%s", mensaje);
        fgets(buf, sizeof(buf), stdin);
        quitarSalto(buf);
        int i = 0;
        if (buf[0] == '\0') { valido = 0; }
        while (buf[i] != '\0') {
            if (buf[i] < '0' || buf[i] > '9') { valido = 0; break; }
            i++;
        }
        if (valido) {
            valor = 0; i = 0;
            while (buf[i] != '\0') { valor = valor * 10 + (buf[i] - '0'); i++; }
            if (valor < minimo) {
                printf("[!] Debe ser >= %d. Intente de nuevo.\n", minimo);
                valido = 0;
            }
        } else {
            printf("[!] Entrada invalida. Solo numeros enteros.\n");
        }
    } while (!valido);
    return valor;
}

// Lee un flotante valido (digitos y punto, > minimo)
float leerFlotante(const char *mensaje, float minimo) {
    char buf[20];
    float valor;
    int valido;
    do {
        valido = 1;
        printf("%s", mensaje);
        fgets(buf, sizeof(buf), stdin);
        quitarSalto(buf);
        int i = 0, puntos = 0;
        if (buf[0] == '\0') { valido = 0; }
        while (buf[i] != '\0') {
            if (buf[i] == '.') { puntos++; if (puntos > 1) { valido = 0; break; } }
            else if (buf[i] < '0' || buf[i] > '9') { valido = 0; break; }
            i++;
        }
        if (valido && i == 0) valido = 0;
        if (valido) {
            valor = 0.0f;
            float decimal = 0.0f, divisor = 10.0f;
            int enDec = 0; i = 0;
            while (buf[i] != '\0') {
                if (buf[i] == '.') { enDec = 1; }
                else {
                    int d = buf[i] - '0';
                    if (!enDec) valor = valor * 10.0f + d;
                    else { decimal += d / divisor; divisor *= 10.0f; }
                }
                i++;
            }
            valor += decimal;
            if (valor <= minimo) {
                printf("[!] Debe ser mayor a %.1f. Intente de nuevo.\n", minimo);
                valido = 0;
            }
        } else {
            printf("[!] Entrada invalida. Ingrese un numero (ej: 2 o 1.5).\n");
        }
    } while (!valido);
    return valor;
}

// Lee opcion del menu (solo 0-5, un caracter)
int leerOpcionMenu() {
    char buf[10];
    int valor, valido;
    do {
        valido = 1;
        fgets(buf, sizeof(buf), stdin);
        quitarSalto(buf);
        if (buf[0] == '\0' || buf[1] != '\0') { valido = 0; }
        else if (buf[0] < '0' || buf[0] > '5') { valido = 0; }
        else { valor = buf[0] - '0'; }
        if (!valido) printf("[!] Opcion invalida. Ingrese un numero del 0 al 5: ");
    } while (!valido);
    return valor;
}

// Busqueda case-insensitive manual
int buscarProducto(char *nombre) {
    int i;
    for (i = 0; i < numProductos; i++) {
        int j = 0, igual = 1;
        while (nombre[j] != '\0' && nombres[i][j] != '\0') {
            char a = nombre[j], b = nombres[i][j];
            if (a >= 'A' && a <= 'Z') a += 32;
            if (b >= 'A' && b <= 'Z') b += 32;
            if (a != b) { igual = 0; break; }
            j++;
        }
        if (igual && nombre[j] == '\0' && nombres[i][j] == '\0') return i;
    }
    return -1;
}

void ingresarProductos() {
    if (numProductos >= MAX_PRODUCTOS) {
        printf("\n[!] Limite de %d productos alcanzado.\n", MAX_PRODUCTOS);
        return;
    }
    printf("\n--- INGRESO DE PRODUCTO ---\n");
    char tempNombre[MAX_NOMBRE];
    int ok = 0;
    while (!ok) {
        printf("Nombre del producto: ");
        fgets(tempNombre, MAX_NOMBRE, stdin);
        quitarSalto(tempNombre);
        if (!esNombreValido(tempNombre))
            printf("[!] Nombre invalido. Use solo letras y espacios.\n");
        else if (buscarProducto(tempNombre) != -1)
            printf("[!] Ya existe un producto con ese nombre.\n");
        else ok = 1;
    }
    copiarCadena(nombres[numProductos], tempNombre);
    cantidades[numProductos]        = leerEntero("Cantidad demandada: ", 1);
    tiempoFabricacion[numProductos] = leerFlotante("Tiempo de fabricacion (horas/unidad): ", 0);
    recursosNecesarios[numProductos]= leerEntero("Recursos necesarios (unidades/producto): ", 1);
    printf("\n[OK] Producto '%s' registrado.\n", nombres[numProductos]);
    numProductos++;
}

void mostrarProductos() {
    if (numProductos == 0) { printf("\n[!] No hay productos registrados.\n"); return; }
    printf("\n%-4s %-22s %-10s %-16s %-10s\n","No.","Nombre","Cantidad","T.Fabric.(h/u)","Recursos");
    printf("----------------------------------------------------------------------\n");
    int i;
    for (i = 0; i < numProductos; i++)
        printf("%-4d %-22s %-10d %-16.2f %-10d\n",
               i+1, nombres[i], cantidades[i], tiempoFabricacion[i], recursosNecesarios[i]);
}

void editarProducto() {
    if (numProductos == 0) { printf("\n[!] No hay productos para editar.\n"); return; }
    char busqueda[MAX_NOMBRE];
    printf("\n--- EDITAR PRODUCTO ---\n");
    printf("Nombre del producto a editar: ");
    fgets(busqueda, MAX_NOMBRE, stdin);
    quitarSalto(busqueda);
    int idx = buscarProducto(busqueda);
    if (idx == -1) { printf("[!] Producto '%s' no encontrado.\n", busqueda); return; }
    printf("Producto encontrado: %s\n", nombres[idx]);
    printf("(Enter para mantener el valor actual)\n\n");

    // Nombre
    char tmp[MAX_NOMBRE];
    int ok = 0;
    while (!ok) {
        printf("Nuevo nombre [%s]: ", nombres[idx]);
        fgets(tmp, MAX_NOMBRE, stdin);
        quitarSalto(tmp);
        if (tmp[0] == '\0') { ok = 1; }
        else if (!esNombreValido(tmp)) printf("[!] Nombre invalido.\n");
        else {
            int ex = buscarProducto(tmp);
            if (ex != -1 && ex != idx) printf("[!] Nombre ya en uso.\n");
            else { copiarCadena(nombres[idx], tmp); ok = 1; }
        }
    }

    // Cantidad
    char bufC[20];
    printf("Nueva cantidad [%d]: ", cantidades[idx]);
    fgets(bufC, sizeof(bufC), stdin); quitarSalto(bufC);
    if (bufC[0] != '\0') {
        int v = 1, i = 0, val = 0;
        while (bufC[i] != '\0') { if (bufC[i]<'0'||bufC[i]>'9'){v=0;break;} val=val*10+(bufC[i]-'0'); i++; }
        if (v && val >= 1) cantidades[idx] = val;
        else printf("[!] Invalido, se mantiene el valor anterior.\n");
    }

    // Tiempo
    char bufT[20];
    printf("Nuevo tiempo [%.2f]: ", tiempoFabricacion[idx]);
    fgets(bufT, sizeof(bufT), stdin); quitarSalto(bufT);
    if (bufT[0] != '\0') {
        int v = 1, i = 0, pts = 0, enD = 0;
        float val = 0.0f, dec = 0.0f, div = 10.0f;
        while (bufT[i] != '\0') {
            if (bufT[i]=='.'){pts++;if(pts>1){v=0;break;}enD=1;}
            else if (bufT[i]<'0'||bufT[i]>'9'){v=0;break;}
            else { int d=bufT[i]-'0'; if(!enD)val=val*10+d; else{dec+=d/div;div*=10;} }
            i++;
        }
        val += dec;
        if (v && val > 0) tiempoFabricacion[idx] = val;
        else printf("[!] Invalido, se mantiene el valor anterior.\n");
    }

    // Recursos
    char bufR[20];
    printf("Nuevos recursos [%d]: ", recursosNecesarios[idx]);
    fgets(bufR, sizeof(bufR), stdin); quitarSalto(bufR);
    if (bufR[0] != '\0') {
        int v = 1, i = 0, val = 0;
        while (bufR[i] != '\0') { if (bufR[i]<'0'||bufR[i]>'9'){v=0;break;} val=val*10+(bufR[i]-'0'); i++; }
        if (v && val >= 1) recursosNecesarios[idx] = val;
        else printf("[!] Invalido, se mantiene el valor anterior.\n");
    }

    printf("\n[OK] Producto actualizado correctamente.\n");
}

void eliminarProducto() {
    if (numProductos == 0) { printf("\n[!] No hay productos para eliminar.\n"); return; }
    char busqueda[MAX_NOMBRE];
    printf("\n--- ELIMINAR PRODUCTO ---\n");
    printf("Nombre del producto a eliminar: ");
    fgets(busqueda, MAX_NOMBRE, stdin);
    quitarSalto(busqueda);
    int idx = buscarProducto(busqueda);
    if (idx == -1) { printf("[!] Producto '%s' no encontrado.\n", busqueda); return; }
    printf("Confirmar eliminacion de '%s'? (s/n): ", nombres[idx]);
    char conf[5];
    fgets(conf, sizeof(conf), stdin); quitarSalto(conf);
    if (conf[0] != 's' && conf[0] != 'S') { printf("[!] Eliminacion cancelada.\n"); return; }
    int i;
    for (i = idx; i < numProductos - 1; i++) {
        copiarCadena(nombres[i], nombres[i + 1]);
        cantidades[i]        = cantidades[i + 1];
        tiempoFabricacion[i] = tiempoFabricacion[i + 1];
        recursosNecesarios[i]= recursosNecesarios[i + 1];
    }
    numProductos--;
    printf("[OK] Producto eliminado. Quedan %d producto(s).\n", numProductos);
}

void calcularProduccion() {
    if (numProductos == 0) { printf("\n[!] No hay productos para calcular.\n"); return; }
    printf("\n--- CALCULO DE PRODUCCION ---\n");
    float tiempoDisponible   = leerFlotante("Tiempo total disponible (horas): ", 0);
    int recursosDisponibles  = leerEntero("Recursos totales disponibles: ", 1);
    float tiempoTotal = 0; int recursosTotal = 0, i;
    printf("\n%-22s %-10s %-14s %-10s\n","Producto","Cant.","T.Total(h)","Recursos");
    printf("----------------------------------------------------------\n");
    for (i = 0; i < numProductos; i++) {
        float tP = tiempoFabricacion[i] * cantidades[i];
        int   rP = recursosNecesarios[i] * cantidades[i];
        tiempoTotal += tP; recursosTotal += rP;
        printf("%-22s %-10d %-14.2f %-10d\n", nombres[i], cantidades[i], tP, rP);
    }
    printf("\n--- RESUMEN ---\n");
    printf("Tiempo requerido   : %.2f h\n", tiempoTotal);
    printf("Recursos requeridos: %d unidades\n", recursosTotal);
    printf("Tiempo disponible  : %.2f h\n", tiempoDisponible);
    printf("Recursos disponibles: %d unidades\n", recursosDisponibles);
    int ok = 1;
    if (tiempoTotal > tiempoDisponible)
        { printf("\n[X] Tiempo insuficiente. Excede %.2f h.\n", tiempoTotal - tiempoDisponible); ok = 0; }
    if (recursosTotal > recursosDisponibles)
        { printf("[X] Recursos insuficientes. Faltan %d unidades.\n", recursosTotal - recursosDisponibles); ok = 0; }
    if (ok) printf("\n[OK] La fabrica PUEDE cumplir con la demanda.\n");
    else    printf("\n[!] La fabrica NO puede cumplir con la demanda actual.\n");
}

int main() {
    int opcion;
    printf("=========================================\n");
    printf("  SISTEMA DE OPTIMIZACION DE PRODUCCION  \n");
    printf("      ElectroNova S.A.            \n");
    printf("=========================================\n");
    do {
        printf("\n--- MENU PRINCIPAL ---\n");
        printf("1. Ingresar producto\n");
        printf("2. Mostrar productos\n");
        printf("3. Editar producto\n");
        printf("4. Eliminar producto\n");
        printf("5. Calcular produccion\n");
        printf("0. Salir\n");
        printf("Opcion: ");
        opcion = leerOpcionMenu();
        switch (opcion) {
            case 1: ingresarProductos();  break;
            case 2: mostrarProductos();   break;
            case 3: editarProducto();     break;
            case 4: eliminarProducto();   break;
            case 5: calcularProduccion(); break;
            case 0: printf("\nCerrando sistema...\n"); break;
        }
    } while (opcion != 0);
    return 0;
}