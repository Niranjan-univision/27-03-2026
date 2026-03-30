#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>
 
#define DEVICE "/dev/Niranjan"
 
int main()
{
    int fd;
    char option;
    char write_buf[100];
    char read_buf[100];
 
    /* Open device */
    fd = open(DEVICE, O_RDWR);
    if (fd < 0) {
        perror("Cannot open device");
        return -1;
    }
 
    while (1) {
        printf("\n===== MENU =====\n");
        printf("r → Read from device\n");
        printf("w → Write to device\n");
        printf("q → Quit\n");
        printf("Enter option: ");
        scanf(" %c", &option);
 
        switch (option) {
 
        case 'w':
            printf("Enter data to write: ");
            scanf(" %[^\n]", write_buf);
 
            write(fd, write_buf, strlen(write_buf));
            printf("Data written to device\n");
            break;
 
        case 'r':
            read(fd, read_buf, sizeof(read_buf));
            printf("Data read from device: %s\n", read_buf);
            break;
 
        case 'q':
            close(fd);
            printf("Exiting...\n");
            return 0;
 
        default:
            printf("Invalid option\n");
        }
    }
 
    return 0;
}
