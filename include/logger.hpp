#pragma once

#include <string>
#include <fstream>
#include <filesystem>

class Logger{
    std::string log_path, csv_path;
    std::ofstream log, csv;
    void check_log_size();
public:
    Logger(const std::string& l, const std::string& c);
    ~Logger();
    void write_all(double temp, double prs, double light);
    
    void info(const std::string& message);
    void warning(const std::string& message);
    void error(const std::string& message);
    
    void write_log(const std::string& level,const std::string& message);
};