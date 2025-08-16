#ifndef MATCHER_H
#define MATCHER_H

#include <vector>
#include <cstdint>
#include "secp256k1.h"
#include "util.h"

class Matcher {
public:
    Matcher();
    ~Matcher();
    // ফাংশনটি এখন একটি কী-এর পরিবর্তে কী-এর একটি ব্যাচ নেবে
    bool check_batch(const std::vector<unsigned __int128>& keys, const std::vector<uint8_t>& target, unsigned __int128& out_found_key);

private:
    secp256k1_context* ctx;
};

#endif // MATCHER_H
