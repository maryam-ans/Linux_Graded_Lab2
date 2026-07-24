#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>

int main() {

    int fd;

    fd = open("employee_records.txt", O_RDWR | O_CREAT, 0644);

    if(fd < 0){
        printf("Error opening file.\n");
        return 1;
    }

    write(fd, "101 John\n", 9);
    write(fd, "102 Mary\n", 9);
    write(fd, "103 David\n", 10);

    lseek(fd, 9, SEEK_SET);

    write(fd, "102 Alice\n",10);

    lseek(fd, 0, SEEK_SET);

    char buffer[100];

    int bytes = read(fd, buffer, sizeof(buffer)-1);

    buffer[bytes] = '\0';

    printf("Employee Records:\n%s", buffer);

    close(fd);

    return 0;
}