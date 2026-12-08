#pragma once

#include <string>

namespace SaveFormat {
    constexpr const char* SIGNATURE = "SHOP_SAVE_V1";
    constexpr int VERSION = 1;
    constexpr const char* ENCODING = "UTF-8";
    constexpr const char* CHECKSUM_ALGORITHM = "CRC32";
}
