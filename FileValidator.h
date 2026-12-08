#pragma once

#include <string>
#include <istream>
#include <cstdint>

class FileValidator {
public:
    static constexpr const char* EXPECTED_SIGNATURE = "SHOP_SAVE_V1";
    static constexpr int SUPPORTED_VERSION = 1;

    static bool validate(const std::string& filename);

    static bool validateSignature(std::istream& in);
    static bool validateVersion(std::istream& in);
    static bool validateChecksum(std::istream& in);

    static uint32_t calculateCRC32(const std::string& data);
};
