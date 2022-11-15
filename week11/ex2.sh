echo "hello from future" > ../week01/file.txt

find ../week01/ -inum $(stat -c '%i' ../week01/file.txt) > ex2.txt
find ../week01/ -inum $(stat -c '%i' ../week01/file.txt) -exec rm {} \;  >> ex2.txt
