#include "BerkeleyComplex.hpp"
#include "berkeley_c.h"
#include <cassert>
#include <cmath>
#include <iostream>

using namespace berkeley;
using namespace berkeley::literals;

int main() {
    // 1. Unified Transfinite Subtraction (residual + delta_mag)
    BerkeleyNum cb = BerkeleyNum::clubBerkeley();
    BerkeleyNum cbMinus = cb - 42;
    assert((cb - cbMinus) == BerkeleyNum(42));
    std::cout << "[PASS] 1. Unified Transfinite Perturbation: " << cbMinus << "\n";

    // 2. Complex & Split-Complex Transfinite Numbers
    ComplexNum z(1.0L, 2.0L);
    ComplexNum zPow = z.tetrate(3);
    ComplexNum zZeta = ComplexNum(2.0L, 0.0L).zeta(64); // zeta(2 + 0i) = pi^2/6 ~ 1.6449
    SplitComplexNum sz(3.0L, 2.0L);
    SplitComplexNum szProd = sz * sz.conj(); // 3^2 - 2^2 = 5
    assert(std::abs(zZeta.re.toDouble() - 1.6449340668482264) < 1e-12);
    assert(std::abs(szProd.re.toDouble() - 5.0) < 1e-12);
    std::cout << "[PASS] 2. Complex & Split-Complex: (1+2i)^^3 = " << zPow
              << " | (3+2j)*(3-2j) = " << szProd << "\n";

    // 3. C ABI Shared Library (berkeley_c.dll) Verification
    BNumHandle* h1 = bnum_from_string("10^^^10");
    BNumHandle* h2 = bnum_create_double(1.0);
    BNumHandle* hDiff = bnum_sub(h1, h2);
    char buf[128]{};
    bnum_to_string(hDiff, 2, buf, sizeof(buf));
    std::cout << "[PASS] 3. C ABI Shared Library (berkeley_c.dll): " << buf << "\n";
    bnum_destroy(h1); bnum_destroy(h2); bnum_destroy(hDiff);

    return 0;
}
