#include "solver.hpp"

#include <cassert>
#include <random>

using namespace gs;
using Points = std::vector<PointI>;

static bool same(PointI a, PointI b) {
    return a.x == b.x && a.y == b.y;
}

// Enumerate supporting lines independently of the monotone chain.
static void layers(const Points& p) {
    std::vector<int> depth(p.size());
    int k = 0;
    for (;;) {
        std::vector<int> ids;
        std::set<std::pair<I64,I64>> coords;
        for (size_t i = 0; i < p.size(); ++i) if (!depth[i]) {
            ids.push_back(i);
            coords.emplace(p[i].x, p[i].y);
        }
        if (coords.size() < 3) break;
        ++k;
        for (int i : ids) for (int j : ids) if (!same(p[i],p[j])) {
            if (std::all_of(ids.begin(), ids.end(), [&](int t) {
                return orient(p[i],p[j],p[t]) >= 0;
            })) {
                depth[i] = k;
                break;
            }
        }
    }
    assert(convex_layer_depths(p) == depth);
    assert(convex_layers_count(p) == k);
}

static void check(const Points& p) {
    // Sorted input always skips the interior filter.
    Points sorted = p;
    std::sort(sorted.begin(), sorted.end(), [](PointI a, PointI b) {
        return std::tie(a.x,a.y) < std::tie(b.x,b.y);
    });
    for (bool keep : {false,true}) {
        auto expected = convex_hull(sorted,keep);
        auto got = convex_hull(p,keep);
        assert(std::equal(got.begin(),got.end(),expected.begin(),expected.end(),same));
    }
}

int main() {
    for (int mask = 0; mask < 512; ++mask) {
        Points p;
        for (int i = 0; i < 9; ++i) if (mask >> i & 1) p.push_back({i%3,i/3});
        layers(p);
    }
    layers({{0,0},{0,0},{2,2},{1,1},{3,3},{1,1}});
    layers({{1,1},{1,1},{0,0},{0,0}});
    const I64 lo = Lim<I64>::min(), hi = Lim<I64>::max();
    Points box{{lo,lo},{hi,hi},{hi,lo},{lo,hi}};
    Points p = box;
    p.insert(p.end(), {{lo,0},{hi,0},{hi,hi},{1,1},{0,0},{0,0}});
    layers(p);
    p.resize(1024,{0,0});
    // Preserve all boundary points, including those after the sample.
    for (int i = 0; i < 1024; ++i) p.push_back({i,hi});
    check(p);
    auto v = nearest_site_direction_probabilities(p);
    for (size_t i = 0; i < p.size(); ++i)
        assert(std::abs(v[i] - (i<4 ? 0.25L : 0.L)) < 1e-15L);
    Points nested{{0,0},{0,0}};
    for (int r=1; r<=200; ++r)
        for (int x : {-r,r}) for (int y : {-r,r}) nested.push_back({x,y});
    auto d = convex_layer_depths(nested);
    assert(d[0]==0 && d[1]==0 && convex_layers_count(nested)==200);
    for (int i=2; i<int(d.size()); ++i) assert(d[i]==200-(i-2)/4);

    std::mt19937_64 rng(358);
    std::uniform_int_distribution<I64> wide(lo,hi);
    for (int t=0; t<2000; ++t) {
        Points q(rng()%21);
        for (auto& a:q) {
            if (t%3==0) a = {wide(rng),wide(rng)};
            else a = {int(rng()%6),int(rng()%6)};
        }
        layers(q);
    }
    for (int n : {255,256,257,1023,1024,1025,2048}) {
        for (int t=0; t<100; ++t) {
            Points q(n);
            for (auto& a:q) {
                if (t%4==0) a = {wide(rng),wide(rng)};
                if (t%4==1) a = {int(rng()%11),int(rng()%11)};
                if (t%4==2) a = {int(rng()%199),0};
                if (t%4==3) a = {int(rng()%5000),int(rng()%2000)};
            }
            if (t%4==3) for (auto& a:q) a.y += 500*a.x;
            check(q);
        }
    }
}
