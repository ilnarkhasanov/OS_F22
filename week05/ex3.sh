mkfifo /tmp/ex3

gcc -pthread ex3.c -o ex3

time -o ex3.txt -a -p ./ex3 10000000 1
time -o ex3.txt -a -p ./ex3 10000000 2
time -o ex3.txt -a -p ./ex3 10000000 4
time -o ex3.txt -a -p ./ex3 10000000 10
time -o ex3.txt -a -p ./ex3 10000000 100