// berkeley_c.cpp — C ABI Implementation for BerkeleyNum
#define BERKELEY_C_EXPORTS
#include "berkeley_c.h"
#include "BerkeleyNum.hpp"
#include <algorithm>
#include <cstring>

using berkeley::BerkeleyBatch;
using berkeley::BerkeleyNum;

struct BNumHandle { BerkeleyNum val; };
struct BBatchHandle { BerkeleyBatch batch; };

extern "C" {

BNUM_API BNumHandle* bnum_create_double(double val) { return new BNumHandle{BerkeleyNum(val)}; }
BNUM_API BNumHandle* bnum_from_string(const char* str) { return new BNumHandle{BerkeleyNum::fromString(str ? str : "0")}; }
BNUM_API BNumHandle* bnum_club_berkeley(int32_t idx, double height) { return new BNumHandle{BerkeleyNum::clubBerkeley(idx, height)}; }
BNUM_API void        bnum_destroy(BNumHandle* h) { delete h; }

BNUM_API BNumHandle* bnum_add(const BNumHandle* a, const BNumHandle* b) { return new BNumHandle{a->val + b->val}; }
BNUM_API BNumHandle* bnum_sub(const BNumHandle* a, const BNumHandle* b) { return new BNumHandle{a->val - b->val}; }
BNUM_API BNumHandle* bnum_mul(const BNumHandle* a, const BNumHandle* b) { return new BNumHandle{a->val * b->val}; }
BNUM_API BNumHandle* bnum_tetrate(const BNumHandle* base, const BNumHandle* height) { return new BNumHandle{base->val.tetrate(height->val)}; }
BNUM_API BNumHandle* bnum_arrow(const BNumHandle* base, const BNumHandle* arrows, const BNumHandle* other) { return new BNumHandle{base->val.arrow(arrows->val, other->val)}; }
BNUM_API BNumHandle* bnum_fgh(const BNumHandle* alpha, const BNumHandle* n) { return new BNumHandle{BerkeleyNum::fgh(alpha->val, n->val)}; }
BNUM_API BNumHandle* bnum_gamma(const BNumHandle* x) { return new BNumHandle{x->val.gamma()}; }
BNUM_API BNumHandle* bnum_zeta(const BNumHandle* s) { return new BNumHandle{s->val.zeta()}; }

BNUM_API int    bnum_cmp(const BNumHandle* a, const BNumHandle* b) { return a->val.cmp(b->val); }
BNUM_API double bnum_to_double(const BNumHandle* h) { return h->val.toDouble(); }

BNUM_API size_t bnum_to_string(const BNumHandle* h, int precision, char* out_buf, size_t buf_size) {
    std::string s = h->val.toString(precision);
    if (out_buf && buf_size > 0) {
        size_t copyLen = std::min(s.size(), buf_size - 1);
        std::memcpy(out_buf, s.data(), copyLen);
        out_buf[copyLen] = '\0';
    }
    return s.size();
}

BNUM_API BBatchHandle* bbatch_create(size_t n) { return new BBatchHandle{BerkeleyBatch(n)}; }
BNUM_API void          bbatch_destroy(BBatchHandle* b) { delete b; }
BNUM_API void          bbatch_fgh_parallel(BBatchHandle* b, double step, int64_t iterations, unsigned int threads) {
    b->batch.fghBoostBatchParallel(step, iterations, threads);
}

} // extern "C"
