#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "integracion.h"
#include "densidades.h"

/*
 * integracion.c
 * 
 * Implementación de métodos de integración numérica triple.
 */

/*
 * Función auxiliar para evaluación de densidad con parámetros
 * Simplificada: ahora todas las funciones de densidad aceptan params
 */
static double evaluar_densidad(FuncionDensidad f, double x, double y, double z, void* params) {
    return f(x, y, z, params);
}

double integral_riemann(FuncionDensidad f,
                       double xmin, double xmax,
                       double ymin, double ymax,
                       double zmin, double zmax,
                       int nx, int ny, int nz,
                       void* params) {
    /*
     * Método de Riemann tridimensional
     * 
     * 1. Divide la región [xmin,xmax] × [ymin,ymax] × [zmin,zmax]
     *    en nx × ny × nz subceldas rectangulares
     * 2. Calcula el volumen de cada subcelda: ΔV = Δx * Δy * Δz
     * 3. Evalúa la función en el centro de cada subcelda
     * 4. Suma todas las contribuciones: I ≈ Σ f(xi, yi, zi) * ΔV
     */
    
    /* Calcular tamaño de cada subcelda */
    double dx = (xmax - xmin) / nx;
    double dy = (ymax - ymin) / ny;
    double dz = (zmax - zmin) / nz;
    
    /* Volumen de cada subcelda */
    double dV = dx * dy * dz;
    
    /* Acumulador para la suma */
    double suma = 0.0;
    
    /* Triple bucle para recorrer todas las subceldas */
    for (int i = 0; i < nx; i++) {
        /* Centro de la subcelda en x */
        double x = xmin + (i + 0.5) * dx;
        
        for (int j = 0; j < ny; j++) {
            /* Centro de la subcelda en y */
            double y = ymin + (j + 0.5) * dy;
            
            for (int k = 0; k < nz; k++) {
                /* Centro de la subcelda en z */
                double z = zmin + (k + 0.5) * dz;
                
                /* Evaluar función en el centro de la subcelda */
                double valor = evaluar_densidad(f, x, y, z, params);
                
                /* Acumular contribución */
                suma += valor;
            }
        }
    }
    
    /* Multiplicar por el volumen de cada subcelda */
    return suma * dV;
}

double integral_monte_carlo(FuncionDensidad f,
                           double xmin, double xmax,
                           double ymin, double ymax,
                           double zmin, double zmax,
                           int n_muestras,
                           void* params) {
    /*
     * Método de Monte Carlo
     * 
     * 1. Calcula el volumen total de la región: V = (xmax-xmin)(ymax-ymin)(zmax-zmin)
     * 2. Genera N puntos aleatorios uniformemente distribuidos en la región
     * 3. Evalúa la función en cada punto: f(xi, yi, zi)
     * 4. Calcula el promedio: <f> = (1/N) Σ f(xi, yi, zi)
     * 5. Estima la integral: I ≈ V * <f>
     * 
     * La precisión mejora con √N (error proporcional a 1/√N)
     * 
     * Nota: srand() debe inicializarse una sola vez al inicio del programa,
     * no en cada llamada a esta función
     */
    
    /* Calcular volumen de la región */
    double V = (xmax - xmin) * (ymax - ymin) * (zmax - zmin);
    
    /* Acumulador para el promedio */
    double suma = 0.0;
    
    /* Generar n_muestras puntos aleatorios y evaluar función */
    for (int i = 0; i < n_muestras; i++) {
        /* Generar coordenadas aleatorias uniformemente en [xmin, xmax] × [ymin, ymax] × [zmin, zmax] */
        double x = xmin + ((double)rand() / RAND_MAX) * (xmax - xmin);
        double y = ymin + ((double)rand() / RAND_MAX) * (ymax - ymin);
        double z = zmin + ((double)rand() / RAND_MAX) * (zmax - zmin);
        
        /* Evaluar función en el punto aleatorio */
        double valor = evaluar_densidad(f, x, y, z, params);
        
        /* Acumular para el promedio */
        suma += valor;
    }
    
    /* Calcular promedio y multiplicar por volumen */
    double promedio = suma / n_muestras;
    return V * promedio;
}

