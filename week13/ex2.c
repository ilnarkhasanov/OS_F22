
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>
#include <linux/input.h>
#include <string.h>
#include <stdio.h>

int main(void)
{
    struct input_event event;

    int fd = open("/dev/input/by-path/platform-i8042-serio-0-event-kbd", O_RDONLY);
    if(fd == -1){
        perror("FAIL");
        return EXIT_FAILURE;
    }
        while (1) {
        read(fd, &event, sizeof event);
        if (event.type == EV_KEY && event.value >= 0 && event.value <= 2){
            if (event.value == 0){
                printf("RELEASED 0x%04x (%d)\n", (int)event.code, (int)event.code);
            }
            if (event.value == 1){
                printf("PRESSED 0x%04x (%d)\n", (int)event.code, (int)event.code);
            }
            if (event.value == 2){
                printf("REPEATED 0x%04x (%d)\n", (int)event.code, (int)event.code);
            }
        }
    }
    return 1;
}