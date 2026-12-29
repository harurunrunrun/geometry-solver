#include "solver.hpp"
#include <cassert>
#include <climits>
#include <random>

using namespace gs;
using Points = std::vector<PointI>;
using Weights = std::vector<I64>;
using Segment = std::pair<PointI, PointI>;
using Weighted = std::vector<std::pair<PointI, I64>>;

bool same(PointI a, PointI b) { return a.x == b.x && a.y == b.y; }

template<class Exception, class F> void throws(F run) {
    try {
        run();
        assert(false);
    } catch (const Exception&) {}
}

// All incident weights count, including coincident and negative points.
I128 brute_weight(const Points& p, const Weights& w) {
    I128 best = 0;
    for (auto a : p) for (auto b : p) {
        I128 sum = 0;
        for (size_t i = 0; i < p.size(); ++i)
            if (same(a,b) ? same(p[i],a) : !orient(a,b,p[i])) sum += w[i];
        best = std::max(best,sum);
    }
    return best;
}

// Components under collinear overlap, independent of the line parametrization.
I64 brute_cover(const std::vector<Segment>& s) {
    std::vector<int> seen(s.size());
    I64 result = 0;
    for (size_t i = 0; i < s.size(); ++i) {
        if (seen[i] || same(s[i].first,s[i].second)) continue;
        ++result;
        seen[i] = 1;
        std::vector<size_t> q{i};
        while (!q.empty()) {
            auto [a,b] = s[q.back()];
            q.pop_back();
            for (size_t j = 0; j < s.size(); ++j) {
                auto [c,d] = s[j];
                if (!seen[j] && !same(c,d) && !orient(a,b,c) && !orient(a,b,d)
                    && segments_intersect(a,b,c,d)) {
                    seen[j] = 1;
                    q.push_back(j);
                }
            }
        }
    }
    return result;
}

void lines(std::mt19937& rng) {
    assert(maximum_weight_on_line({{0,0},{0,0},{1,0},{2,0}}, {9,-10,5,7}) == 11);
    assert(maximum_weight_on_line({{0,0},{0,0}}, {LLONG_MIN, LLONG_MIN}) == 0);
    throws<IntegerOverflow>([]{ maximum_weight_on_line({{0,0},{1,1}}, {LLONG_MAX,1}); });
    throws<std::invalid_argument>([]{ maximum_weight_on_line({{0,0}}, {}); });
    Points extremes{{LLONG_MIN,LLONG_MAX},{LLONG_MAX,LLONG_MIN},{-1,0},{1,-2},
                    {LLONG_MIN,LLONG_MIN},{LLONG_MAX,LLONG_MAX},{0,0},{1,1}};
    Weights weights{7,9,-2,3,-5,8,4,11};
    assert(maximum_weight_on_line(extremes,weights) == brute_weight(extremes,weights));
    auto draw = [&]{ return int(rng()%9)-4; };
    for (int t=0; t<2000; ++t) {
        Points p;
        Weights w;
        std::vector<Segment> segments;
        for (int n=rng()%18; n; --n) {
            auto point = [&]{
                return t%4 ? PointI{draw(),draw()} : extremes[rng()%extremes.size()];
            };
            auto a=point(), b=point();
            if (t%4==1) b.x=a.x;
            if (t%4==2) b.y=a.y;
            segments.push_back({a,b});
            p.push_back(a);
            w.push_back(draw());
        }
        assert(maximum_weight_on_line(p,w) == brute_weight(p,w));
        assert(minimum_collinear_segment_cover(segments) == brute_cover(segments));
    }
}

Real angle(PointI p) {
    // This oracle uses small coordinates. Equal rays must have identical inputs.
    auto g=std::gcd(p.x,p.y);
    if (!g) return 0;
    Real a=atan2l(p.y/g,p.x/g);
    return a<0 ? a+2*acosl(-1.L) : a;
}

