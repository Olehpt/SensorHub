#include "../include/filedescriptor.hpp"
#include <fcntl.h>
#include <stdexcept>

FD::FD(const char* path){
    fd = open(path, O_RDWR);
    if (fd == -1) throw std::runtime_error("Failde to initialize FD\n");
}

FD::~FD(){
    close(fd);
}

int FD::get(){
    return fd;
}