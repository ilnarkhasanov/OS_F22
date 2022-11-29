#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>
#include <linux/input.h>
#include <string.h>
#include <stdio.h>

int main(void)
{
    int list[10];
    int pressed = 0;

    struct input_event event;

    int holds = -1;

    int fd = open("/dev/input/by-path/platform-i8042-serio-0-event-kbd", O_RDONLY);
    if(fd == -1){
        perror("FAIL");
        return EXIT_FAILURE;
    }
        while (1) {
        read(fd, &event, sizeof event);
        if (event.type == EV_KEY && event.value >= 0 && event.value <= 2){
            if (event.value == 0){
                // printf("RELEASED 0x%04x (%d)\n", (int)event.code, (int)event.code);
                
                for (int i = 0; i < pressed; i++){
                    if (list[i] == (int)event.code){
                        for (int j = i + 1; j < pressed; j++){
                            list[j - 1] = list[j];
                        }

                        pressed--;

                        break;
                    }
                }
            }
            if (event.value == 1){
                // printf("PRESSED 0x%04x (%d)\n", (int)event.code, (int)event.code);
                list[pressed] = (int)event.code;
                pressed++;
            }
            if (event.value == 2){
                printf("REPEATED 0x%04x (%d)\n", (int)event.code, (int)event.code);


                if (pressed == 2){
                    if (list[0] == 18 && list[1] == 25 || list[0] == 25 && list[1] == 18){
                        printf("I passed the Exam\n");
                    }
                }

                else if (pressed == 3){
                    for (int i = 0; i < 3; i++){
                        printf("%d ", list[i]);
                    }
                    printf("\n");

                    if (list[0] == 46 && list[1] == 30 && list[2] == 25
                     || list[0] == 46 && list[1] == 25 && list[2] == 30
                     || list[0] == 25 && list[1] == 46 && list[2] == 30
                     || list[0] == 25 && list[1] == 30 && list[2] == 46
                     || list[0] == 30 && list[1] == 25 && list[2] == 46
                     || list[0] == 30 && list[1] == 46 && list[2] == 25){
                        printf("Get some cappuccino!\n");
                    }
                }
            }
        }
    }
    return 1;
}