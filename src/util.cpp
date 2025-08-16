#include "util.h"
#include <stdexcept>
#include <vector>

std::vector<uint8_t> hex_to_bytes(const std::string& hex) {
    std::vector<uint8_t> bytes;
    if (hex.length() % 2 != 0) throw std::invalid_argument("Hex string must have an even number of digits");
    for (unsigned int i = 0; i < hex.length(); i += 2) {
        bytes.push_back((uint8_t)strtol(hex.substr(i, 2).c_str(), nullptr, 16));
    }
    return bytes;
}

unsigned __int128 hex_to_128(const std::string& hex) {
    unsigned __int128 res = 0;
    for (char c : hex) {
        res <<= 4;
        if (c >= '0' && c <= '9') res |= c - '0';
        else if (c >= 'a' && c <= 'f') res |= c - 'a' + 10;
        else if (c >= 'A' && c <= 'F') res |= c - 'A' + 10;
    }
    return res;
}

std::string u128_to_hex(unsigned __int128 n) {
    if (n == 0) return "0";
    std::string hex_str;
    char hex_chars[] = "0123456789abcdef";
    unsigned __int128 temp = n;
    while (temp > 0) {
        hex_str = hex_chars[(int)(temp & 0xF)] + hex_str;
        temp >>= 4;
    }
    return hex_str;
}
