#include "../include/logger.hpp"
#include <exception>
#include <fstream>
#include <stdexcept>

Logger::Logger(const std::string& l, const std::string& c){
    log_path = l;
    csv_path = c;
    log = std::ofstream(l, std::ios::out | std::ios::app);
    csv = std::ofstream(c, std::ios::out | std::ios::trunc);
    if (!log.is_open()) throw std::runtime_error("Failed to open log file\n");
    if (!csv.is_open()) throw std::runtime_error("Failed to open measurements file\n");
}

Logger::~Logger(){
    log.close();
    csv.close();
}

void Logger::write_all(double temp, double prs, double light){
    csv.close();
    csv.open(csv_path, std::ios::out | std::ios::trunc);
    if(!csv.is_open()) throw std::runtime_error("Failed to open measurments file\n");
    csv << temp << "," << prs << "," << light;
    csv.flush();
    if(!csv) throw std::runtime_error("Failed to write csv\n");
}