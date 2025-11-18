#ifndef DENSIDADES_H
#define DENSIDADES_H

/*
 * densidades.h
 * 
 * Declaraciones de funciones de densidad para cuerpos tridimensionales.
 * Cada función representa un modelo físico diferente de distribución de masa.
 */

/*
 * Densidad constante: ρ(x, y, z) = 1
 * 
 * Representa un cuerpo homogéneo donde la densidad es uniforme en todo el volumen.
 * Contexto de uso: materiales uniformes como bloques de metal puro, 
 * líquidos homogéneos, o cualquier cuerpo donde la masa se distribuye uniformemente.
 * 
 * Parámetros:
 *   x, y, z: coordenadas del punto en el espacio
 *   params: no utilizado (para compatibilidad con FuncionDensidad)
 * 
 * Retorna: 1.0 (densidad constante unitaria)
 */
double densidad_constante(double x, double y, double z, void* params);

/*
 * Densidad lineal: ρ(x, y, z) = ax + by + cz
 * 
 * Representa un cuerpo donde la densidad varía linealmente con la posición.
 * Contexto de uso: materiales con gradientes de concentración lineales,
 * como aleaciones con composición variable, atmósferas estratificadas,
 * o cuerpos sometidos a campos gravitacionales variables.
 * 
 * Parámetros:
 *   x, y, z: coordenadas del punto en el espacio
 *   params: puntero a ParamsDensidadLineal con coeficientes a, b, c
 * 
 * Retorna: el valor de densidad en el punto (x, y, z)
 */
double densidad_lineal(double x, double y, double z, void* params);

/*
 * Densidad gaussiana: ρ(x, y, z) = e^(-(x² + y² + z²))
 * 
 * Representa una distribución de masa con simetría esférica que decrece
 * exponencialmente desde el origen.
 * Contexto de uso: nubes de gas interestelares, distribuciones de carga eléctrica,
 * distribuciones de probabilidad en mecánica cuántica (función de onda),
 * modelos de densidad en núcleos atómicos, o cualquier fenómeno físico
 * donde la concentración es máxima en el centro y decrece exponencialmente.
 * 
 * Parámetros:
 *   x, y, z: coordenadas del punto en el espacio
 *   params: no utilizado (para compatibilidad con FuncionDensidad)
 * 
 * Retorna: e^(-r²) donde r² = x² + y² + z²
 */
double densidad_gaussiana(double x, double y, double z, void* params);

#endif
