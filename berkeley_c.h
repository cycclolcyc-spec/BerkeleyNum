// berkeley_c.h — Zero-Overhead C ABI Wrapper for BerkeleyNum & BerkeleyBatch
#pragma once

#include <stddef.h>
#include <stdint.h>

#ifdef _WIN32
  #ifdef BERKELEY_C_EXPORTS
    #define BNUM_API __declspec(dllexport)
  #else
    #define BNUM_API __declspec(dllimport)
  #endif
#else
  #define BNUM_API __attribute__((visibility("default")))
#endif

#ifdef __cplusplus
extern "C" {
#endif

typedef struct BNumHandle BNumHandle;
typedef struct BBatchHandle BBatchHandle;

// Lifecycle & Parsing
BNUM_API BNumHandle* bnum_create_double(double val);
BNUM_API BNumHandle* bnum_from_string(const char* str);
BNUM_API BNumHandle* bnum_club_berkeley(int32_t idx, double height);
BNUM_API void        bnum_destroy(BNumHandle* h);

// Arithmetic & Transfinite Operations
BNUM_API BNumHandle* bnum_add(const BNumHandle* a, const BNumHandle* b);
BNUM_API BNumHandle* bnum_sub(const BNumHandle* a, const BNumHandle* b);
BNUM_API BNumHandle* bnum_mul(const BNumHandle* a, const BNumHandle* b);
BNUM_API BNumHandle* bnum_tetrate(const BNumHandle* base, const BNumHandle* height);
BNUM_API BNumHandle* bnum_arrow(const BNumHandle* base, const BNumHandle* arrows, const BNumHandle* other);
BNUM_API BNumHandle* bnum_fgh(const BNumHandle* alpha, const BNumHandle* n);
BNUM_API BNumHandle* bnum_gamma(const BNumHandle* x);
BNUM_API BNumHandle* bnum_zeta(const BNumHandle* s);

// Comparison & Formatting
BNUM_API int         bnum_cmp(const BNumHandle* a, const BNumHandle* b);
BNUM_API double      bnum_to_double(const BNumHandle* h);
BNUM_API size_t      bnum_to_string(const BNumHandle* h, int precision, char* out_buf, size_t buf_size);

// Multi-Core L1-Tiled SIMD Batch API
BNUM_API BBatchHandle* bbatch_create(size_t n);
BNUM_API void          bbatch_destroy(BBatchHandle* b);
BNUM_API void          bbatch_fgh_parallel(BBatchHandle* b, double step, int64_t iterations, unsigned int threads);

#ifdef __cplusplus
}
#endif
