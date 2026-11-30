#pragma once

#include <unistd.h>
#include <fcntl.h>

class FD{
    int fd;
public:
    FD(const char* path);
    ~FD();
    int get();
};