#include "solver.hpp"

#include <cassert>
#include <random>

using namespace gs;
using Boxes = std::vector<BoundingBoxR>;

// A closed intersection contains a grid vertex. An open one contains a cell.
static void check(Boxes b, Real offset=0) {
    int points[10][10]{}, cells[10][10]{};
    int closed=0, open=0;
    for (auto& a:b) {
        if (a.empty) continue;
        for (int i=a.min_x;i<=a.max_x;++i)
            for (int j=a.min_y;j<=a.max_y;++j) {
                closed=std::max(closed,++points[i][j]);
                if (i<a.max_x && j<a.max_y)
                    open=std::max(open,++cells[i][j]);
            }
        a.min_x=offset+a.min_x/2;
        a.max_x=offset+a.max_x/2;
        a.min_y=a.min_y/4-offset;
        a.max_y=a.max_y/4-offset;
    }
    Real area=0, perimeter=0;
    for (int i=1;i<=7;++i)
        for (int j=1;j<=7;++j) if (cells[i][j]) {
            area+=0.125L;
            perimeter+=0.25L*(!cells[i-1][j]+!cells[i+1][j])
                      +0.5L*(!cells[i][j-1]+!cells[i][j+1]);
        }
    assert(maximum_rectangle_overlap(b)==closed);
    assert(maximum_rectangle_interior_overlap(b)==open);
    auto m=axis_aligned_rectangle_union_measure(b);
    assert(m.area==area && m.perimeter==perimeter);
    assert(axis_aligned_rectangle_union_area(b)==area);
    assert(axis_aligned_rectangle_union_perimeter(b)==perimeter);
}

int main() {
    check({});
    check({{}, {5,5,2,2,false}, {1,2,3,4,true}});
    check({{2,2,2,2,false},{2,1,2,6,false},{1,2,8,2,false}});
    check({{1,1,4,4,false},{4,4,8,8,false},{4,1,8,4,false},{1,4,4,8,false}});
    check({{1,1,2,8,false},{2,1,7,2,false},{2,7,7,8,false},{7,1,8,8,false}});
    Boxes all;
    for (int x=1;x<=3;++x) for (int y=1;y<=3;++y)
        for (int r=x;r<=3;++r) for (int t=y;t<=3;++t)
            all.push_back({Real(x),Real(y),Real(r),Real(t),false});
    for (auto a:all) for (auto b:all) check({a,b});
    std::mt19937 rng(7123);
    auto coord=[&]{return Real(1+rng()%8);};
    for (int i=0;i<4000;++i) {
        Boxes b;
        for (int k=0;k<i%32;++k) {
            BoundingBoxR a;
            a.add(PointR{coord(),coord()});
            a.add(PointR{coord(),coord()});
            b.push_back(a);
        }
        check(b);
        std::reverse(b.begin(),b.end());
        check(b,0x1p48L);
    }
    Boxes p(100000,{0,0,1,1,false});
    assert(maximum_rectangle_overlap(p)==100000);
    assert(maximum_rectangle_interior_overlap(p)==100000);
    for (int i=0;i<100000;++i) p[i]={Real(i),Real(i),Real(i+1),Real(i+1),false};
    assert(maximum_rectangle_overlap(p)==2);
    assert(maximum_rectangle_interior_overlap(p)==1);
    auto m=axis_aligned_rectangle_union_measure(p);
    assert(m.area==100000 && m.perimeter==400000);
}
