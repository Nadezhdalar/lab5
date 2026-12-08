#include "FileValidator.h"
#include "SaveFormat.h"
#include <fstream>
#include <sstream>
#include <iomanip>

uint32_t FileValidator::calculateCRC32(const std::string& data) {
    uint32_t hash = 0;
    for (unsigned char byte : data) {
        hash = ((hash << 5) | (hash >> 27)) ^ static_cast<uint32_t>(byte);
    }
    return hash;
}

bool FileValidator::validateSignature(std::istream& in) {
    std::string line;
    if (!std::getline(in, line)) {
        return false;
    }
    if (!line.empty() && line.back() == '\r') {
        line.pop_back();
    }
    return line == SaveFormat::SIGNATURE;
}

bool FileValidator::validateVersion(std::istream& in) {
    std::string line;
    if (!std::getline(in, line)) {
        return false;
    }
    if (!line.empty() && line.back() == '\r') {
        line.pop_back();
    }
    try {
        size_t idx = 0;
        int ver = std::stoi(line, &idx);
        if (idx != line.size()) {
            return false;
        }
        return ver == SaveFormat::VERSION;
    } catch (...) {
        return false;
    }
}

bool FileValidator::validateChecksum(std::istream& in) {
    std::string checksumLine;
    if (!std::getline(in, checksumLine)) {
        return false;
    }
    if (!checksumLine.empty() && checksumLine.back() == '\r') {
        checksumLine.pop_back();
    }
    if (checksumLine.empty()) {
        return false;
    }

    uint32_t expectedCrc = 0;
    try {
        size_t idx = 0;
        expectedCrc = static_cast<uint32_t>(std::stoul(checksumLine, &idx, 16));
        if (idx != checksumLine.size()) {
            return false;
        }
    } catch (...) {
        return false;
    }

    std::ostringstream bodyStream;
    bodyStream << in.rdbuf();
    std::string body = bodyStream.str();

    return calculateCRC32(body) == expectedCrc;
}

bool FileValidator::validate(const std::string& filename) {
    std::ifstream file(filename, std::ios::binary);
    if (!file.is_open()) {
        return false;
    }
    if (!validateSignature(file)) {
        return false;
    }
    if (!validateVersion(file)) {
        return false;
    }
    if (!validateChecksum(file)) {
        return false;
    }
    return true;
}
