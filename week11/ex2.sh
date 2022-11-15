echo "hello from future" > ../week01/file.txt

link ../week01/file.txt _ex2.txt > ex2.txt

find .. -inum $(stat -c '%i' ../week01/file.txt) >> ex2.txt
find .. -inum $(stat -c '%i' ../week01/file.txt) -exec rm {} \;  >> ex2.txt
