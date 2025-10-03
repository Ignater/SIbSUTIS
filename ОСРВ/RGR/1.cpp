#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <time.h>
#include <sys/wait.h>
#include <sys/neutrino.h>
#include <sys/syspage.h>

#define ITERATIONS 1000

int main() {
	const char *filename = "example.txt";
    int pipefd[2]; 
    if (pipe(pipefd) == -1) {
        perror("pipe failed");
        exit(1);
    }

    pid_t pid = fork();
    if (pid == -1) {
        perror("fork failed");
        exit(1);
    }

    if (pid == 0) {
        for (int i = 0; i < ITERATIONS; i++) {
            char buffer[1];
            read(pipefd[0], buffer, 1); 
            write(pipefd[1], "x", 1); 
        }
        exit(0);
    } else {
        unsigned int start, end;
        char buffer[1];
        double total_time = 0;
        double total_time_buf = 0;
        
		int fd = open(filename, O_RDWR | O_CREAT, 0644);
	    if (fd == -1) {
	        perror("Failed to open file");
	        return 1;
	    }
	    char byte_to_write = 'A';
	    char byte_read;
	    char memory_buffer[1];
        for (int i = 0; i < ITERATIONS; i++) {
            start = ClockCycles ();
            write(pipefd[1], "x", 1);  
            read(pipefd[0], buffer, 1); 
            end = ClockCycles ();
            total_time += (end - start) / ((double)SYSPAGE_ENTRY(qtime)->cycles_per_sec);
            start = ClockCycles ();
            memory_buffer[0] = byte_to_write;  // "Запись" в массив
    		byte_read = memory_buffer[0]; 
            end = ClockCycles ();
            total_time_buf += (end - start) / ((double)SYSPAGE_ENTRY(qtime)->cycles_per_sec);
        }
        wait(NULL);
        printf("Average context switch time: %.2f microseconds\n",
               (total_time / (double)ITERATIONS) * 1000000);
        printf("Average time to write to buf: %.2f microseconds\n",
               (total_time_buf / (double)ITERATIONS) * 1000000);
        printf("Time difference: %.2f microseconds\n",
               ((total_time - total_time_buf) / (double)ITERATIONS) * 1000000);       
        
        close(fd);
    }

    return 0;
}
