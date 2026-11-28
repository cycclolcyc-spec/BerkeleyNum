[![CMake Build & Test](https://github.com)](https://github.com)

# BerkeleyNum — 80-Bit Extended-Precision 5D Large Cardinal & Transfinite Math Library (C++23)

`BerkeleyNum` is a zero-allocation, trivially copyable C++23 header-only library capable of representing numbers from $10^{-4932}$ all the way through Knuth up-arrows, Ordinal Collapsing Functions (OCFs), and the large cardinal hierarchy up to **Reinhardt**, **Berkeley**, and **Club Berkeley Cardinals**.

## 1. Proof-Theoretic & Large Cardinal Hierarchy (`cardinal_tier` 0–5)

| Tier | Sub-Index (`refl_tier`) | Mathematical Landmark | Constructor / Literal |
| :--- | :--- | :--- | :--- |
| **0** | `0` | Up-Arrows (up to $10^{18}$), Conway Chains (`10->10->10->10`), BEAF, $\varepsilon_0$, $\varphi(\alpha,\beta)$, $\Gamma_0$, SVO, LVO, BHO, BO, EBO | `"10->10->10->10"_bnum`, `"eps0"_bnum`, `"gamma0"_bnum`, `"lvo"_bnum` |
| **0** | `1` | Weakly Mahlo & Hyper-Mahlo $\Psi(M_m^d)$ | `BerkeleyNum::mahlo()`, `hyperMahlo(m)` |
| **0** | `2–3` | $\Pi_n$-Reflecting & $\Sigma_1$-Stable Ordinals | `BerkeleyNum::piRefl(n)`, `sigmaStable(r)` |
| **1** | `0` | Rathjen's Weakly Compact OCF $\Psi(\mathbb{K})$ | `BerkeleyNum::weaklyCompact()` |
| **2** | `m` | $\Pi^m_n$-Indescribable Cardinals | `BerkeleyNum::indescribable(m, n)` |
| **3** | `0–4` | Subtle, Ineffable, **Woodin**, **Supercompact**, **Extendible**, **Vopěnka** | `woodin()`, `supercompact()`, `vopenka()` |
| **4** | `0–4` | Rank-into-Rank ($I_3, I_2, I_1, I_0$) & Wholeness Axiom ($\text{WA}$) | `rankIntoRank(0)`, `wholenessAxiom()` |
| **5** | `0–3` | **Reinhardt**, **Super-Reinhardt**, **Berkeley**, **Club Berkeley** | `reinhardt()`, `berkeley()`, `clubBerkeley()` |

## 2. Precision Architecture
* **Primary Storage**: 32-byte cache-aligned 5D `Entry` with 80-bit extended precision `long double` (~19 decimal digits).
* **38-Digit Residual Offset**: Knuth's error-free `TwoSum` and FMA `TwoProd` preserve sub-ULP rounding errors across addition, multiplication, and scientific-tier exponents (`(10^100 + 10^82) - 10^100 == 10^82`).
* **Transfinite Perturbation Tracking**: Preserves lower-order offsets across infinite and large-cardinal tiers (`(10^^^10 - 1) < 10^^^10` and `ClubBerkeley - (ClubBerkeley - 42) == 42`).

## 3. Analytic, Complex & Multi-Core SIMD Features
* **Special Functions**: 80-bit Lanczos + Stirling `gamma()` / `factorial()`, Halley `lambertW()`, `superRoot(n)`, Borwein-accelerated `zeta(s)`, `beta(a, b)`, `binomial(n, k)`, `erf(x)`, and `ackermann(m, n)`.
* **Complex & Split-Complex (`BerkeleyComplex.hpp`)**: `ComplexNum` ($i^2 = -1$) and `SplitComplexNum` ($j^2 = +1$) supporting `exp`, `ln`, `pow`, `tetrate`, and complex `zeta(s)`.
* **Multi-Core L1-Tiled SIMD (`BerkeleyBatch`)**: Structure-of-Arrays (SoA) batch engine with 32 KB L1 cache tiling + OpenMP / `std::jthread` scaling to **5–6+ Billion ops/sec**.
* **C ABI (`berkeley_c.h`)**: Exports `berkeley_c.dll` / `libberkeley_c.so` for Python (`ctypes`), C#, and Rust.

## 4. CMake Build (Windows 11 PowerShell)
```powershell
cmake -B build -G "MinGW Makefiles" -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
.\build\test_release.exe
```




