#include "solver.hpp"

#include <cassert>
#include <random>

using namespace gs;

int main() {
    std::mt19937 rng(1368);
    auto fraction = [&]() { return Rational(int(rng() % 31) - 15, 1 + rng() % 12); };
    for (int i = 0; i < 10000; ++i) {
        Rational a = fraction(), b = fraction();
        assert(a + b == Rational(a.num * b.den + b.num * a.den, a.den * b.den));
        assert(a - b == Rational(a.num * b.den - b.num * a.den, a.den * b.den));
        assert(a * b == Rational(a.num * b.num, a.den * b.den));
        if (!b.is_zero()) assert(a / b == Rational(a.num * b.den, a.den * b.num));
    }
    try {
        (void)(Rational(0) / Rational(0));
        assert(false);
    } catch (const std::domain_error&) {}
#if GS_USE_CPP_INT
    Integer h = Integer(1) << 300;
    assert(Rational(1, h * 3) + Rational(1, h * 6) == Rational(1, h * 2));
#else
    try {
        auto big = Rational(Integer(1) << 126, 1);
        (void)(big + big);
        assert(false);
    } catch (const IntegerOverflow&) {}
#endif
    for (int test = 0; test < 500; ++test) {
        AffineExpr<8> a, b;
        std::array<Rational, 8> x{};
        Rational v = a.constant = fraction(), w = b.constant = fraction();
        for (int i = 0; i < 8; ++i) {
            if (test % 3 == 0 || rng() % 5 == 0) a.coefficient[i] = fraction();
            if (test % 2 == 0 || rng() % 5 == 0) b.coefficient[i] = fraction();
            x[i] = fraction();
            v += a.coefficient[i] * x[i];
            w += b.coefficient[i] * x[i];
        }
        auto c = affine_product(a, b), d = affine_product(b, b);
        assert(c.evaluate_exact(x) == v * w);
        assert((c + d).evaluate_exact(x) == v * w + w * w);
        assert((c - d).evaluate_exact(x) == v * w - w * w);
        assert((c * Rational(7, 3)).evaluate_exact(x) == v * w * Rational(7, 3));
    }
}
