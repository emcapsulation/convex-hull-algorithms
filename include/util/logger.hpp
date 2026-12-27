#ifndef LOGGER_HPP
#define LOGGER_HPP

#include <array>
#include <fstream>
#include <optional>
#include <string>
#include <string_view>


using CsvInput = std::array<std::optional<double>, 3>;


inline constexpr std::string_view kLogConfirmed{ "CONFIRMED" };
inline constexpr std::string_view kLogConsidering{ "CONSIDERING" };
inline constexpr std::string_view kLogInput{ "INPUT" };
inline constexpr std::string_view kLogOutput{ "OUTPUT" };
inline constexpr std::string_view kLogSelected{ "SELECTED" };


class Logger {
private:
    std::ofstream logFile;

public:
    explicit Logger(const std::string& filename);

    Logger(const Logger&) = delete;
    Logger& operator=(const Logger&) = delete;

    void log(std::string_view event, const CsvInput& values);
};

#endif