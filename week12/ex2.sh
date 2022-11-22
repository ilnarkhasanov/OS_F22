# Change Directory to lofsdisk/
cd lofsdisk

# Create/override file1 and file2 with name and surname respectively
echo "Ilnar" > file1
echo "Khasanov" > file2

touch ex2.txt
sudo chmod 777 ex2.txt

# Compile a program and save the .out file in lofsdisk/
gcc ../ex2.c -o ex2.out

# Try to create a lib/
if [[ ! -d lib ]]; then
    mkdir lib
fi
# Try to create a lib64/
if [[ ! -d lib64 ]]; then
    mkdir lib64
fi
# Try to create a usr/lib/
if [[ ! -d usr/lib ]]; then
    mkdir -p usr/lib
fi
# Try to create a usr/lib64/
if [[ ! -d usr/lib64 ]]; then
    mkdir -p usr/lib64
fi
# Try to create a bin/
if [[ ! -d bin ]]; then
    mkdir bin
fi

cp /bin/bash bin
cp /bin/cat bin
cp /bin/echo bin
cp /bin/ls bin

programs=(/bin/bash /bin/cat /bin/echo /bin/ls)
for program in "${programs[@]}"
do
    shared_libraries="$(ldd $program | egrep -o '/lib.*\.[0-9]')"

    for library in $shared_libraries;
    do
        cp -v --parents "$library" .
    done
done

sudo chroot . /bin/bash -c "./ex2.out > ex2.txt && exit"
sudo ./ex2.out >> ex2.txt