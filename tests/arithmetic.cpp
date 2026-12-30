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

    // Reusing the isolating Sturm sequence must give the same refined intervals
    // as a separate refinement, including multiplicities and root ordering.
    auto compare_refinement = [](const UniPoly& f) {
        auto roots = isolate_real_roots(f);
        auto seq = sturm_sequence(f);
        auto refined = f2f(f, 8);
        assert(roots.size() == refined.size());
        for (size_t i = 0; i < roots.size(); ++i) {
            auto want = f2e(f, seq, roots[i], 8);
            auto got = refined[i];
            assert(got.left == want.left && got.right == want.right);
            assert(got.multiplicity == want.multiplicity);
            assert(got.midpoint() == want.midpoint());
            if (i) assert(refined[i-1].right <= got.left);
        }
    };
    compare_refinement(p);
    compare_refinement(q);
    compare_refinement(UniPoly{1, -2, 1});
    compare_refinement(UniPoly{1, 0, 1});
    for (int b = -8; b <= 8; ++b) for (int c = -8; c <= 8; ++c) {
        UniPoly f{c, b, 1};
        int d = b * b - 4 * c;
        auto r = f2f(f, 8);
        assert(r.size() == (d < 0 ? 0u : d > 0 ? 2u : 1u));
        if (d == 0) assert(r[0].multiplicity == 2);
        compare_refinement(f);
    }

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

static void square_roots() {
    // Both square boundaries and a rounded floating seed of 2^64.
    auto check = [](U128 x) {
        auto y = integer_sqrt_floor(x);
        assert(U128(y) * y <= x);
        if (y != std::numeric_limits<U64>::max()) assert(U128(y + 1) * (y + 1) > x);
    };
    check(0);
    check(~U128(0));
    std::mt19937_64 rng(4781);
    for (int i = 0; i < 10000; ++i) {
        U128 r = rng();
        check(r * r);
        if (r) check(r * r - 1);
        check(r * r + 1);
        check((r << 64) | rng());
    }
    try { integer_sqrt_floor(Integer(-1)); assert(false); }
    catch (const std::domain_error&) {}
    for (int i = 0; i <= 63; ++i) {
        Integer r = Integer(1) << i;
        assert(integer_sqrt_floor(Integer(r * r)) == r);
        assert(integer_sqrt_floor(Integer(r * r - 1)) == r - 1);
        assert(integer_sqrt_floor(Integer(r * r + 1)) == r);
    }
#if GS_USE_CPP_INT
    Integer huge = (Integer(1) << 2048) + 137;
    assert(integer_sqrt_floor(Integer(huge * huge - 1)) == huge - 1);
    assert(integer_sqrt_floor(Integer(huge * huge)) == huge);
#else
    Integer top = (Integer(1) << 126) - 1 + (Integer(1) << 126);
    assert(integer_sqrt_floor(top) == Integer(13043817825332782212ULL));
#endif
}

static void interval_basis() {
#if GS_ENABLE_INTERVAL_CERTIFICATION
    using Q = QuadPoly<2>;
    Q x = Q::variable_poly(0), y = Q::variable_poly(1);
    std::vector<Q> dependent{x, x * Rational(2)};
    std::array<Real, 2> center{};
    std::array<Interval, 2> box{Interval(-1, 1), Interval(-1, 1)};
    assert(!f17<2>(dependent, {}, {}, center, 2));
    assert(f19<2>(dependent, {}, {}, box, 2).classification == T0::Unknown);
    dependent.push_back(x + y);
    auto verified = f17<2>(dependent, {}, {}, center, 2);
    assert(verified && (*verified)[0].contains(0) && (*verified)[1].contains(0));
    assert(f19<2>(dependent, {}, {}, box, 2).classification == T0::UniqueFeasibleRoot);
    assert(f19<2>(dependent, {}, {Q::constant_poly(-1)}, box, 2).classification == T0::Excluded);
#endif
}

