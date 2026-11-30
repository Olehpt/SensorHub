#include "../include/logger.hpp"
#include <fstream>
#include <stdexcept>
#include <chrono>
#include <ctime>
#include <iomanip>


Logger::Logger(const std::string& l, const std::string& c){
    log_path = l;
    csv_path = c;
    log = std::ofstream(l, std::ios::out | std::ios::app);
    csv = std::ofstream(c, std::ios::out | std::ios::trunc);
    if (!log.is_open()) throw std::runtime_error("Failed to open log file\n");
    if (!csv.is_open()) throw std::runtime_error("Failed to open measurements file\n");
    //
    check_log_size(); //TODO? (Overwrites log file if max size reached)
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

void Logger::write_log(const std::string& level, const std::string& message) {
    auto now = std::chrono::system_clock::now();
    auto time = std::chrono::system_clock::to_time_t(now);

    std::tm timestamp{};
    localtime_r(&time, &timestamp);

    log << "[" << std::put_time(&timestamp, "%Y-%m-%d %H:%M:%S")
        << "] [" << level << "] "
        << message << '\n';

    log.flush();
}

void Logger::info(const std::string& message) {
    write_log("INFO", message);
}

void Logger::warning(const std::string& message) {
    write_log("WARNING", message);
}

void Logger::error(const std::string& message) {
    write_log("ERROR", message);
}

void Logger::check_log_size() {
    constexpr int MAX_LOG_SIZE = 1024 * 1024; // 1 MB

    if (!std::filesystem::exists(log_path)) return;

    auto size = std::filesystem::file_size(log_path);
    if (size > MAX_LOG_SIZE) {
        std::ofstream clear_file(
            log_path,
            std::ios::out | std::ios::trunc
        );

        if (!clear_file.is_open()) throw std::runtime_error("Failed to clear log file");

        clear_file << "[INFO] Log file was cleared: size limit exceeded\n";

        if (!clear_file) throw std::runtime_error("Failed to write cleanup message");
    }
}