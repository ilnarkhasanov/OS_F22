#!/bin/bash

date
sleep 3

mkdir root_folder

date
sleep 3

touch root.txt

date
sleep 3

mkdir home_folder

date
sleep 3

touch home.txt

ls -tr / > root_folder/root.txt
ls -tr ~ > home_folder/home.txt

more root_folder/root.txt
more home_folder/home.txt

ls root_folder
ls home_folder
