
all: run_singlecore run_multicore
build_singlecore: singlecore_scheduler.cpp
	g++ singlecore_scheduler.cpp -o single.out
# write these arguments to run in the CLI while executing 

# for running algorithim individually .
# 	g++ -g singlecore_scheduler.cpp -o single
# 	./single fifo process1.dat

# 	g++ -g singlecore_scheduler.cpp -o single
# 	./single sjf process1.dat

# 	g++ -g singlecore_scheduler.cpp -o single
# 	./single pre process1.dat

# 	g++ -g singlecore_scheduler.cpp -o single
# 	./single round process1.dat 4
	
# for multi core
# for running algorithim individually
# 	 g++ -g multicore_scheduler.cpp -o multi
# 	 ./multi.out fifo process1.dat

# 	  g++ -g multicore_scheduler.cpp -o multi
# 	 ./multi.out sjf process1.dat

# 	  g++ -g multicore_scheduler.cpp -o multi
# 	 ./multi.out pre process1.dat

# 	 g++ -g multicore_scheduler.cpp -o multi
# 	 ./multi.out fifo process1.dat 4

run_singlecore: build_singlecore
	./single.out fifo process1.dat
	./single.out sjf process1.dat
	./single.out pre process1.dat
	./single.out round process1.dat 4

build_multicore: multicore_scheduler.cpp
	g++ multicore_scheduler.cpp -o multi.out
run_multicore: build_multicore
	./multi.out fifo process1.dat
	./multi.out sjf process1.dat
	./multi.out pre process1.dat
	./multi.out round process1.dat 2
clean:
	rm -f *.out