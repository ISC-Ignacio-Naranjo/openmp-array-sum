LLVM_PREFIX := $(shell brew --prefix llvm)
OMP_PREFIX  := $(shell brew --prefix libomp)

CXX := $(LLVM_PREFIX)/bin/clang++
CXXFLAGS := -O2 -std=c++17 -Wall -Wextra \
    -I$(OMP_PREFIX)/include

LDFLAGS := -L$(OMP_PREFIX)/lib -lomp
OMPFLAGS := -Xpreprocessor -fopenmp

DEMO_TARGET := openmp_demo
LAB_TARGET  := openmp_lab

DEMO_SRC := src/demo.cpp
LAB_SRC  := src/lab.cpp

all: demo lab

demo: $(DEMO_TARGET)

lab: $(LAB_TARGET)

$(DEMO_TARGET): $(DEMO_SRC)
	$(CXX) $(CXXFLAGS) $(OMPFLAGS) $(DEMO_SRC) -o $(DEMO_TARGET) $(LDFLAGS)

$(LAB_TARGET): $(LAB_SRC)
	$(CXX) $(CXXFLAGS) $(OMPFLAGS) $(LAB_SRC) -o $(LAB_TARGET) $(LDFLAGS)

run-demo: demo
	./$(DEMO_TARGET)

run-lab: lab
	./$(LAB_TARGET)

clean:
	rm -f $(DEMO_TARGET) $(LAB_TARGET)
