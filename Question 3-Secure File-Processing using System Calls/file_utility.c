#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>

// Fixed-size struct ensures we can calculate offsets for lseek
typedef struct {
    int id;
    char name[20];
} Employee;

int main() {
    int fd;
    Employee emp1 = {1, "Alice"};
    Employee emp2 = {2, "Bob"};
    Employee read_emp;

    // 1. Create/Open the file securely (rw-r-----)
    fd = open("employees.dat", O_CREAT | O_RDWR | O_TRUNC, 0640);
    if (fd == -1) {
        perror("Failed to open file");
        return 1;
    }

    // 2. Write records
    write(fd, &emp1, sizeof(Employee));
    write(fd, &emp2, sizeof(Employee));
    printf("Initial records written.\n");

    // 3. Update a specific record (Update Bob to Charlie without rewriting Alice)
    Employee emp3 = {2, "Charlie"};
    // Move cursor to the start of the second record
    lseek(fd, sizeof(Employee), SEEK_SET); 
    write(fd, &emp3, sizeof(Employee));
    printf("Record 2 updated.\n");

    // 4. Retrieve a record efficiently (Fetch Alice, which is record 1)
    lseek(fd, 0, SEEK_SET); // Move back to the beginning
    read(fd, &read_emp, sizeof(Employee));
    printf("Retrieved Record: ID=%d, Name=%s\n", read_emp.id, read_emp.name);

    // Close the file
    close(fd);
    return 0;
}