static void constant_constraints() {
    using P = QuadPoly<2>;
    auto x = P::variable_poly(0);
    auto z = P::constant_poly(0), pos = P::constant_poly(1), neg = P::constant_poly(-1);
    assert(detail::constant_signs<2>({z,pos},{pos},2) == 1);
    assert(detail::constant_signs<2>({z},{z},2) == -1);
    assert(detail::constant_signs<2>({x,neg},{},2) == 0);
    assert(detail::constant_signs<2>({neg,x},{},2) == -1);
    assert(detail::constant_signs<2>({},{x,z},2) == 0);
#if GS_ENABLE_ELLIPSOID_QUADRATIC_OPTIMIZATION
    auto r = f37<2>(x,{pos},{z},x,2,true);
    assert(r && r->status==SolveStatus::Infeasible);
    assert(r->feasibility_certified && r->optimality_certified && !r->attained);
    assert(!f37<2>(x,{x,neg},{},x,2,true));
#endif
#if GS_ENABLE_ELLIPSOID_QUADRATIC_OPTIMIZATION && GS_ELLIPSOID_QUADRATIC_MAX_VARIABLES >= 2
    // (x-2)^2 + (y+1)^2 and objectives with the same center.
    P q;
    q.q(0,0)=q.q(1,1)=1;
    q.linear[0]=-4;
    q.linear[1]=2;
    q.constant=5;
    auto point=q*Rat(-1), disk=point+pos;
    auto exact=[](auto r,int dimension) {
        assert(r && r->status==SolveStatus::ExactRational);
        assert(r->value==7 && r->lower_bound==7 && r->upper_bound==7 && r->error_bound==0);
        assert(r->attained && r->feasibility_certified && r->optimality_certified);
        assert(r->candidate_count==1 && r->local_dimension==dimension);
    };
    for (bool minimize : {false,true}) {
        auto objective=q*Rat(minimize?1:-1)+P::constant_poly(7);
        exact(f37<2>(q,{},{},objective,2,minimize),0);
        exact(f38<2>({point},{},objective,2,minimize),0);
        auto empty=f38<2>({},{point},objective,2,minimize);
        assert(empty && empty->status==SolveStatus::Infeasible && !empty->attained);
        assert(empty->feasibility_certified && empty->optimality_certified);
        assert(empty->candidate_count==0 && empty->local_dimension==-1);
        exact(f38<2>({disk},{},objective,2,minimize),2);
        exact(f38<2>({},{disk},objective,2,minimize),2);
        auto open=f38<2>({},{disk},objective,2,!minimize);
        assert(open && open->status==SolveStatus::OptimumNotAttained && !open->attained);
        assert(open->feasibility_certified && open->optimality_certified);
        assert(open->value==(minimize?8:6));
    }
#endif
}

static void derived_rows() {
    // After fixing x=2, the free variables correspond to columns 1 and 2.
    using Q = QuadPoly<3>;
    Q y=Q::variable_poly(1), z=Q::variable_poly(2);
    Q square;
    square.q(1,1)=1;
    square.linear[1]=-6;
    square.constant=9;
    auto solve=[&](std::vector<Q> eqs) {
        return f28<3>({{1,0,0,2}},eqs,3);
    };
    auto check=[](const auto& r) {
        assert(!r.inconsistent && r.solution.free_count==0);
        assert(r.solution.constant[0]==2 && r.solution.constant[1]==3 && r.solution.constant[2]==4);
    };
    check(solve({square,y+z-Q::constant_poly(7)}));
    assert(solve({square,y}).inconsistent);
#if GS_ENABLE_QUADRATIC_CANCELLATION && GS_QUADRATIC_SEMIDEFINITE_COMBINATION_MAX > 0
    Q mixed;
    mixed.q(1,2)=1;
    mixed.constant=-12;
    check(solve({mixed,mixed+square}));
    check(solve({mixed,mixed+z-Q::constant_poly(4)}));
    assert(solve({mixed,mixed+Q::constant_poly(1)}).inconsistent);
#endif
}

int main() {
    derived_rows();
    constant_constraints();
    interval_basis();
    square_roots();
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
    auto low = Integer::from(std::numeric_limits<I128>::min());
    assert(low % -1 == 0);
    try {
        (void)(low / -1);
        assert(false);
    } catch (const IntegerOverflow&) {}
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
