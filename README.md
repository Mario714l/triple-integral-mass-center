# Cálculo de Masa y Centro de Masa mediante Integración Triple

**Universidad Nacional de Colombia**  
**Curso de Cálculo Vectorial**

## Descripción

Este programa calcula la masa total y el centro de masa de un cuerpo tridimensional con densidad variable mediante integración numérica triple. Implementa dos métodos de integración:

- **Sumas de Riemann**: División regular del dominio en subceldas
- **Monte Carlo**: Muestreo aleatorio de puntos

## Fundamento Teórico

### Masa Total
```
M = ∫∫∫_V ρ(x, y, z) dV
```

### Centro de Masa
```
x̄ = (1/M) ∫∫∫_V x·ρ(x, y, z) dV
ȳ = (1/M) ∫∫∫_V y·ρ(x, y, z) dV
z̄ = (1/M) ∫∫∫_V z·ρ(x, y, z) dV
```

## Funciones de Densidad Implementadas

### 1. Densidad Constante
```
ρ(x, y, z) = 1
```
Representa un cuerpo homogéneo con distribución uniforme de masa.

### 2. Densidad Lineal
```
ρ(x, y, z) = ax + by + cz
```
Representa un cuerpo con gradiente lineal de densidad, útil para modelar materiales con composición variable.

### 3. Densidad Gaussiana
```
ρ(x, y, z) = e^(-(x² + y² + z²))
```
Representa una distribución con simetría esférica que decrece exponencialmente, útil para modelar nubes de gas o distribuciones de carga.

## Estructura del Proyecto

```
triple_integral/
├── src/
│   ├── main.c           # Programa principal e interfaz de usuario
│   ├── integracion.c    # Implementación de métodos numéricos
│   └── densidades.c     # Funciones de densidad
├── include/
│   ├── integracion.h    # Declaraciones de integración
│   └── densidades.h     # Declaraciones de densidades
├── Makefile             # Automatización de compilación
└── README.md            # Este archivo
```

## Compilación

### Requisitos
- Compilador GCC
- Biblioteca estándar de C
- Make

### Compilar el proyecto
```bash
make
```

Esto generará el ejecutable `integral_triple`.

### Limpiar archivos compilados
```bash
make clean
```

## Uso

### Ejecutar el programa
```bash
./integral_triple
```

### Flujo de ejecución

1. **Seleccionar tipo de densidad**:
   - Densidad constante
   - Densidad lineal (se solicitarán coeficientes a, b, c)
   - Densidad gaussiana

2. **Definir región de integración**:
   - Límites en x: [xmin, xmax]
   - Límites en y: [ymin, ymax]
   - Límites en z: [zmin, zmax]

3. **Seleccionar método de integración**:
   - **Riemann**: especificar número de subdivisiones (nx, ny, nz)
   - **Monte Carlo**: especificar número de muestras

4. **Visualizar resultados**:
   - Masa total (M)
   - Centro de masa (x̄, ȳ, z̄)
   - Tiempo de ejecución

## Resultados

Los resultados se guardan automáticamente en `resultados.csv` con el siguiente formato:

```csv
Metodo,Densidad,Nx,Ny,Nz,M,x_bar,y_bar,z_bar,Tiempo
```

## Ejemplo de Uso

### Caso 1: Densidad constante en cubo unitario
- Densidad: Constante (ρ = 1)
- Región: [0,1] × [0,1] × [0,1]
- Método: Riemann con nx=ny=nz=10
- Resultado esperado: M = 1, Centro = (0.5, 0.5, 0.5)

### Caso 2: Densidad gaussiana
- Densidad: Gaussiana
- Región: [-2,2] × [-2,2] × [-2,2]
- Método: Monte Carlo con 100,000 muestras
- Resultado esperado: Centro cerca de (0, 0, 0)

## Verificación

Para verificar la correcta implementación, se recomienda:

1. Probar con densidad constante en región conocida
2. Comparar resultados entre ambos métodos
3. Aumentar gradualmente nx, ny, nz (Riemann) o n_muestras (Monte Carlo)
4. Observar convergencia de resultados

## Método de Riemann

Divide la región en subceldas y evalúa la función en el centro de cada una:

```
ΔV = Δx · Δy · Δz
I ≈ Σ f(xi, yi, zi) · ΔV
```

**Ventajas**: Determinístico, convergencia predecible  
**Desventajas**: Costoso para alta precisión (O(n³))

## Método de Monte Carlo

Genera puntos aleatorios y calcula el promedio:

```
I ≈ V · (1/N) Σ f(xi, yi, zi)
```

**Ventajas**: Eficiente para altas dimensiones, fácil de paralelizar  
**Desventajas**: Error aleatorio, requiere muchas muestras para alta precisión

## Medición de Tiempo

El programa utiliza `clock()` de `time.h` para medir el tiempo de ejecución:

```c
clock_t inicio = clock();
// ... cálculos ...
clock_t fin = clock();
double tiempo = (double)(fin - inicio) / CLOCKS_PER_SEC;
```