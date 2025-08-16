#include "ripemd160.h"
#include <cstring>

// Helper macros and constants for RIPEMD-160
#define F(x, y, z) ((x) ^ (y) ^ (z))
#define G(x, y, z) (((x) & (y)) | (~(x) & (z)))
#define H(x, y, z) (((x) | ~(y)) ^ (z))
#define I(x, y, z) (((x) & (z)) | ((y) & ~(z)))
#define J(x, y, z) ((x) ^ ((y) | ~(z)))

#define ROL(x, n) (((x) << (n)) | ((x) >> (32 - (n))))

#define FF(a, b, c, d, e, x, s) { (a) += F((b), (c), (d)) + (x); (a) = ROL((a), (s)) + (e); (c) = ROL((c), 10); }
#define GG(a, b, c, d, e, x, s) { (a) += G((b), (c), (d)) + (x) + 0x5a827999; (a) = ROL((a), (s)) + (e); (c) = ROL((c), 10); }
#define HH(a, b, c, d, e, x, s) { (a) += H((b), (c), (d)) + (x) + 0x6ed9eba1; (a) = ROL((a), (s)) + (e); (c) = ROL((c), 10); }
#define II(a, b, c, d, e, x, s) { (a) += I((b), (c), (d)) + (x) + 0x8f1bbcdc; (a) = ROL((a), (s)) + (e); (c) = ROL((c), 10); }
#define JJ(a, b, c, d, e, x, s) { (a) += J((b), (c), (d)) + (x) + 0xa953fd4e; (a) = ROL((a), (s)) + (e); (c) = ROL((c), 10); }

#define FFF(a, b, c, d, e, x, s) { (a) += F((b), (c), (d)) + (x); (a) = ROL((a), (s)) + (e); (c) = ROL((c), 10); }
#define GGG(a, b, c, d, e, x, s) { (a) += G((b), (c), (d)) + (x) + 0x7a6d76e9; (a) = ROL((a), (s)) + (e); (c) = ROL((c), 10); }
#define HHH(a, b, c, d, e, x, s) { (a) += H((b), (c), (d)) + (x) + 0x6d703ef3; (a) = ROL((a), (s)) + (e); (c) = ROL((c), 10); }
#define III(a, b, c, d, e, x, s) { (a) += I((b), (c), (d)) + (x) + 0x5c4dd124; (a) = ROL((a), (s)) + (e); (c) = ROL((c), 10); }
#define JJJ(a, b, c, d, e, x, s) { (a) += J((b), (c), (d)) + (x) + 0x50a28be6; (a) = ROL((a), (s)) + (e); (c) = ROL((c), 10); }

// CRIPEMD160 Class Member Functions Implementation
CRIPEMD160::CRIPEMD160() { Reset(); }

CRIPEMD160& CRIPEMD160::Reset() {
    s[0] = 0x67452301; s[1] = 0xefcdab89;
    s[2] = 0x98badcfe; s[3] = 0x10325476;
    s[4] = 0xc3d2e1f0; bytes = 0;
    return *this;
}

