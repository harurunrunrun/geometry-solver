#include "solver.hpp"
#include <climits>
#include <cassert>
#include <random>

using namespace gs;
using D=std::pair<bool,U128>;
using Points=Vec<PtI>;

// Independent reference with base 2^64 limbs.
static D squared(PtI a,PtI b){
    auto sq=[](I128 x){if(x<0)x=-x;return U128(x)*U128(x);};
    auto x=sq(I128(a.x)-b.x),y=sq(I128(a.y)-b.y);
    U128 lo=U128(U64(x))+U64(y);
    U128 hi=(x>>64)+(y>>64)+(lo>>64);
    return {bool(hi>>64),(hi<<64)|U64(lo)};
}

static D brute(const Points& p){
    D best{};
    for(size_t i=0;i<p.size();++i)for(size_t j=0;j<i;++j)for(size_t k=0;k<j;++k)
        best=std::max(best,std::min({squared(p[i],p[j]),squared(p[j],p[k]),squared(p[k],p[i])}));
    return best;
}

static void check(const Points& p){
    auto expected=brute(p);
    KdTree2D tree;
    tree.reset(p);
    assert(tree.bottleneck_distance2()==expected);
    auto [high,low]=expected;
    if(high||low>ULLONG_MAX){
        try{maximum_bottleneck_triangle_distance2(p);assert(false);}catch(const IntegerOverflow&){}
    }else assert(maximum_bottleneck_triangle_distance2(p)==low);
    Real radius=std::sqrt(std::ldexp(Real(high),128)+Real(low))/2;
    assert(maximum_equal_nonoverlapping_circle_radius(p)==radius);
    for(auto q:p){
        Vec<int> ids;
        for(size_t i=0;i<p.size();++i)
            if(p[i].x<=q.x&&p[i].y>=q.y)ids.push_back(i);
        assert(tree.range_search(LLONG_MIN,q.x,q.y,LLONG_MAX)==ids);
    }
    assert(tree.range_search(1,-1,0,1).empty());
    tree.reset({});
    assert(tree.bottleneck_distance2()==D{});
    assert(tree.range_search(-1,1,-1,1).empty());
}

int main(){
    constexpr I64 m=1LL<<32,l=LLONG_MIN,h=LLONG_MAX;
    check({});check({{1,1}});check({{l,h},{h,l}});
    check({{0,0},{0,0},{0,0}});
    check({{0,0},{m,0},{m,3}});
    check({{0,0},{m,0},{0,m}});
    check({{l,0},{h,0},{h,3}});
    check({{l,l},{h,h},{h,l},{l,h}});
    Points wide{{l,l},{h,l/2},{l/2,h}};
    assert(brute(wide).first);
    check(wide);
    assert(maximum_bottleneck_triangle_distance2({{0,0},{m,0},{m,3}})==9);
    assert(maximum_equal_nonoverlapping_circle_radius({{0,0},{m,0},{0,m}})==m/2);
    assert(maximum_bottleneck_triangle_distance2({{0,0},{2,0},{5,0},{10,0}})==25);

    for(int mask=0;mask<512;mask++){
        Points p;
        for(int j=0;j<9;j++)if(mask>>j&1)p.push_back({j%3,j/3});
        check(p);
    }
    std::mt19937_64 rng(12);
    I64 edge[]={l,l+1,-m,-1,0,1,m-1,m,h-1,h};
    for(int i=0;i<3000;i++){
        auto coord=[&]()->I64{
            if(i%3==0)return edge[rng()%10];
            if(i%3==1)return rng()%9;
            return I64(rng()>>1)*(rng()%2?1:-1);
        };
        Points p(rng()%17);
        for(auto& q:p)q={coord(),coord()};
        check(p);
    }
    for(int axis=0;axis<2;axis++)for(int i=0;i<500;i++){
        Points p(3+rng()%15);
        for(auto& q:p){
            I64 center=rng()%3?l:h-99;
            q={center+I64(rng()%100),I64(rng()%100)};
            if(axis)std::swap(q.x,q.y);
        }
        check(p);
    }
    // Both clusters fit into 100 x 100 grids. Their diagonals are attainable.
    Points clusters;
    for(int k:{0,100000})for(int i=0;i<10000;i++)clusters.push_back({k+i%100,i/100});
    assert(maximum_bottleneck_triangle_distance2(clusters)==19602);
    Points line;
    for(int i=0;i<=100000;i++)line.push_back({i,2*i});
    assert(maximum_bottleneck_triangle_distance2(line)==12500000000ULL);
}
