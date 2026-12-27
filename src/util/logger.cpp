#include "util/logger.hpp"

#include <iostream>
#include <filesystem>
#include <stdexcept>
#include <string_view>

Logger::Logger(const std::string& filename) 
{
    const std::filesystem::path filepath{ filename };
    if (filepath.has_parent_path())
        std::filesystem::create_directories(filepath.parent_path());

    logFile.open(filename, std::ios::out);
    if (!logFile.is_open())
        throw std::runtime_error("Failed to open CSV log file: " + filename);

    logFile << "event,x,y,value\n";
}

void Logger::log(std::string_view event, const CsvInput& values) 
{
    logFile << event << ',';

    for (std::size_t i{}; i < values.size(); ++i)
    {
        if (values[i])
            logFile << *values[i];
        logFile << (i < values.size() - 1 ? ',' : '\n');
    }
}