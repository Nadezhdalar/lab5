#include "FileLogger.h"
#include "LogFormatters.h"
#include "LogEvent.h"
#include <stdexcept>

FileLogger::FileLogger(const std::string& filename, std::unique_ptr<ILogFormatter> formatter)
    : file_(filename, std::ios::app), formatter_(std::move(formatter)) {
    // Проверяем, удалось ли открыть файл (требование C++17 / RAII)
    if (!file_.is_open()) {
        throw std::runtime_error("Не удалось открыть файл для логирования: " + filename);
    }
    if (!formatter_) {
        formatter_ = std::make_unique<TextFormatter>();
    }
}

FileLogger::~FileLogger() {
    // Гарантированное закрытие файла при выходе из области видимости или исключении (RAII)
    if (file_.is_open()) {
        file_.close();
    }
}

void FileLogger::log(const LogEvent& event) {
    if (!file_.is_open()) {
        throw std::runtime_error("Попытка записи в закрытый файл логов");
    }
    if (formatter_) {
        file_ << formatter_->format(event) << std::endl;
        // Проверяем, не возникла ли ошибка при записи на диск
        if (file_.fail()) {
            throw std::runtime_error("Ошибка записи события в файл логов");
        }
    }
}

void FileLogger::setFormatter(std::unique_ptr<ILogFormatter> formatter) {
    if (formatter) {
        formatter_ = std::move(formatter);
    }
}
