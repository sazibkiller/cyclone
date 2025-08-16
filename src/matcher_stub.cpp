#include "matcher.h"
#include "sha256.h"
#include "ripemd160.h"
#include <cstring>

Matcher::Matcher() {
    ctx = secp256k1_context_create(SECP256K1_CONTEXT_SIGN | SECP256K1_CONTEXT_VERIFY);
}

Matcher::~Matcher() {
    secp256k1_context_destroy(ctx);
}

bool Matcher::check_batch(const std::vector<unsigned __int128>& keys, const std::vector<uint8_t>& target, unsigned __int128& out_found_key) {
    uint8_t pkey[32];
    uint8_t serialized_pubkey[33];
    uint8_t sha256_hash[32];
    uint8_t hash160[20];
    
    // হ্যাশ অবজেক্টগুলো লুপের বাইরে নিয়ে আসা হয়েছে
    SHA256_CTX sha_ctx;
    CRIPEMD160 ripemd_ctx;
    
    secp256k1_pubkey pubkey;
    size_t len = 33;

    for (const auto& key : keys) {
        unsigned __int128 temp = key;
        for(int i = 31; i >= 0; --i) { pkey[i] = temp & 0xFF; temp >>= 8; }

        if (!secp256k1_ec_pubkey_create(ctx, &pubkey, pkey)) continue;

        secp256k1_ec_pubkey_serialize(ctx, serialized_pubkey, &len, &pubkey, SECP256K1_EC_COMPRESSED);

        sha256_init(&sha_ctx);
        sha256_update(&sha_ctx, serialized_pubkey, len);
        sha256_final(&sha_ctx, sha256_hash);

        ripemd_ctx.Reset();
        ripemd_ctx.Write(sha256_hash, 32).Finalize(hash160);

        if (memcmp(hash160, target.data(), 20) == 0) {
            out_found_key = key;
            return true;
        }
    }
    return false;
}
