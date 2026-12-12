#include "solver.hpp"

#include <cassert>
#include <random>

using namespace gs;

static void roots() {
    // A repeated zero hits the first midpoint. The other roots are irrational.
    UniPoly x{0, 1}, q{-2, 0, 1};
    auto p = x * x * x * q * q;
    auto r = isolate_real_roots(p);
    assert(r.size() == 3);
    assert(r[0].multiplicity == 2 && r[1].multiplicity == 3 && r[2].multiplicity == 2);
    assert(r[1].left.sign() < 0 && r[1].right.sign() > 0);
    auto seq = sturm_sequence(p);
    for (auto interval : r) {
        assert(sturm_root_count(seq, interval.left, interval.right) == 1);
        assert(!p.evaluate(interval.left).is_zero() && !p.evaluate(interval.right).is_zero());
    }
    assert(r[0].right < r[1].left && r[1].right < r[2].left);
    assert(std::abs(r.front().midpoint() + std::sqrt(2.L)) < 1e-12L);
    assert(std::abs(r.back().midpoint() - std::sqrt(2.L)) < 1e-12L);
    assert(isolate_real_roots(UniPoly({1, 0, 1})).empty());
    assert(isolate_real_roots(UniPoly({5})).empty());

    // Large common denominators force the checked-integer path to reduce fractions.
    Rational a(1, Integer(1) << 70);
    UniPoly scaled{a, -a, a};
    assert(sturm_root_count(sturm_sequence(scaled), -1, 1) == 0);
    assert(poly_sign(scaled, Rational(2, 3)) == scaled.evaluate(Rational(2, 3)).sign());

    std::mt19937 rng(712);
    auto random_poly = [&]() {
        UniPoly f;
        for (int i = 0; i < 5; ++i) {
            int num = int(rng() % 17) - 8;
            f.at_mut(i) = Rational(num, 1 + rng() % 5);
        }
        f.trim();
        return f;
    };
    for (int i = 0; i < 300; ++i) {
        auto f = random_poly(), g = random_poly();
        if (g.is_zero()) continue;
        auto [quotient, remainder] = poly_divmod(f, g);
        assert(remainder.degree() < g.degree());
        assert((quotient * g + remainder - f).is_zero());
        Rational t(int(rng() % 17) - 8, 7);
        assert(poly_sign(f, t) == f.evaluate(t).sign());
    }
}

int main() {
    roots();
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
