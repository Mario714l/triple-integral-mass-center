#include <stdio.h>
#include <math.h>
#include "densidades.h"
#include "integracion.h"

/*
 * densidades.c
 * 
 * Implementación de funciones de densidad para cuerpos tridimensionales.
 */

double densidad_constante(double x, double y, double z, void* params) {
    /* 
     * Densidad constante unitaria
     * No depende de la posición espacial
     * Parámetros x, y, z y params no se usan, pero se mantienen por compatibilidad
     */
    (void)x;     /* Suprimir warning de parámetro no usado */
    (void)y;
    (void)z;
    (void)params;
    return 1.0;
}

double densidad_lineal(double x, double y, double z, void* params) {
    /*
     * Densidad lineal: ρ(x,y,z) = ax + by + cz
     * Combina linealmente las tres coordenadas espaciales
     * Los coeficientes a, b, c determinan la tasa de cambio en cada dirección
     * 
     * Requiere: params debe apuntar a una estructura ParamsDensidadLineal
     */
    if (params == NULL) {
        /* Si no hay parámetros, usar densidad constante */
        return 1.0;
    }
    
    ParamsDensidadLineal* p = (ParamsDensidadLineal*)params;
    return p->a * x + p->b * y + p->c * z;
}

double densidad_gaussiana(double x, double y, double z, void* params) {
    /*
     * Densidad gaussiana con simetría esférica
     * ρ(x,y,z) = exp(-(x² + y² + z²))
     * 
     * La función decrece exponencialmente con el cuadrado de la distancia
     * al origen, alcanzando su máximo en (0,0,0) con valor 1
     * 
     * params no se utiliza, pero se mantiene por compatibilidad
     */
    (void)params; /* Suprimir warning de parámetro no usado */
    double r_cuadrado = x * x + y * y + z * z;
    return exp(-r_cuadrado);
}
