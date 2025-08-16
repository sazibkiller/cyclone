#ifndef UTIL_H
#define UTIL_H

#include <string>
#include <vector>
#include <cstdint>

// এখানে ফাংশনগুলোর নাম চূড়ান্ত করা হলো
std::vector<uint8_t> hex_to_bytes(const std::string& hex);
std::string u128_to_hex(unsigned __int128 n);
unsigned __int128 hex_to_128(const std::string& hex);

#endif // UTIL_H
