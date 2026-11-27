cc = mpic++

spmv_sources = main.cc mmio.cc common.cc
spmv_objects = $(addsuffix .o, $(basename $(spmv_sources)))

flags = -g -W -Wall -std=c++14 -fopenmp -DDEBUG=0

spmv_target = spmv

ACCOUNT     ?= cis431_531
PARTITION   ?= compute
NODES       ?= 1
NTASKS_NODE ?= 8
CPUS_TASK   ?= 1
TIME_LIMIT  ?= 00:02:00
MEM_LIMIT   ?= 8000M
ARGS        ?= cant/cant.mtx cant/b.mtx ./ans.mtx

.PHONY: all run run-only clean

all: $(spmv_target)

$(spmv_target) : $(spmv_objects)
	$(cc) $(flags) -o $(spmv_target) $(spmv_objects)

%.o : %.cc
	$(cc) -c $(flags) $< -o $@

run: all
	salloc --account=$(ACCOUNT) --partition=$(PARTITION) --nodes=$(NODES) --ntasks-per-node=$(NTASKS_NODE) --cpus-per-task=$(CPUS_TASK) --mem=$(MEM_LIMIT) --time=$(TIME_LIMIT) bash -c 'module purge && module load gcc/13.1.0 && module load openmpi/4.1.6 && export OMP_NUM_THREADS=$(CPUS_TASK) && mpirun -np $$(( $(NODES) * $(NTASKS_NODE) )) ./$(spmv_target) $(ARGS)'

run-only:
	salloc --account=$(ACCOUNT) --partition=$(PARTITION) --nodes=$(NODES) --ntasks-per-node=$(NTASKS_NODE) --cpus-per-task=$(CPUS_TASK) --mem=$(MEM_LIMIT) --time=$(TIME_LIMIT) bash -c 'module purge && module load gcc/13.1.0 && module load openmpi/4.1.6 && export OMP_NUM_THREADS=$(CPUS_TASK) && mpirun -np $$(( $(NODES) * $(NTASKS_NODE) )) ./$(spmv_target) $(ARGS)'

clean:
	rm -rf $(spmv_target) $(spmv_objects)
