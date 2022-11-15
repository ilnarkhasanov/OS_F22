echo Ilnar > _ex3.txt

chmod u-x _ex3.txt
chmod g-x _ex3.txt
chmod o-x _ex3.txt

ls -l _ex3.txt >> ex3.txt

chmod u+rwx _ex3.txt
chmod o+rwx _ex3.txt

ls -l _ex3.txt >> ex3.txt

chmod g=o _ex3.txt

ls -l _ex3.txt >> ex3.txt