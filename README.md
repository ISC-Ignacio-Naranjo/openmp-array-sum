# Suma de Arreglos con OpenMP (Mac M1)

Este proyecto demuestra cómo usar **OpenMP** para paralelizar la suma elemento a elemento de dos arreglos en un ambiente de **memoria compartida**.

Se incluyen **dos programas**:
- **demo.cpp**: ejemplo pequeño (N=10) para visualizar el reparto de trabajo entre hilos.
- **lab.cpp**: caso práctico (N=1000) con valores aleatorios y validación completa.

---

## Requisitos (Mac M1)
- macOS en Apple Silicon (M1/M2)
- Xcode Command Line Tools
- Homebrew
- Paquetes: `llvm` y `libomp`

### Instalación
```bash
xcode-select --install
brew update
brew install llvm libomp


### Estructura del proyecto
openmp-array-sum/
├─ src/
│  ├─ demo.cpp
│  └─ lab.cpp
├─ Makefile
├─ .gitignore
└─ README.md


### Compilar y ejecutar
make clean
make

### Ejecutar demo
make run-demo

### Compilar y ejecutar
make run-lab

### Controlar el número de hilos (ejemplo)
OMP_NUM_THREADS=4 make run-lab