void CRIPEMD160::process(const unsigned char* chunk) {
    uint32_t x[16];
    for(int i=0; i<16; ++i) x[i] = chunk[4*i] | (chunk[4*i+1] << 8) | (chunk[4*i+2] << 16) | (chunk[4*i+3] << 24);
    uint32_t a=s[0], b=s[1], c=s[2], d=s[3], e=s[4];
    uint32_t aa=a, bb=b, cc=c, dd=d, ee=e;
    FF(a,b,c,d,e,x[ 0],11); FF(e,a,b,c,d,x[ 1],14); FF(d,e,a,b,c,x[ 2],15); FF(c,d,e,a,b,x[ 3],12);
    FF(b,c,d,e,a,x[ 4], 5); FF(a,b,c,d,e,x[ 5], 8); FF(e,a,b,c,d,x[ 6], 7); FF(d,e,a,b,c,x[ 7], 9);
    FF(c,d,e,a,b,x[ 8],11); FF(b,c,d,e,a,x[ 9],13); FF(a,b,c,d,e,x[10],14); FF(e,a,b,c,d,x[11],15);
    FF(d,e,a,b,c,x[12], 6); FF(c,d,e,a,b,x[13], 7); FF(b,c,d,e,a,x[14], 9); FF(a,b,c,d,e,x[15], 8);
    GG(e,a,b,c,d,x[ 7], 7); GG(d,e,a,b,c,x[ 4], 6); GG(c,d,e,a,b,x[13], 8); GG(b,c,d,e,a,x[ 1],13);
    GG(a,b,c,d,e,x[10],11); GG(e,a,b,c,d,x[ 6], 9); GG(d,e,a,b,c,x[15], 7); GG(c,d,e,a,b,x[ 9],15);
    GG(b,c,d,e,a,x[ 3],13); GG(a,b,c,d,e,x[12], 5); GG(e,a,b,c,d,x[ 0],12); GG(d,e,a,b,c,x[ 5], 9);
    GG(c,d,e,a,b,x[14], 7); GG(b,c,d,e,a,x[ 8],14); GG(a,b,c,d,e,x[ 2],14); GG(e,a,b,c,d,x[11],12);
    HH(d,e,a,b,c,x[ 3],11); HH(c,d,e,a,b,x[10],13); HH(b,c,d,e,a,x[14], 6); HH(a,b,c,d,e,x[ 4], 7);
    HH(e,a,b,c,d,x[ 9],14); HH(d,e,a,b,c,x[15], 9); HH(c,d,e,a,b,x[ 8],13); HH(b,c,d,e,a,x[ 1],15);
    HH(a,b,c,d,e,x[ 2],11); HH(e,a,b,c,d,x[ 0],13); HH(d,e,a,b,c,x[ 5], 6); HH(c,d,e,a,b,x[ 7], 8);
    HH(b,c,d,e,a,x[12], 5); HH(a,b,c,d,e,x[ 6], 7); HH(e,a,b,c,d,x[11],13); HH(d,e,a,b,c,x[13], 6);
    II(c,d,e,a,b,x[ 1],11); II(b,c,d,e,a,x[ 9],12); II(a,b,c,d,e,x[11],14); II(e,a,b,c,d,x[ 0],15);
    II(d,e,a,b,c,x[ 8],12); II(c,d,e,a,b,x[12], 9); II(b,c,d,e,a,x[ 4], 8); II(a,b,c,d,e,x[13], 9);
    II(e,a,b,c,d,x[ 3],14); II(d,e,a,b,c,x[ 7], 5); II(c,d,e,a,b,x[15], 6); II(b,c,d,e,a,x[ 5], 8);
    II(a,b,c,d,e,x[ 6], 6); II(e,a,b,c,d,x[14], 5); II(d,e,a,b,c,x[ 2],12); II(c,d,e,a,b,x[10],12);
    JJ(b,c,d,e,a,x[ 4], 9); JJ(a,b,c,d,e,x[ 0],14); JJ(e,a,b,c,d,x[ 5], 5); JJ(d,e,a,b,c,x[ 9],11);
    JJ(c,d,e,a,b,x[ 7], 6); JJ(b,c,d,e,a,x[12], 8); JJ(a,b,c,d,e,x[ 2],13); JJ(e,a,b,c,d,x[10],13);
    JJ(d,e,a,b,c,x[14], 9); JJ(c,d,e,a,b,x[ 6], 8); JJ(b,c,d,e,a,x[15], 5); JJ(a,b,c,d,e,x[13], 5);
    JJ(e,a,b,c,d,x[ 1],12); JJ(d,e,a,b,c,x[ 3],15); JJ(c,d,e,a,b,x[ 8],15); JJ(b,c,d,e,a,x[11],11);
    JJJ(aa,bb,cc,dd,ee,x[ 5], 8); JJJ(ee,aa,bb,cc,dd,x[14], 9); JJJ(dd,ee,aa,bb,cc,x[ 7], 9); JJJ(cc,dd,ee,aa,bb,x[ 0],11);
    JJJ(bb,cc,dd,ee,aa,x[ 9],13); JJJ(aa,bb,cc,dd,ee,x[ 2],15); JJJ(ee,aa,bb,cc,dd,x[11],15); JJJ(dd,ee,aa,bb,cc,x[ 4], 5);
    JJJ(cc,dd,ee,aa,bb,x[13], 7); JJJ(bb,cc,dd,ee,aa,x[ 6], 7); JJJ(aa,bb,cc,dd,ee,x[15], 8); JJJ(ee,aa,bb,cc,dd,x[ 8],11);
    JJJ(dd,ee,aa,bb,cc,x[ 1],14); JJJ(cc,dd,ee,aa,bb,x[10],14); JJJ(bb,cc,dd,ee,aa,x[ 3],12); JJJ(aa,bb,cc,dd,ee,x[12], 6);
    III(ee,aa,bb,cc,dd,x[ 6], 9); III(dd,ee,aa,bb,cc,x[11],13); III(cc,dd,ee,aa,bb,x[ 3],15); III(bb,cc,dd,ee,aa,x[ 7], 7);
    III(aa,bb,cc,dd,ee,x[ 0],12); III(ee,aa,bb,cc,dd,x[13], 8); III(dd,ee,aa,bb,cc,x[ 5], 9); III(cc,dd,ee,aa,bb,x[ 1],11);
    III(bb,cc,dd,ee,aa,x[ 9],14); III(aa,bb,cc,dd,ee,x[12], 5); III(ee,aa,bb,cc,dd,x[ 2],13); III(dd,ee,aa,bb,cc,x[14], 8);
    III(cc,dd,ee,aa,bb,x[ 4], 6); III(bb,cc,dd,ee,aa,x[15], 5); III(aa,bb,cc,dd,ee,x[ 8],15); III(ee,aa,bb,cc,dd,x[10],12);
    HHH(dd,ee,aa,bb,cc,x[15], 9); HHH(cc,dd,ee,aa,bb,x[ 5], 7); HHH(bb,cc,dd,ee,aa,x[ 1],15); HHH(aa,bb,cc,dd,ee,x[ 3],11);
    HHH(ee,aa,bb,cc,dd,x[ 7], 8); HHH(dd,ee,aa,bb,cc,x[14], 6); HHH(cc,dd,ee,aa,bb,x[ 6], 6); HHH(bb,cc,dd,ee,aa,x[ 9],14);
    HHH(aa,bb,cc,dd,ee,x[11],12); HHH(ee,aa,bb,cc,dd,x[ 8],13); HHH(dd,ee,aa,bb,cc,x[10],15); HHH(cc,dd,ee,aa,bb,x[ 0],14);
    HHH(bb,cc,dd,ee,aa,x[ 4], 7); HHH(aa,bb,cc,dd,ee,x[12], 5); HHH(ee,aa,bb,cc,dd,x[ 2],12); HHH(dd,ee,aa,bb,cc,x[13], 9);
    GGG(cc,dd,ee,aa,bb,x[ 8],12); GGG(bb,cc,dd,ee,aa,x[ 6], 9); GGG(aa,bb,cc,dd,ee,x[ 4], 6); GGG(ee,aa,bb,cc,dd,x[ 1],15);
    GGG(dd,ee,aa,bb,cc,x[ 3],14); GGG(cc,dd,ee,aa,bb,x[11],11); GGG(bb,cc,dd,ee,aa,x[15], 8); GGG(aa,bb,cc,dd,ee,x[ 0],13);
    GGG(ee,aa,bb,cc,dd,x[ 5], 6); GGG(dd,ee,aa,bb,cc,x[12], 9); GGG(cc,dd,ee,aa,bb,x[ 9],12); GGG(bb,cc,dd,ee,aa,x[ 2],13);
    GGG(aa,bb,cc,dd,ee,x[14], 5); GGG(ee,aa,bb,cc,dd,x[ 7], 5); GGG(dd,ee,aa,bb,cc,x[10],15); GGG(cc,dd,ee,aa,bb,x[13], 8);
    FFF(bb,cc,dd,ee,aa,x[12], 8); FFF(aa,bb,cc,dd,ee,x[15], 5); FFF(ee,aa,bb,cc,dd,x[10],12); FFF(dd,ee,aa,bb,cc,x[ 4], 9);
    FFF(cc,dd,ee,aa,bb,x[ 1],12); FFF(bb,cc,dd,ee,aa,x[ 5], 5); FFF(aa,bb,cc,dd,ee,x[ 9],15); FFF(ee,aa,bb,cc,dd,x[ 7], 6);
    FFF(dd,ee,aa,bb,cc,x[ 6], 8); FFF(cc,dd,ee,aa,bb,x[ 2],11); FFF(bb,cc,dd,ee,aa,x[13], 9); FFF(aa,bb,cc,dd,ee,x[ 8],12);
    FFF(ee,aa,bb,cc,dd,x[11],14); FFF(dd,ee,aa,bb,cc,x[ 0],14); FFF(cc,dd,ee,aa,bb,x[ 3],13); FFF(bb,cc,dd,ee,aa,x[14], 6);
    dd+=c+s[1]; s[1]=s[2]+d+ee; s[2]=s[3]+e+aa; s[3]=s[4]+a+bb; s[4]=s[0]+b+cc; s[0]=dd;
}

