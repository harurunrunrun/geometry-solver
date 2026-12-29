#include "solver.hpp"
#include <cassert>
#include <climits>
#include <random>

using namespace gs;
using Points = std::vector<PointI>;

// Compare one square at a time so the sum cannot overflow.
static bool in_disk(PointI p, PointI o, I64 r) {
    if (r < 0) return false;
    auto square = [](I128 d) { return U128(d) * U128(d); };
    U128 x = square(I128(p.x) - o.x), y = square(I128(p.y) - o.y), rr = square(r);
    return x <= rr && y <= rr - x;
}

int main() {
    KdTree2D tree;
    Points p;
    auto check = [&](I64 a, I64 b, I64 c, I64 d, I64 r) {
        std::vector<int> ids;
        int inside = 0;
        for (int i = 0; i < int(p.size()); ++i) {
            auto [x, y] = p[i];
            if (a <= x && x <= b && c <= y && y <= d) ids.push_back(i);
            inside += in_disk(p[i], {a, c}, r);
        }
        assert(tree.range_search(a, b, c, d) == ids);
        assert(tree.range_count(a, b, c, d) == int(ids.size()));
        assert(tree.count_in_disk({a, c}, r) == inside);
    };
    check(0, 0, 0, 0, 0);
    p = {{LLONG_MIN, LLONG_MIN}, {LLONG_MIN, 0}, {LLONG_MAX, LLONG_MAX},
         {0, LLONG_MAX}, {LLONG_MAX, 0}, {3, 4}, {3, 4}, {0, 0}, {0, 0}};
    tree.reset(p);
    check(LLONG_MIN, LLONG_MAX, LLONG_MIN, LLONG_MAX, LLONG_MAX);
    check(LLONG_MAX, LLONG_MIN, 0, 5, LLONG_MAX);
    check(0, 3, 0, 4, LLONG_MAX);
    check(0, 3, 0, 4, 5);
    check(0, 0, 0, 0, 0);
    std::mt19937 rng(771);
    auto draw = [&] { return int(rng() % 101) - 50; };
    for (int k = 1; k <= 100; ++k) {
        p.resize(7 * k);
        for (auto& q : p) q = {draw(), draw()};
        tree.reset(p);
        for (int i = 0; i < 100; ++i) check(draw(), draw(), draw(), draw(), 45 + draw());
    }
    p.assign(200000, {3, 4});
    tree.reset(p);
    check(0, 3, 0, 4, 5);
    check(3, 3, 4, 4, 0);
    tree.reset({});
    p.clear();
    check(-1, 1, -1, 1, -1);
}
