// BerkeleyComplex.hpp — Complex & Split-Complex Transfinite Engine for BerkeleyNum
#pragma once

#include "BerkeleyNum.hpp"
#include <cmath>
#include <ostream>
#include <string>

namespace berkeley {

// Mode = -1: Standard Complex (a + bi, i^2 = -1)
// Mode = +1: Split-Complex / Hyperbolic (a + bj, j^2 = +1)
template <int Mode = -1>
struct BerkeleyComplex {
    static_assert(Mode == -1 || Mode == 1, "Mode must be -1 (Complex) or +1 (Split-Complex)");
    BerkeleyNum re{};
    BerkeleyNum im{};

    constexpr BerkeleyComplex() noexcept = default;
    constexpr BerkeleyComplex(const BerkeleyNum& r, const BerkeleyNum& i = BerkeleyNum::zero()) noexcept
        : re(r), im(i) {}
    constexpr BerkeleyComplex(long double r, long double i = 0.0L) noexcept
        : re(r), im(i) {}

    constexpr BerkeleyComplex conj() const noexcept { return {re, im.neg()}; }

    // Norm squared: |z|^2 = re^2 - Mode * im^2 (re^2 + im^2 for complex, re^2 - im^2 for split-complex)
    constexpr BerkeleyNum normSq() const noexcept {
        return (Mode == -1) ? (re * re + im * im) : (re * re - im * im);
    }

    constexpr BerkeleyNum abs() const noexcept {
        return normSq().abs().sqrt();
    }

    constexpr BerkeleyNum arg() const noexcept {
        if (re.isZero() && im.isZero()) return BerkeleyNum::zero();
        if (re.layer == 0 && im.layer == 0 && re.array.size() == 1 && im.array.size() == 1) {
            if constexpr (Mode == -1) {
                return BerkeleyNum(std::atan2(im.toLongDouble(), re.toLongDouble()));
            } else {
                return BerkeleyNum(std::atanh(std::clamp(im.toLongDouble() / re.toLongDouble(), -0.999999999999999L, 0.999999999999999L)));
            }
        }
        return BerkeleyNum::zero();
    }

    constexpr BerkeleyComplex operator+(const BerkeleyComplex& o) const noexcept { return {re + o.re, im + o.im}; }
    constexpr BerkeleyComplex operator-(const BerkeleyComplex& o) const noexcept { return {re - o.re, im - o.im}; }
    constexpr BerkeleyComplex operator-() const noexcept { return {re.neg(), im.neg()}; }

    constexpr BerkeleyComplex operator*(const BerkeleyComplex& o) const noexcept {
        BerkeleyNum ac = re * o.re;
        BerkeleyNum bd = im * o.im;
        BerkeleyNum realPart = (Mode == -1) ? (ac - bd) : (ac + bd);
        BerkeleyNum imagPart = re * o.im + im * o.re;
        return {realPart, imagPart};
    }

    constexpr BerkeleyComplex operator/(const BerkeleyComplex& o) const noexcept {
        BerkeleyNum denom = o.normSq();
        if (denom.isZero()) return {BerkeleyNum::nan(), BerkeleyNum::nan()};
        BerkeleyComplex num = (*this) * o.conj();
        return {num.re / denom, num.im / denom};
    }

    // Complex & Split-Complex Exponential: exp(a + b*u)
    constexpr BerkeleyComplex exp() const noexcept {
        BerkeleyNum ea = re.exp();
        long double b = (im.layer == 0 && im.array.size() == 1) ? im.toLongDouble() : 0.0L;
        if constexpr (Mode == -1) {
            return {ea * BerkeleyNum(std::cos(b)), ea * BerkeleyNum(std::sin(b))};
        } else {
            return {ea * BerkeleyNum(std::cosh(b)), ea * BerkeleyNum(std::sinh(b))};
        }
    }

    // Principal Complex Logarithm: ln(z) = ln|z| + i*arg(z)
    constexpr BerkeleyComplex ln() const noexcept {
        return {abs().ln(), arg()};
    }

    // Complex Power: z^w = exp(w * ln(z))
    constexpr BerkeleyComplex pow(const BerkeleyComplex& w) const noexcept {
        if (re.isZero() && im.isZero()) return {BerkeleyNum::zero(), BerkeleyNum::zero()};
        return (w * ln()).exp();
    }

    // Complex Tetration for integer height n >= 0: z ^^ n
    constexpr BerkeleyComplex tetrate(int64_t n) const noexcept {
        if (n <= 0) return {BerkeleyNum::one(), BerkeleyNum::zero()};
        BerkeleyComplex acc = *this;
        for (int64_t i = 1; i < n; ++i) {
            acc = pow(acc);
        }
        return acc;
    }

    // Euler-Maclaurin / Borwein Complex Riemann Zeta zeta(s) for Re(s) > 0, s != 1
    constexpr BerkeleyComplex zeta(int terms = 32) const noexcept {
        if (re == BerkeleyNum::one() && im.isZero()) return {BerkeleyNum::inf(), BerkeleyNum::zero()};
        // Alternating Dirichlet Eta: eta(s) = sum_{n=1}^N (-1)^(n-1) / n^s, zeta(s) = eta(s) / (1 - 2^(1-s))
        BerkeleyComplex sum(0.0L, 0.0L);
        for (int n = 1; n <= terms; ++n) {
            BerkeleyComplex term = BerkeleyComplex(static_cast<long double>(n), 0.0L).pow(-(*this));
            if (n % 2 == 1) sum = sum + term;
            else sum = sum - term;
        }
        BerkeleyComplex twoPow = BerkeleyComplex(2.0L, 0.0L).pow(BerkeleyComplex(1.0L, 0.0L) - (*this));
        BerkeleyComplex denom = BerkeleyComplex(1.0L, 0.0L) - twoPow;
        return sum / denom;
    }

    std::string toString(int precision = 4) const {
        char unit = (Mode == -1) ? 'i' : 'j';
        std::string sIm = im.abs().toString(precision);
        return re.toString(precision) + (im.sign < 0 ? " - " : " + ") + sIm + unit;
    }
};

using ComplexNum = BerkeleyComplex<-1>;
using SplitComplexNum = BerkeleyComplex<1>;

template <int Mode>
inline std::ostream& operator<<(std::ostream& os, const BerkeleyComplex<Mode>& z) {
    return os << z.toString();
}

} // namespace berkeley