void directions(std::mt19937& rng) {
    PolarDirectionCounterI d;
    assert(!d.kth_direction(1) && !d.total_weight());
    assert(same(normalize_direction({LLONG_MIN,0}),{-1,0}));
    assert(same(normalize_direction({LLONG_MIN,LLONG_MIN}),{-1,-1}));
    assert(same(normalize_direction({LLONG_MIN,LLONG_MAX}),{LLONG_MIN,LLONG_MAX}));
    Points extreme{{LLONG_MIN,LLONG_MIN},{LLONG_MAX,LLONG_MIN},{LLONG_MIN,LLONG_MAX},
                   {LLONG_MIN,0},{0,0},{-1,-1},{0,LLONG_MIN}};
    d.reset(extreme);
    assert(d.direction_weight({-2,-2}) == 2 && d.distinct_direction_count() == 5);
    sort_by_polar_angle(extreme);
    assert(same(extreme[0],{0,0}));
    assert(d.count_counterclockwise_inclusive({0,LLONG_MIN},{LLONG_MIN,0}) == 4);
    d.reset(Weighted{{{4,2},LLONG_MAX},{{0,0},1}});
    assert(same(*d.kth_direction(LLONG_MAX),{2,1}));
    throws<IntegerOverflow>([&]{ d.reset(Weighted{{{0,1},LLONG_MAX},{{0,1},1}}); });
    throws<std::invalid_argument>([&]{ d.reset(Weighted{{{0,0},-1}}); });
    assert(d.total_weight()==LLONG_MAX);
    auto draw = [&]{ return int(rng()%11)-5; };
    for (int t=0; t<500; ++t) {
        Weighted v;
        Points expanded;
        for (int n=rng()%30; n; --n) {
            PointI a{draw(),draw()};
            int w=rng()%5;
            v.push_back({a,w});
            if (a.x||a.y) expanded.insert(expanded.end(),w,a);
        }
        d.reset(v);
        std::sort(expanded.begin(),expanded.end(),[](auto a,auto b){return angle(a)<angle(b);});
        assert(d.total_weight()==I64(expanded.size()));
        assert(!d.kth_direction(0) && !d.kth_direction(-1) && !d.kth_direction(d.total_weight()+1));
        for (size_t k=0; k<expanded.size(); ++k) {
            auto q=d.kth_direction(k+1);
            assert(q && same(*q,normalize_direction(expanded[k])));
        }
        for (int j=0; j<30; ++j) {
            PointI a{draw(),draw()},b{draw(),draw()};
            if (j%4==0) b={a.x*2,a.y*2};
            I64 expected=0, exact=0;
            Real l=angle(a),r=angle(b);
            for (auto q:expanded) {
                Real x=angle(q);
                if ((a.x||a.y) && (b.x||b.y))
                    expected+= l<=r ? l<=x&&x<=r : l<=x||x<=r;
                exact+=(a.x||a.y)&&x==l;
            }
            assert(d.direction_weight(a)==exact);
            assert(d.count_counterclockwise_inclusive(a,b)==expected);
            assert(d.count_clockwise_inclusive(b,a)==expected);
        }
    }
}

// Split the direction circle wherever two dot products can exchange order.
void angle_queries(std::mt19937& rng) {
    const Real pi=acosl(-1.L);
    Points box{{LLONG_MIN,LLONG_MIN},{LLONG_MIN,LLONG_MAX},
               {LLONG_MAX,LLONG_MAX},{LLONG_MAX,LLONG_MIN},{0,0}};
    auto prob=nearest_site_direction_probabilities(box);
    for (int i=0;i<4;++i) assert(fabsl(prob[i]-0.25L)<1e-15L);
    assert(prob.back()==0);
    assert(maximum_angle_radians(Points{{0,0},{0,0},{1,0}})==0);
    assert(nearest_site_direction_probabilities({{1,2},{1,2}})==std::vector<Real>({1,0}));
    for (int t=0;t<500;++t) {
        Points p(rng()%12);
        for (auto& q:p) q={int(rng()%11)-5,int(rng()%11)-5};
        std::vector<Real> boundaries{0,2*pi}, expected(p.size());
        Real best=0;
        for (auto a:p) for (auto b:p) if (!same(a,b)) {
            boundaries.push_back(angle({b.y-a.y,a.x-b.x}));
            for (auto c:p) if (!same(a,c))
                best=std::max(best,angle_between({Real(b.x-a.x),Real(b.y-a.y)},
                                                {Real(c.x-a.x),Real(c.y-a.y)}));
        }
        assert(fabsl(best-maximum_angle_radians(p))<1e-14L);
        auto got=nearest_site_direction_probabilities(p);
        assert(got.size()==p.size());
        if (p.empty()) continue;
        std::sort(boundaries.begin(),boundaries.end());
        for (size_t i=1;i<boundaries.size();++i) {
            Real a=(boundaries[i]+boundaries[i-1])/2;
            auto dot_at=[&](PointI q){return cosl(a)*q.x+sinl(a)*q.y;};
            size_t k=0;
            for (size_t j=1;j<p.size();++j)
                if (dot_at(p[j])>dot_at(p[k])) k=j;
            expected[k]+=(boundaries[i]-boundaries[i-1])/(2*pi);
        }
        for (size_t i=0;i<p.size();++i) assert(fabsl(got[i]-expected[i])<1e-14L);
    }
}

void orientation() {
#if GS_USE_CPP_INT
    using T = boost::multiprecision::int256_t;
    std::mt19937_64 rng(823);
    std::uniform_int_distribution<I64> wide(LLONG_MIN,LLONG_MAX);
    const I64 limits[] = {LLONG_MIN,LLONG_MIN+1,-1,0,1,LLONG_MAX-1,LLONG_MAX};
    for (int i=0;i<50000;++i) {
        auto coord=[&]()->I64{
            if (i%3==0) return limits[rng()%7];
            I64 x=wide(rng);
            return i%3==1 ? x : x/2;
        };
        PointI a{coord(),coord()},b{coord(),coord()},c{coord(),coord()};
        T x=T(b.x)-a.x, y=T(b.y)-a.y, u=T(c.x)-a.x, v=T(c.y)-a.y;
        T det=x*v-y*u, dot=x*u+y*v;
        assert(orient(a,b,c)==(det>0)-(det<0));
        assert(f4b(f4a(I128(b.x)-a.x,I128(c.x)-a.x),f4a(I128(b.y)-a.y,I128(c.y)-a.y))
               ==(dot>0)-(dot<0));
    }
#endif
}

int main() {
    orientation();
    std::mt19937 rng(71544);
    lines(rng);
    directions(rng);
    angle_queries(rng);
}
