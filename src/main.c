#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "integracion.h"
#include "densidades.h"

/*
 * main.c
 * 
 * Programa principal para cálculo de masa y centro de masa
 * mediante integración triple numérica.
 * 
 * Universidad Nacional de Colombia
 * Curso de Cálculo Vectorial
 */

/*
 * Función para mostrar el menú principal
 */
void mostrar_menu() {
    printf("\n=== CÁLCULO DE MASA Y CENTRO DE MASA ===\n");
    printf("Universidad Nacional de Colombia\n\n");
}

/*
 * Función para mostrar y seleccionar tipo de densidad
 */
int seleccionar_densidad() {
    int opcion;
    printf("\nSeleccione el tipo de densidad:\n");
    printf("1. Densidad constante: ρ(x,y,z) = 1\n");
    printf("2. Densidad lineal: ρ(x,y,z) = ax + by + cz\n");
    printf("3. Densidad gaussiana: ρ(x,y,z) = e^(-(x²+y²+z²))\n");
    printf("Opción: ");
    scanf("%d", &opcion);
    return opcion;
}

/*
 * Función para seleccionar método de integración
 */
int seleccionar_metodo() {
    int opcion;
    printf("\nSeleccione el método de integración:\n");
    printf("1. Sumas de Riemann (subdivisiones regulares)\n");
    printf("2. Monte Carlo (muestreo aleatorio)\n");
    printf("Opción: ");
    scanf("%d", &opcion);
    return opcion;
}

/*
 * Función para obtener límites de integración
 */
void obtener_limites(double* xmin, double* xmax,
                    double* ymin, double* ymax,
                    double* zmin, double* zmax) {
    printf("\n--- Límites de integración ---\n");
    printf("Ingrese xmin: ");
    scanf("%lf", xmin);
    printf("Ingrese xmax: ");
    scanf("%lf", xmax);
    
    printf("Ingrese ymin: ");
    scanf("%lf", ymin);
    printf("Ingrese ymax: ");
    scanf("%lf", ymax);
    
    printf("Ingrese zmin: ");
    scanf("%lf", zmin);
    printf("Ingrese zmax: ");
    scanf("%lf", zmax);
}

/*
 * Función para escribir resultados en archivo CSV
 */
void escribir_csv(const char* metodo, const char* densidad,
                 int nx, int ny, int nz,
                 double masa, double x_bar, double y_bar, double z_bar,
                 double tiempo) {
    FILE* archivo;
    int archivo_existe = 0;
    
    /* Verificar si el archivo ya existe */
    archivo = fopen("resultados.csv", "r");
    if (archivo != NULL) {
        archivo_existe = 1;
        fclose(archivo);
    }
    
    /* Abrir archivo en modo append */
    archivo = fopen("resultados.csv", "a");
    if (archivo == NULL) {
        fprintf(stderr, "Error: No se pudo abrir el archivo resultados.csv\n");
        return;
    }
    
    /* Si el archivo no existía, escribir encabezado */
    if (!archivo_existe) {
        fprintf(archivo, "Metodo,Densidad,Nx,Ny,Nz,M,x_bar,y_bar,z_bar,Tiempo\n");
    }
    
    /* Escribir datos */
    fprintf(archivo, "%s,%s,%d,%d,%d,%.10f,%.10f,%.10f,%.10f,%.6f\n",
            metodo, densidad, nx, ny, nz, masa, x_bar, y_bar, z_bar, tiempo);
    
    fclose(archivo);
    printf("\nResultados guardados en resultados.csv\n");
}