CRIPEMD160& CRIPEMD160::Write(const unsigned char* data, size_t len) {
    uint64_t new_len = bytes + len;
    size_t on_buf = bytes % 64;
    size_t to_copy = 64 - on_buf;
    if(to_copy > len) to_copy = len;

    if(on_buf) {
        memcpy(buf + on_buf, data, to_copy);
        data += to_copy;
        len -= to_copy;
    }

    if (on_buf + to_copy == 64) {
        process(buf);
    }

    while(len >= 64) {
        process(data);
        data += 64;
        len -= 64;
    }

    if(len) {
        memcpy(buf, data, len);
    }
    bytes = new_len;
    return *this;
}

void CRIPEMD160::Finalize(unsigned char hash[20]) {
    uint64_t n_bits = bytes * 8;
    size_t on_buf = bytes % 64;
    buf[on_buf++] = 0x80;

    if(on_buf > 56) {
        memset(buf + on_buf, 0, 64 - on_buf);
        process(buf);
        on_buf = 0;
    }

    memset(buf + on_buf, 0, 56 - on_buf);
    for(int i=0; i<8; ++i) buf[56+i] = (unsigned char)(n_bits >> (i*8));
    process(buf);
    
    for(int i=0; i<5; ++i) for(int j=0; j<4; ++j) hash[4*i+j] = (unsigned char)(s[i] >> (j*8));
}
