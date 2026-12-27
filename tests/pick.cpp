#include "solver.hpp"
#include <cassert>
#include <climits>
#include <random>
using namespace gs;
using Ring=Vec<PtI>;

static Ring box(I64 x,I64 y,I64 X,I64 Y){
    return {{x,y},{X,y},{X,Y},{x,Y}};
}

template<class F>static void overflow(F run){
    try{run();assert(false);}catch(const std::overflow_error&){}
}

static I64 brute(const Ring& p,const Vec<Ring>& holes){
    I64 inside=0,boundary=0,remaining=0;
    for(int x=-9;x<=9;x++)for(int y=-9;y<=9;y++){
        PtI q{x,y};
        auto loc=point_in_polygon(p,q);
        boundary+=loc==PointLocation::Boundary;
        if(loc!=PointLocation::Inside)continue;
        ++inside;
        bool keep=true;
        for(const auto& h:holes)keep&=point_in_polygon(h,q)==PointLocation::Outside;
        remaining+=keep;
    }
    assert(lattice_polygon_boundary_points(p)==boundary);
    assert(lattice_polygon_interior_points(p)==inside);
    assert(lattice_polygon_interior_points_with_holes(p,holes)==remaining);
    return remaining;
}

int main(){
    constexpr I64 l=LLONG_MIN,h=LLONG_MAX;
    I128 w=I128(h)-l;
    auto thin=box(l,0,h,1);
    assert(polygon_area2_exact(thin)==2*w);
    assert(lattice_polygon_interior_points(thin)==0);
    overflow([&]{lattice_polygon_boundary_points(thin);});
    assert(lattice_polygon_interior_points(box(l,0,0,2))==h);
    overflow([&]{lattice_polygon_interior_points(box(l,0,1,2));});
    auto a=box(l,l,h,h),b=box(l+1,l+1,h-1,h-1);
    overflow([&]{polygon_area2_exact(a);});
    overflow([&]{lattice_polygon_interior_points(a);});
    assert(lattice_polygon_interior_points_with_holes(a,{b})==0);
    std::reverse(a.begin(),a.end());
    overflow([&]{polygon_area2_exact(a);});
    assert(lattice_polygon_interior_points_with_holes(a,{b})==0);
    auto quarter=box(l,l,0,0);
    overflow([&]{polygon_area2_exact(quarter);});
    std::reverse(quarter.begin(),quarter.end());
    assert(polygon_area2_exact(quarter)==Lim<I128>::min());
    assert(lattice_polygon_interior_points_with_holes(quarter,{box(l+1,l+1,-1,-1)})==0);

    // Intermediate sums cross the signed 128-bit limit and then cancel.
    Ring elbow{{l,l},{h,l},{h,h},{h-1,h},{h-1,l+1},{l,l+1}};
    for(int pass=0;pass<2;pass++){
        for(int i=0;i<6;i++){
            assert(polygon_area2_exact(elbow)==(pass?-1:1)*(4*w-2));
            assert(lattice_polygon_interior_points(elbow)==0);
            std::rotate(elbow.begin(),elbow.begin()+1,elbow.end());
        }
        std::reverse(elbow.begin(),elbow.end());
    }
    assert(lattice_polygon_interior_points_with_holes(box(0,0,6,6),{box(2,2,4,4)})==16);
    brute({{0,0},{8,0},{8,4},{4,4},{4,8},{0,8}},{{{1,1},{2,1},{1,2}},box(1,5,3,7)});
    brute({{0,-8},{8,0},{0,8},{-8,0},{0,-8}},{box(-1,-1,2,2)});

    std::mt19937 gen(2812);
    for(int i=0;i<1000;i++){
        Ring outer=box(-9,-9,9,9);
        Vec<Ring> holes;
        for(int j=0;j<i%4;j++){
            Ring points;
            for(int k=0;k<10;k++)points.push_back({-8+j*6+I64(gen()%5),I64(gen()%17)-8});
            Ring hole=convex_hull(points,false);
            if(hole.size()<3)continue;
            if(gen()%2)std::reverse(hole.begin(),hole.end());
            holes.push_back(hole);
        }
        if(gen()%2)std::reverse(outer.begin(),outer.end());
        I64 expected=brute(outer,holes);
        for(auto& q:outer){q.x+=h-9;q.y+=l+9;}
        for(auto& ring:holes)for(auto& q:ring){q.x+=h-9;q.y+=l+9;}
        assert(lattice_polygon_interior_points_with_holes(outer,holes)==expected);
    }
}
