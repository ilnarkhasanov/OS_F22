gcc -pthread ex4.c -o ex4

time -o ex4.txt -a -p ./ex4 10000000 1
time -o ex4.txt -a -p ./ex4 10000000 2
time -o ex4.txt -a -p ./ex4 10000000 4
time -o ex4.txt -a -p ./ex4 10000000 10
time -o ex4.txt -a -p ./ex4 10000000 100