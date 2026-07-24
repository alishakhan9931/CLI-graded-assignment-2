Commands to Execute & Required Explanations:

Command: gcc server_monitor.c -o server_monitor

Explanation: I compiled the C program using the GNU C Compiler. The compiler produced an executable file named server_monitor without any syntax errors.

Command: ./server_monitor

Explanation: I executed the compiled program. I observed the parent process print its monitoring status, wait 3 seconds, and then successfully terminate the simulated unresponsive child process using a signal.


Explanation of Concepts :

Process Creation: The fork() system call creates an exact duplicate of the calling process. The parent receives the child's PID, while the child receives 0, allowing us to split the execution logic.

Waiting & Preventing Zombies: When a child process finishes, it becomes a "zombie" until the parent acknowledges its termination. The waitpid() function forces the parent to read the child's exit status, removing the child's entry from the process table and preventing a zombie state.

Signal Handling: The kill() system call is used to send signals between processes. In this scenario, sending SIGKILL (signal 9) forces the operating system to immediately terminate the unresponsive child process.