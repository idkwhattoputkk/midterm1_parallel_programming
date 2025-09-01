CC = g++
CFLAGS = -std=c++11 -Wall -O2
OPENMP_FLAGS = -Xpreprocessor -fopenmp -I/usr/local/opt/libomp/include -L/usr/local/opt/libomp/lib -lomp
PTHREAD_FLAGS = -pthread
MPI_CC = mpicxx

SRC_DIR = src
BIN_DIR = bin

SOURCES = $(SRC_DIR)/ImageProcessor.cpp
SEQUENTIAL_OBJ = $(SRC_DIR)/sequential_filterer.cpp
PTHREADS_OBJ = $(SRC_DIR)/pthreads_filterer.cpp
OPENMP_OBJ = $(SRC_DIR)/openmp_filterer.cpp
MPI_OBJ = $(SRC_DIR)/mpi_filterer.cpp

TARGETS = $(BIN_DIR)/filterer $(BIN_DIR)/pth_filterer $(BIN_DIR)/omp_filterer $(BIN_DIR)/mpi_filterer

.PHONY: all clean test

all: $(BIN_DIR) $(TARGETS)

$(BIN_DIR):
	mkdir -p $(BIN_DIR)

$(BIN_DIR)/filterer: $(SOURCES) $(SEQUENTIAL_OBJ)
	$(CC) $(CFLAGS) -o $@ $^

$(BIN_DIR)/pth_filterer: $(SOURCES) $(PTHREADS_OBJ)
	$(CC) $(CFLAGS) $(PTHREAD_FLAGS) -o $@ $^

$(BIN_DIR)/omp_filterer: $(SOURCES) $(OPENMP_OBJ)
	$(CC) $(CFLAGS) $(OPENMP_FLAGS) -o $@ $^

$(BIN_DIR)/mpi_filterer: $(SOURCES) $(MPI_OBJ)
	$(MPI_CC) $(CFLAGS) -o $@ $^

clean:
	rm -rf $(BIN_DIR)
	rm -f *.o

test: all
	@echo "Testing sequential version..."
	./$(BIN_DIR)/filterer images/lena.ppm output_sequential.ppm --f blur
	@echo "Testing pthreads version..."
	./$(BIN_DIR)/pth_filterer images/lena.ppm output_pthreads.ppm --f blur
	@echo "Testing OpenMP version..."
	./$(BIN_DIR)/omp_filterer images/lena.ppm output_openmp.ppm
	@echo "Testing MPI version..."
	mpirun -np 4 ./$(BIN_DIR)/mpi_filterer images/lena.ppm output_mpi.ppm

install-deps:
	@echo "Installing dependencies..."
	sudo apt-get update
	sudo apt-get install -y g++ make libopenmpi-dev openmpi-bin
	@echo "Dependencies installed successfully"

run-benchmark: all
	@echo "Running performance benchmark..."
	@echo "Image,Filter,Version,Wall_Time_MS,CPU_Time_MS" > results/performance_data.csv
	@echo "Running sequential tests..."
	./$(BIN_DIR)/filterer images/lena.ppm output_sequential.ppm --f blur
	./$(BIN_DIR)/filterer images/fruit.ppm output_sequential_fruit.ppm --f blur
	./$(BIN_DIR)/filterer images/puj.ppm output_sequential_puj.ppm --f blur
	@echo "Running pthreads tests..."
	./$(BIN_DIR)/pth_filterer images/damma.pgm output_pthreads_damma.pgm --f blur
	./$(BIN_DIR)/pth_filterer images/sulfur.pgm output_pthreads_sulfur.pgm --f blur
	@echo "Running OpenMP tests..."
	./$(BIN_DIR)/omp_filterer images/damma.pgm output_openmp_damma.pgm
	./$(BIN_DIR)/omp_filterer images/sulfur.pgm output_openmp_sulfur.pgm
	@echo "Running MPI tests..."
	mpirun -np 4 ./$(BIN_DIR)/mpi_filterer images/damma.pgm output_mpi_damma.pgm
	mpirun -np 4 ./$(BIN_DIR)/mpi_filterer images/sulfur.pgm output_mpi_sulfur.pgm
	@echo "Benchmark completed. Check results/performance_data.csv for timing data."
