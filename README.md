# Suma de Arreglos con OpenMP (Mac M1)

Este proyecto demuestra cómo usar **OpenMP** para paralelizar la suma elemento a elemento de dos arreglos en un ambiente de **memoria compartida**.

Se incluyen **dos programas**:
- **`demo.cpp`**: ejemplo pequeño (**N=10**) con valores determinísticos para visualizar el reparto del trabajo entre hilos.
- **`lab.cpp`**: ejemplo práctico (**N=1000**) con valores aleatorios y validación completa del resultado.

---

## Objetivo
- Crear arreglos `A` y `B`.
- Calcular el arreglo resultado `R` donde: **`R[i] = A[i] + B[i]`**.
- Paralelizar el cálculo con OpenMP usando `#pragma omp parallel for`.
- Imprimir una muestra de resultados para verificación.
- Validar que la suma es correcta para todos los índices.

---

## Requisitos (Mac M1)
- macOS en Apple Silicon (M1/M2)
- **Xcode Command Line Tools**
- **Homebrew**
- Paquetes: `llvm` y `libomp`

---

## Instalación
```bash
xcode-select --install
brew update
brew install llvm libomp
```

---

## Estructura del proyecto
```text
openmp-array-sum/
├─ src/
│  ├─ demo.cpp
│  └─ lab.cpp
├─ Makefile
├─ .gitignore
└─ README.md
```

---

## Compilar y ejecutar

### Compilar ambos programas
```bash
make clean
make
```

### Ejecutar DEMO (N=10)
Ideal para evidenciar cómo OpenMP divide el trabajo entre hilos (muestra `tid` e índices procesados).
```bash
make run-demo
```

### Ejecutar LAB (N=1000)
Genera valores aleatorios, calcula `R`, imprime los primeros 10 elementos y valida consistencia.
```bash
make run-lab
```

---

## Controlar el número de hilos (ejemplo)

Para ejecutar el LAB con 4 hilos:
```bash
OMP_NUM_THREADS=4 make run-lab
```

> Nota: En `demo.cpp` se puede forzar el número de hilos desde el código (por ejemplo 2) para que el reparto sea más evidente.

---

## ¿Qué hace OpenMP aquí?
La suma se paraleliza con:

```cpp
#pragma omp parallel for
for (int i = 0; i < N; i++) {
    R[i] = A[i] + B[i];
}
```

- OpenMP divide las iteraciones del ciclo entre varios hilos.
- Como cada iteración es independiente, este es un caso ideal para paralelización.

---

## Evidencia sugerida para la entrega
- **Captura 1:** `make run-demo` (muestra `tid` e índices calculados).
- **Captura 2:** `OMP_NUM_THREADS=4 make run-lab` (muestra valores y `Result: OK`).

---

## Autor
José Ignacio Naranjo Guerra