CentroMasa calcular_centro_masa(FuncionDensidad f,
                                double xmin, double xmax,
                                double ymin, double ymax,
                                double zmin, double zmax,
                                int nx, int ny, int nz,
                                int usar_monte_carlo,
                                void* params) {
    /*
     * Cálculo del centro de masa
     * 
     * Paso 1: Calcular masa total M = ∫∫∫ ρ(x,y,z) dV
     * Paso 2: Calcular momentos:
     *         Mx = ∫∫∫ x*ρ(x,y,z) dV
     *         My = ∫∫∫ y*ρ(x,y,z) dV
     *         Mz = ∫∫∫ z*ρ(x,y,z) dV
     * Paso 3: Calcular coordenadas del centro de masa:
     *         x̄ = Mx/M,  ȳ = My/M,  z̄ = Mz/M
     */
    
    CentroMasa resultado;
    
    /* Validar parámetros según método */
    if (usar_monte_carlo) {
        /* Para Monte Carlo: nx contiene el número de muestras */
        if (nx <= 0) {
            fprintf(stderr, "Error: número de muestras debe ser > 0 (nx=%d)\n", nx);
            resultado.masa = 0.0;
            resultado.x_barra = 0.0;
            resultado.y_barra = 0.0;
            resultado.z_barra = 0.0;
            return resultado;
        }
    } else {
        /* Para Riemann: nx, ny, nz deben ser > 0 */
        if (nx <= 0 || ny <= 0 || nz <= 0) {
            fprintf(stderr, "Error: subdivisiones deben ser > 0 (nx=%d, ny=%d, nz=%d)\n", nx, ny, nz);
            resultado.masa = 0.0;
            resultado.x_barra = 0.0;
            resultado.y_barra = 0.0;
            resultado.z_barra = 0.0;
            return resultado;
        }
    }
    
    /* Paso 1: Calcular masa total */
    if (usar_monte_carlo) {
        resultado.masa = integral_monte_carlo(f, xmin, xmax, ymin, ymax, zmin, zmax, nx, params);
    } else {
        resultado.masa = integral_riemann(f, xmin, xmax, ymin, ymax, zmin, zmax, nx, ny, nz, params);
    }
    
    /* Verificar que la masa no sea cero o negativa */
    if (resultado.masa <= 0.0) {
        fprintf(stderr, "Advertencia: masa calculada = %f (debe ser positiva)\n", resultado.masa);
        resultado.x_barra = 0.0;
        resultado.y_barra = 0.0;
        resultado.z_barra = 0.0;
        return resultado;
    }
    
    /* Paso 2: Calcular momentos respecto a cada eje */
    
    /* Función auxiliar para momento en x: x * ρ(x,y,z) */
    double momento_x, momento_y, momento_z;
    
    if (usar_monte_carlo) {
        /* Para Monte Carlo, calcular momentos con muestreo
         * Nota: nx contiene el número de muestras, ny y nz no se usan */
        double V = (xmax - xmin) * (ymax - ymin) * (zmax - zmin);
        double suma_x = 0.0, suma_y = 0.0, suma_z = 0.0;
        
        /* Generar nx muestras aleatorias */
        for (int i = 0; i < nx; i++) {
            double x = xmin + ((double)rand() / RAND_MAX) * (xmax - xmin);
            double y = ymin + ((double)rand() / RAND_MAX) * (ymax - ymin);
            double z = zmin + ((double)rand() / RAND_MAX) * (zmax - zmin);
            
            double rho = evaluar_densidad(f, x, y, z, params);
            suma_x += x * rho;
            suma_y += y * rho;
            suma_z += z * rho;
        }
        
        momento_x = V * suma_x / nx;
        momento_y = V * suma_y / nx;
        momento_z = V * suma_z / nx;
        
    } else {
        /* Para Riemann, calcular momentos con sumas */
        double dx = (xmax - xmin) / nx;
        double dy = (ymax - ymin) / ny;
        double dz = (zmax - zmin) / nz;
        double dV = dx * dy * dz;
        
        momento_x = 0.0;
        momento_y = 0.0;
        momento_z = 0.0;
        
        for (int i = 0; i < nx; i++) {
            double x = xmin + (i + 0.5) * dx;
            
            for (int j = 0; j < ny; j++) {
                double y = ymin + (j + 0.5) * dy;
                
                for (int k = 0; k < nz; k++) {
                    double z = zmin + (k + 0.5) * dz;
                    double rho = evaluar_densidad(f, x, y, z, params);
                    
                    momento_x += x * rho;
                    momento_y += y * rho;
                    momento_z += z * rho;
                }
            }
        }
        
        momento_x *= dV;
        momento_y *= dV;
        momento_z *= dV;
    }
    
    /* Paso 3: Calcular coordenadas del centro de masa */
    resultado.x_barra = momento_x / resultado.masa;
    resultado.y_barra = momento_y / resultado.masa;
    resultado.z_barra = momento_z / resultado.masa;
    
    return resultado;
}
