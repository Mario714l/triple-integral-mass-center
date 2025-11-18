#ifndef INTEGRACION_H
#define INTEGRACION_H

/*
 * integracion.h
 * 
 * Declaraciones de funciones para integración numérica triple.
 * Implementa métodos de Riemann tridimensional y Monte Carlo.
 */

/*
 * Tipo de función: puntero a función de densidad
 * 
 * Define el tipo para funciones de densidad ρ(x, y, z, params)
 * El último parámetro permite pasar información adicional (como coeficientes)
 */
typedef double (*FuncionDensidad)(double, double, double, void*);

/*
 * Estructura para parámetros de densidad lineal
 */
typedef struct {
    double a;  // Coeficiente para x
    double b;  // Coeficiente para y
    double c;  // Coeficiente para z
} ParamsDensidadLineal;

/*
 * Estructura para resultados de centro de masa
 */
typedef struct {
    double masa;      // Masa total
    double x_barra;   // Coordenada x del centro de masa
    double y_barra;   // Coordenada y del centro de masa
    double z_barra;   // Coordenada z del centro de masa
} CentroMasa;

/*
 * Integración triple mediante sumas de Riemann
 * 
 * Calcula la integral triple ∫∫∫ f(x,y,z) dV dividiendo la región en subceldas
 * rectangulares y evaluando la función en el centro de cada subcelda.
 * 
 * Parámetros:
 *   f: función a integrar
 *   xmin, xmax: límites de integración en x
 *   ymin, ymax: límites de integración en y
 *   zmin, zmax: límites de integración en z
 *   nx, ny, nz: número de subdivisiones en cada dirección
 *   params: puntero a parámetros adicionales (para densidad lineal)
 * 
 * Retorna: valor aproximado de la integral
 */
double integral_riemann(FuncionDensidad f,
                       double xmin, double xmax,
                       double ymin, double ymax,
                       double zmin, double zmax,
                       int nx, int ny, int nz,
                       void* params);

/*
 * Integración triple mediante método de Monte Carlo
 * 
 * Calcula la integral triple ∫∫∫ f(x,y,z) dV mediante muestreo aleatorio
 * de puntos dentro de la región de integración.
 * 
 * Fórmula: I ≈ V * (1/N) * Σ f(xi, yi, zi)
 * donde V es el volumen de la región y N el número de muestras.
 * 
 * Parámetros:
 *   f: función a integrar
 *   xmin, xmax: límites de integración en x
 *   ymin, ymax: límites de integración en y
 *   zmin, zmax: límites de integración en z
 *   n_muestras: número de puntos aleatorios a generar
 *   params: puntero a parámetros adicionales (para densidad lineal)
 * 
 * Retorna: valor aproximado de la integral
 */
double integral_monte_carlo(FuncionDensidad f,
                           double xmin, double xmax,
                           double ymin, double ymax,
                           double zmin, double zmax,
                           int n_muestras,
                           void* params);

/*
 * Calcula el centro de masa de un cuerpo tridimensional
 * 
 * Utiliza el método de integración especificado para calcular:
 * - Masa total: M = ∫∫∫ ρ(x,y,z) dV
 * - Centro de masa: x̄ = (1/M) ∫∫∫ x*ρ(x,y,z) dV (y análogo para y, z)
 * 
 * Parámetros:
 *   f: función de densidad
 *   xmin, xmax, ymin, ymax, zmin, zmax: región de integración
 *   nx, ny, nz: subdivisiones (Riemann) o muestras (Monte Carlo)
 *   usar_monte_carlo: 1 para Monte Carlo, 0 para Riemann
 *   params: parámetros adicionales para la densidad
 * 
 * Retorna: estructura CentroMasa con los resultados
 */
CentroMasa calcular_centro_masa(FuncionDensidad f,
                                double xmin, double xmax,
                                double ymin, double ymax,
                                double zmin, double zmax,
                                int nx, int ny, int nz,
                                int usar_monte_carlo,
                                void* params);

#endif
