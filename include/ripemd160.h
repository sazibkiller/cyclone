#ifndef RIPEMD160_H
#define RIPEMD160_H

#include <cstdint>
#include <cstdlib>

class CRIPEMD160 {
private:
    uint32_t s[5];
    unsigned char buf[64];
    uint64_t bytes;
    void process(const unsigned char* chunk);

public:
    CRIPEMD160();
    CRIPEMD160& Write(const unsigned char* data, size_t len);
    void Finalize(unsigned char hash[20]);
    CRIPEMD160& Reset();
};

#endif // RIPEMD160_H
