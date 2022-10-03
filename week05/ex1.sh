mkfifo /tmp/ex1

gcc publisher.c -o publisher
gcc subscriber.c -o subscriber

gnome-terminal -- ./publisher 4

gnome-terminal -- ./subscriber
gnome-terminal -- ./subscriber
gnome-terminal -- ./subscriber
gnome-terminal -- ./subscriber