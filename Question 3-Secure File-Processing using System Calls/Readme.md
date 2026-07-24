Commands to Execute & Required Explanations:

Command: gcc file_utility.c -o file_utility

Explanation: I compiled the C file containing the low-level Linux system calls. The compilation was successful and generated the executable binary.

Command: ./file_utility

Explanation: I ran the executable, which securely created employees.dat. I observed terminal outputs confirming that the file was written to, updated, and that a specific record was successfully retrieved.


open(): Requests the kernel to provide access to a file, establishing a secure file descriptor. We used flags like O_CREAT and O_RDWR to initialize it.

write() & read(): These commands transfer raw bytes directly between the program's memory buffers and the file descriptor, bypassing standard library buffers for immediate processing.

lseek(): This repositions the read/write file offset (the cursor). By using fixed-size structs, lseek allows us to jump instantly to any specific record in the file without having to read the entire file into memory first, maximizing efficiency.

close(): Releases the file descriptor back to the kernel, ensuring all data is flushed and resources are freed.