int main() {
    /* Variables para límites de integración */
    double xmin, xmax, ymin, ymax, zmin, zmax;
    
    /* Variables para configuración */
    int tipo_densidad, tipo_metodo;
    int nx, ny, nz;
    
    /* Variables para densidad lineal */
    ParamsDensidadLineal params_lineal;
    void* params = NULL;
    
    /* Variables para resultados */
    CentroMasa resultado;
    
    /* Variables para medición de tiempo */
    clock_t tiempo_inicio, tiempo_fin;
    double tiempo_total;
    
    /* Nombres para CSV */
    const char* nombre_metodo;
    const char* nombre_densidad;
    
    /* Inicializar generador de números aleatorios una sola vez */
    srand(time(NULL));
    
    /* Mostrar menú */
    mostrar_menu();
    
    /* Seleccionar tipo de densidad */
    tipo_densidad = seleccionar_densidad();
    
    /* Configurar función de densidad */
    FuncionDensidad funcion_densidad;
    
    switch (tipo_densidad) {
        case 1:
            funcion_densidad = densidad_constante;
            nombre_densidad = "Constante";
            printf("\nDensidad seleccionada: ρ(x,y,z) = 1\n");
            break;
            
        case 2:
            funcion_densidad = densidad_lineal;
            nombre_densidad = "Lineal";
            printf("\nDensidad lineal: ρ(x,y,z) = ax + by + cz\n");
            printf("Ingrese coeficiente a: ");
            scanf("%lf", &params_lineal.a);
            printf("Ingrese coeficiente b: ");
            scanf("%lf", &params_lineal.b);
            printf("Ingrese coeficiente c: ");
            scanf("%lf", &params_lineal.c);
            params = &params_lineal;
            break;
            
        case 3:
            funcion_densidad = densidad_gaussiana;
            nombre_densidad = "Gaussiana";
            printf("\nDensidad seleccionada: ρ(x,y,z) = e^(-(x²+y²+z²))\n");
            break;
            
        default:
            printf("Opción inválida. Usando densidad constante.\n");
            funcion_densidad = densidad_constante;
            nombre_densidad = "Constante";
            break;
    }
    
    /* Obtener límites de integración */
    obtener_limites(&xmin, &xmax, &ymin, &ymax, &zmin, &zmax);
    
    /* Validar límites */
    if (xmin >= xmax || ymin >= ymax || zmin >= zmax) {
        fprintf(stderr, "Error: Los límites deben cumplir min < max en cada dirección\n");
        return 1;
    }
    
    /* Seleccionar método de integración */
    tipo_metodo = seleccionar_metodo();
    
    int usar_monte_carlo = 0;
    
    if (tipo_metodo == 1) {
        /* Método de Riemann */
        nombre_metodo = "Riemann";
        printf("\n--- Subdivisiones para Riemann ---\n");
        printf("Número de subdivisiones en x (nx): ");
        scanf("%d", &nx);
        printf("Número de subdivisiones en y (ny): ");
        scanf("%d", &ny);
        printf("Número de subdivisiones en z (nz): ");
        scanf("%d", &nz);
        
        /* Validar subdivisiones */
        if (nx <= 0 || ny <= 0 || nz <= 0) {
            fprintf(stderr, "Error: Las subdivisiones deben ser mayores que cero\n");
            return 1;
        }
        
        usar_monte_carlo = 0;
        
    } else if (tipo_metodo == 2) {
        /* Método de Monte Carlo */
        nombre_metodo = "MonteCarlo";
        printf("\n--- Configuración de Monte Carlo ---\n");
        printf("Número de muestras aleatorias: ");
        scanf("%d", &nx);
        
        /* Validar número de muestras */
        if (nx <= 0) {
            fprintf(stderr, "Error: El número de muestras debe ser mayor que cero\n");
            return 1;
        }
        
        ny = nz = 0; /* No se usan para Monte Carlo */
        usar_monte_carlo = 1;
        
    } else {
        printf("Opción inválida. Usando Riemann.\n");
        nombre_metodo = "Riemann";
        printf("Número de subdivisiones en x (nx): ");
        scanf("%d", &nx);
        printf("Número de subdivisiones en y (ny): ");
        scanf("%d", &ny);
        printf("Número de subdivisiones en z (nz): ");
        scanf("%d", &nz);
        
        /* Validar subdivisiones */
        if (nx <= 0 || ny <= 0 || nz <= 0) {
            fprintf(stderr, "Error: Las subdivisiones deben ser mayores que cero\n");
            return 1;
        }
        
        usar_monte_carlo = 0;
    }
    
    /* Iniciar medición de tiempo */
    tiempo_inicio = clock();
    
    /* Calcular centro de masa */
    printf("\nCalculando...\n");
    resultado = calcular_centro_masa(funcion_densidad,
                                     xmin, xmax, ymin, ymax, zmin, zmax,
                                     nx, ny, nz,
                                     usar_monte_carlo,
                                     params);
    
    /* Finalizar medición de tiempo */
    tiempo_fin = clock();
    tiempo_total = (double)(tiempo_fin - tiempo_inicio) / CLOCKS_PER_SEC;
    
    /* Mostrar resultados */
    printf("\n=== RESULTADOS ===\n");
    printf("Masa total (M):       %.10f\n", resultado.masa);
    printf("Centro de masa:\n");
    printf("  x̄ = %.10f\n", resultado.x_barra);
    printf("  ȳ = %.10f\n", resultado.y_barra);
    printf("  z̄ = %.10f\n", resultado.z_barra);
    printf("\nTiempo de ejecución:  %.6f segundos\n", tiempo_total);
    
    /* Guardar resultados en CSV */
    escribir_csv(nombre_metodo, nombre_densidad,
                nx, ny, nz,
                resultado.masa, resultado.x_barra, resultado.y_barra, resultado.z_barra,
                tiempo_total);
    
    return 0;
}
