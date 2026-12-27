#include "solver.hpp"
#include <cassert>
#include <climits>
#include <random>
using namespace gs;
using Points=Vec<PtI>;

// A direct half-plane test on a counterclockwise, nondegenerate convex boundary.
static Loc reference(const Points& p,PtI q){
    bool touch=false;
    PtI a=p.back();
    for(auto b:p){
        if(a.x!=b.x||a.y!=b.y){
            int z=orient(a,b,q);
            if(z<0)return Loc::Outside;
            touch|=!z;
        }
        a=b;
    }
    return touch?Loc::Boundary:Loc::Inside;
}

static bool translated(const Points& p,const Points& t,PtI q){
    for(auto a:t){
        I128 x=I128(q.x)-a.x,y=I128(q.y)-a.y;
        if(x<LLONG_MIN||x>LLONG_MAX||y<LLONG_MIN||y>LLONG_MAX)return false;
        if(reference(p,{I64(x),I64(y)})==Loc::Outside)return false;
    }
    return !t.empty();
}

static void check(const Points& p,const Points& t,const Points& queries){
    TranslatedConvexIntersectionI test(p,t);
    assert(test.edge_count()==(t.empty()?0:p.size()));
    Points rev(p.rbegin(),p.rend());
    TranslatedConvexIntersectionI back(rev,t);
    for(auto q:queries){
        auto loc=reference(p,q);
        assert(point_in_polygon(p,q)==loc);
        assert(point_in_polygon(rev,q)==loc);
        assert(point_in_convex_polygon(p,q)==loc);
        auto expected=translated(p,t,q);
        assert(test.contains(q)==expected);
        assert(back.contains(q)==expected);
    }
    test.reset(p,{});
    assert(!test.contains({0,0})&&!test.edge_count());
    test.reset({},t);
    assert(!test.contains({0,0})&&!test.edge_count());
}

int main(){
    constexpr I64 l=LLONG_MIN,h=LLONG_MAX;
    Points weak{{0,0},{1,0},{4,0},{4,3},{0,3},{0,1}},qs;
    for(int i=-1;i<=5;i++)for(int j=-1;j<=5;j++)qs.push_back({i,j});
    for(size_t i=0;i<weak.size();i++){
        check(weak,{{1,0},{0,1}},qs);
        Points repeated;
        for(auto p:weak)repeated.insert(repeated.end(),3,p);
        repeated.push_back(weak.front());
        check(repeated,{{0,0}},qs);
        std::rotate(weak.begin(),weak.begin()+1,weak.end());
    }
    Points concave{{l,0},{h,0},{h,3},{0,3},{0,1},{l,1}};
    assert(point_in_polygon(concave,{-1,2})==Loc::Outside);
    assert(point_in_polygon(concave,{1,2})==Loc::Inside);
    assert(point_in_polygon(concave,{-1,1})==Loc::Boundary);
    assert(point_in_polygon(Points{},PtI{})==Loc::Outside);
    for(I64 x:{l,l+1,-1LL,0LL,1LL,h-1,h})
        for(I64 y:{l,l+1,-1LL,0LL,1LL,h-1,h})qs.push_back({x,y});
    check({{l,0},{h,0},{h,1},{l,1}},{{0,0}},qs);
    check({{l,-1},{h,0},{h,4},{l,3}},{{l,0},{0,0}},qs);
    // A translated half-plane constant below the signed 128-bit minimum.
    check({{0,l},{h,-1},{0,5}},{{h,l}},{{h,l+5},{h,l+6},{0,0}});
    Points full{{l,l},{h,l},{h,h},{l,h}};
    check(full,{{l,h},{h,l}},qs);
    Points many;
    for(auto a:full)many.insert(many.end(),10,a);
    check(many,qs,qs);
    check(many,Points(8,{1,-1}),qs);
    check(many,{{l,0},{h,0},{0,0},{1,0},{2,0},{3,0},{4,0},{5,0}},qs);

    std::mt19937_64 rng(72923);
    for(int i=0;i<500;i++){
        Points p,t,q;
        for(int j=-24;j<=24;j++)p.push_back({j,j*j});
        p.push_back({0,700});
        std::rotate(p.begin(),p.begin()+rng()%p.size(),p.end());
        if(i%2)p.push_back(p.front());
        for(int j=0;j<i%39;j++)t.push_back({I64(rng()%13)-6,I64(rng()%61)-30});
        for(int j=0;j<40;j++)q.push_back({I64(rng()%55)-27,I64(rng()%800)-50});
        if(!t.empty())for(auto a:p)q.push_back(a+t.front());
        check(p,t,q);
    }
}
