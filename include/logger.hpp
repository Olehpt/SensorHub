#pragma once

#include <string>
#include <fstream>

class Logger{
    std::string log_path, csv_path;
    std::ofstream log, csv;
public:
    Logger(const std::string& l, const std::string& c);
    ~Logger();
    void write_all(double temp, double prs, double light);
};