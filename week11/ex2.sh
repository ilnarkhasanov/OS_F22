echo "hello from future" > ../week01/file.txt

find ../week01/ -inum 5549720 >> ex2.txt
find ../week01/ -inum 5549720 -exec rm {} \;  >> ex2.txt
