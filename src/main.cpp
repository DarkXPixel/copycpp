#include <cerrno>
#include <cstring>
#include <iostream>
#include <print>
#include <unistd.h>
#include <stdio.h>
#include <fcntl.h>

int main(int argc, char** argv) {
    for(int i = 0; i < argc; ++i) {
        std::cout << *(argv + i) << "\n";
    }

    if (argc != 3) {
        std::print("Must be 2 params. Now: {}", argc - 1);
        return 1;
    }

    //read();
    int read_fd = open(argv[1], O_RDONLY);
    if(read_fd == -1) {
        std::print(stderr, "Error open file {}: {}", argv[1], std::strerror(errno));
        return 1;
    }

    int write_fd = open(argv[2], O_WRONLY | O_CREAT | O_TRUNC, S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH);
    if(write_fd == -1) {
        close(read_fd);
         std::print(stderr, "Error open file {}: {}", argv[2], std::strerror(errno));
        return 1;
    }


    char buf[4096];
    bool success = true;
    for(;;) {
        auto read_bytes = read(read_fd, buf, sizeof(buf));
        if(read_bytes < 0) {
            std::print(stderr, "Error read: {}", std::strerror(errno));
            break;
        }
        if(read_bytes == 0) {
            break;
        }

        ssize_t total_writen = 0;
        while (total_writen < read_bytes) {
            auto write_bytes = write(write_fd, buf, read_bytes);
            if(write_bytes < 0) {
                std::print(stderr, "Write error: {}", std::strerror(errno));
                success = false;
                break;
            }
            total_writen += write_bytes;
        }
        
        if(!success) {
            break;
        }
    }


    close(read_fd);
    close(write_fd);
    return success ? 0 : 1;
}