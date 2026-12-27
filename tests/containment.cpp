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

static Loc translated(const Points& p,const Points& t,PtI q){
    Loc answer=t.empty()?Loc::Outside:Loc::Inside;
    for(auto a:t){
        I128 x=I128(q.x)-a.x,y=I128(q.y)-a.y;
        if(x<LLONG_MIN||x>LLONG_MAX||y<LLONG_MIN||y>LLONG_MAX)return Loc::Outside;
        auto loc=reference(p,{I64(x),I64(y)});
        if(loc==Loc::Outside)return loc;
        if(loc==Loc::Boundary)answer=loc;
    }
    return answer;
}

static void check(const Points& p,const Points& t,const Points& queries){
    TranslatedConvexIntersectionI test(p,t);
    assert(test.edge_count()==(t.empty()?0:p.size()));
    Points rev(p.rbegin(),p.rend());
    TranslatedConvexIntersectionI back(rev,t);
    assert(is_convex_polygon(p)&&is_convex_polygon(rev));
    for(auto q:queries){
        auto loc=reference(p,q);
        assert(point_in_polygon(p,q)==loc);
        assert(point_in_polygon(rev,q)==loc);
        assert(point_in_convex_polygon(p,q)==loc);
        assert(point_in_convex_polygon(rev,q)==loc);
        auto expected=translated(p,t,q);
        assert(test.locate(q)==expected);
        assert(back.locate(q)==expected);
        assert(test.contains(q)==(expected!=Loc::Outside));
        assert(back.contains(q)==(expected!=Loc::Outside));
    }
    test.reset(p,{});
    assert(test.locate({0,0})==Loc::Outside&&!test.contains({0,0})&&!test.edge_count());
    test.reset({},t);
    assert(test.locate({0,0})==Loc::Outside&&!test.contains({0,0})&&!test.edge_count());
}

static void dynamic(const Points& stream,const Points& queries){
    DynamicConvexHullI d;
    Points seen;
    for(auto p:stream){
        d.add(p);
        seen.push_back(p);
        auto h=convex_hull(seen,false),v=d.vertices();
        assert(v.size()==h.size());
        for(size_t i=0;i<h.size();i++)assert(v[i].x==h[i].x&&v[i].y==h[i].y);
        auto test=[&](PtI q){
            auto expected=h.size()<3?(on_segment(q,h.front(),h.back())?Loc::Boundary:Loc::Outside)
                                    :reference(h,q);
            assert(d.locate(q)==expected);
            assert(d.contains(q)==(expected!=Loc::Outside));
        };
        for(auto q:queries)test(q);
        for(auto q:h)test(q);
        test(p);
    }
    d.clear();
    assert(d.vertices().empty()&&!d.upper_size()&&!d.lower_size());
    assert(!d.contains({0,0})&&d.locate({0,0})==Loc::Outside);
    d.add({0,0});
    assert(d.vertices().size()==1&&d.locate({0,0})==Loc::Boundary);
}

static void sparseShifts(){
    Points p,queries;
    for(I64 i=-128;i<=128;i++){
        PtI v{i*128,i*i*128};
        p.push_back(v);
        if(i%8==0)p.push_back(v);
        queries.push_back(v);
        queries.push_back({v.x,v.y+1});
        queries.push_back({v.x,v.y-1});
        queries.push_back({(v.x+p.front().x)/2,(v.y+p.front().y)/2});
    }
    p.push_back(p.front());
    // Successive inverse shifts can stay in a sector, hit a ray, or cross many rays.
    check(p,{{0,0},{0,1},{1,-1},{-1,1}},queries);
    check(p,{{0,0},{64,0},{-512,400},{512,-400}},queries);
}

static void realPolygons(){
    // Dyadic coordinates give an exact integer reference even on boundary rays.
    auto verify=[](Points ring,bool convex){
        Vec<PtR> p;
        for(auto v:ring)p.push_back({v.x/8.L,v.y/8.L});
        for(I64 x=-8;x<=12;++x)for(I64 y=-8;y<=12;++y){
            PtR q{x/8.L,y/8.L};
            auto expected=point_in_polygon(ring,{x,y});
            for(Real eps:{0.L,1e-12L}){
                assert(point_in_polygon(p,q,eps)==expected);
                if(convex)assert(point_in_convex_polygon(p,q,eps)==expected);
            }
        }
    };
    verify({},true);
    verify({{3,4}},true);
    verify({{-4,-4},{4,4}},true);
    verify({{-4,-4},{0,0},{4,4},{0,0}},true);
    verify({{0,0},{8,0},{8,8},{4,2},{0,8}},false);
    Points ring{{0,0},{3,0},{8,0},{8,8},{0,8},{0,2}};
    for(size_t i=0;i<ring.size();++i){
        for(int dir=0;dir<2;dir++){
            std::reverse(ring.begin(),ring.end());
            verify(ring,true);
            auto closed=ring;
            closed.push_back(ring.front());
            verify(closed,true);
            Points repeated;
            for(auto v:closed)repeated.insert(repeated.end(),3,v);
            verify(repeated,true);
        }
        std::rotate(ring.begin(),ring.begin()+1,ring.end());
    }
}

int main(){
    realPolygons();
    sparseShifts();
    constexpr I64 l=LLONG_MIN,h=LLONG_MAX;
    assert(point_in_convex_polygon(Points{},PtI{})==Loc::Outside);
    assert(point_in_convex_polygon(Points{{1,2}},{1,2})==Loc::Boundary);
    assert(point_in_convex_polygon(Points{{1,2}},{1,3})==Loc::Outside);
    assert(point_in_convex_polygon(Points{{h,h},{l,l}},{0,0})==Loc::Boundary);
    assert(point_in_convex_polygon(Points{{h,h},{l,l}},{0,1})==Loc::Outside);
    Points flat{{1,1},{-4,-4},{1,1},{2,2},{0,0},{1,1}};
    assert(!is_convex_polygon(flat));
    for(int x=-5;x<=3;x++)
        assert(point_in_convex_polygon(flat,{x,x})==(x>=-4&&x<=2?Loc::Boundary:Loc::Outside));
    assert(!is_convex_polygon(Points{{0,0},{1,0},{3,0},{2,0},{4,0},{4,4},{0,4}}));
    assert(!is_convex_polygon(Points{{0,5},{3,-4},{-5,2},{5,2},{-3,-4}}));
    // The turns of the star have one sign, but its edges wind twice.
    Points ring,star;
    for(int i=-16;i<=16;i++)ring.push_back({i,i*i});
    for(size_t i=0;i<ring.size();i++)star.push_back(ring[2*i%ring.size()]);
    assert(!is_convex_polygon(star));
    auto verifyHull=[&](const Points& input){
        for(bool keep:{true,false}){
            auto hull=convex_hull(input,keep);
            assert(hull.size()==ring.size());
            for(size_t i=0;i<ring.size();i++)
                assert(hull[i].x==ring[i].x&&hull[i].y==ring[i].y);
        }
    };
    verifyHull(star);
    Points order=ring;
    for(size_t i=0;i<ring.size();i++){
        std::rotate(order.begin(),order.begin()+1,order.end());
        verifyHull(order);
        verifyHull(Points(order.rbegin(),order.rend()));
    }
    order.insert(order.end(),ring.begin(),ring.end());
    assert(!is_convex_polygon(order));
    verifyHull(order);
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
    // Switching representations on reset must also clear the old constraints.
    TranslatedConvexIntersectionI region;
    assert(!region.contains({0,0})&&!region.edge_count());
    region.reset({{0,0},{2,0},{0,2}},{{0,0},{1,0}});
    assert(!region.contains({0,0}));
    region.reset({{3,2},{3,0},{0,0},{0,2}},{{-1,0}});
    assert(region.contains({0,0})&&!region.contains({3,1}));
    region.reset({{2,3}},{{-2,-3}});
    assert(region.edge_count()==1&&region.contains({0,0})&&!region.contains({0,1}));
    assert(region.locate({0,0})==Loc::Boundary);
    region.reset({{2,3}},{{0,0},{0,1}});
    assert(!region.contains({2,3}));
    region.reset({{0,0},{3,3}},{{1,1},{0,0}});
    assert(region.locate({2,2})==Loc::Boundary);
    assert(region.edge_count()==2&&region.contains({1,1})&&region.contains({3,3}));
    assert(!region.contains({0,0})&&!region.contains({4,4})&&!region.contains({1,2}));
    region.reset({{2,2},{2,2},{2,2}},{{0,0},{0,0}});
    assert(region.contains({2,2})&&!region.contains({3,2}));
    region.reset({{0,2},{0,0},{0,5},{0,2}},{{0,-1},{0,0},{0,1},{0,1}});
    assert(region.edge_count()==4&&region.contains({0,1})&&region.contains({0,4}));
    assert(!region.contains({0,0})&&!region.contains({0,5})&&!region.contains({1,3}));
    region.reset({{0,0},{4,0}},{{0,0},{1,0},{1,1},{0,1}});
    assert(!region.contains({2,0}));
    region.reset({{l,l},{h,h}},{{l,l},{h,h}});
    assert(region.contains({-1,-1})&&!region.contains({0,0})&&!region.contains({-2,-2}));
    region.reset({{h,h}},{{1,1}});
    assert(!region.contains({l,l}));
    region.reset({},{{0,0}});
    assert(!region.contains({0,0})&&!region.edge_count());

    Points concave{{l,0},{h,0},{h,3},{0,3},{0,1},{l,1}};
    assert(point_in_polygon(concave,{-1,2})==Loc::Outside);
    assert(point_in_polygon(concave,{1,2})==Loc::Inside);
    assert(point_in_polygon(concave,{-1,1})==Loc::Boundary);
    assert(point_in_polygon(Points{},PtI{})==Loc::Outside);
    // Test both directions, including local extrema and horizontal edges.
    Points notch{{0,0},{6,0},{6,5},{4,5},{4,1},{2,1},{2,5},{0,5}};
    for(int k=0;k<2;k++){
        for(int x=-1;x<=7;x++)for(int y=-1;y<=6;y++){
            bool inside=x>0&&x<6&&y>0&&y<5&&(x<2||x>4);
            bool closed=x>=0&&x<=6&&y>=0&&y<=5&&(x<=2||x>=4||y<=1);
            assert(point_in_polygon(notch,{x,y})==(inside?Loc::Inside:closed?Loc::Boundary:Loc::Outside));
        }
        std::reverse(notch.begin(),notch.end());
    }
    for(I64 x:{l,l+1,-1LL,0LL,1LL,h-1,h})
        for(I64 y:{l,l+1,-1LL,0LL,1LL,h-1,h})qs.push_back({x,y});
    dynamic({{0,1},{0,1},{0,l},{0,h},{2,1},{2,h},{2,l},{1,1},{l,h},{h,l},{h,h},{l,l}},qs);
    dynamic({{l,l},{h,h},{2,2},{-1,-1},{0,1},{0,2},{0,-2},{0,3},{0,-3}},qs);
    dynamic({{0,0},{0,4},{4,4},{4,0},{0,1},{1,1},{3,3},{2,5},{2,-1}},qs);
    std::mt19937_64 stream(91851);
    for(int i=0;i<8;i++){
        Points points;
        for(int j=0;j<120;j++)points.push_back({I64(stream()%17)-8,I64(stream()%31)-15});
        dynamic(points,qs);
    }
    check({{l,0},{h,0},{h,1},{l,1}},{{0,0}},qs);
    check({{l,-1},{h,0},{h,4},{l,3}},{{l,0},{0,0}},qs);
    // Intersections with positive area, a segment, a single point or no points.
    Points rect{{0,0},{4,0},{4,3},{0,3}};
    for(auto v:Points{{2,1},{4,0},{4,3},{5,3}})check(rect,{{0,0},v},qs);
    check(rect,{{0,0},{2,-1},{-1,1}},qs);
    check(rect,{{h,h}},qs);
    region.reset({{l,l},{h,l},{h,h},{l,h}},{{1,1},{2,2}});
    assert(region.locate({h,h})==Loc::Inside);
    region.reset({{l,l},{h,l},{h,h},{l,h}},{{-1,-1},{-2,-2}});
    assert(region.locate({l,l})==Loc::Inside);
    check({{0,0},{3,0},{3,0},{0,3},{0,0}},{{0,0}},qs);
    // A translated half-plane constant below the signed 128-bit minimum.
    check({{0,l},{h,-1},{0,5}},{{h,l}},{{h,l+5},{h,l+6},{0,0}});
    Points full{{l,l},{h,l},{h,h},{l,h}};
    check(full,{{l,h},{h,l}},qs);
    for(int i=0;i<4;i++){
        check(full,{{l,h}},qs);
        std::rotate(full.begin(),full.begin()+1,full.end());
    }
    // A quadrilateral with only two parallel edges is not a box.
    check({{0,0},{4,0},{3,2},{0,2}},{{1,-1}},qs);
    Points many;
    for(auto a:full)many.insert(many.end(),10,a);
    check(many,qs,qs);
    check(many,Points(8,{1,-1}),qs);
    check(many,{{l,0},{h,0},{0,0},{1,0},{2,0},{3,0},{4,0},{5,0}},qs);

    Points dense;
    for(auto a:full)dense.insert(dense.end(),64,a);
    dense.push_back(dense.front());
    check(dense,{{h,l}},qs);
    check(dense,{{l,0},{h,0},{0,l},{0,h}},qs);
    check(dense,Points(16,{0,1}),qs);
    region.reset(dense,{{0,0}});
    assert(region.contains({l,h}));
    region.reset(weak,{{0,0},{1,0}});
    assert(region.contains({2,1})&&!region.contains({l,h}));

    // Equality in the all-edge bound or a partial block must retain boundary hits.
    Points ridge;
    for(int i=0;i<=64;i++)ridge.push_back({i,0});
    ridge.push_back({32,32});
    check(ridge,{{0,0}},{{33,0},{33,1},{33,-1},{32,32},{64,0}});
    // The center of the translation hull can differ from its first point.
    Points offsets{{4,1},{2,2},{0,2},{-2,1},{-2,-1},{0,-2},{2,-2},{4,-1}};
    Points probes{{32,1},{32,2},{32,3},{32,26},{32,27},{32,28}};
    for(int i=0;i<8;i++){
        check(ridge,offsets,probes);
        std::rotate(offsets.begin(),offsets.begin()+1,offsets.end());
    }
    for(auto& a:offsets)a.x+=h-4;
    check(ridge,offsets,{{h,2},{h,3},{h,4},{l,-1}});
    Points sloped;
    for(int i=0;i<=64;i++)sloped.push_back({I64(l+(I128(h)-l)*i/64),0});
    sloped.insert(sloped.end(),{{h,2},{l,3}});
    check(sloped,{{0,0}},qs);
    check(sloped,{{0,0},{0,1}},qs);
    Points tail(65,{0,0});
    tail.insert(tail.end(),{{4,0},{0,4},{0,0}});
    check(tail,{{0,0}},qs);
    Points wide(65,{l,0});
    wide.insert(wide.end(),{{h,0},{h,2},{l,2},{l,0}});
    check(wide,{{0,0}},qs);
    region.reset(tail,{{0,0}});
    assert(region.contains({0,0})&&!region.contains({-1,0}));
    region.reset(wide,{{0,0}});
    assert(region.contains({l,1})&&!region.contains({l,3}));
    region.reset(tail,{{0,0}});
    assert(!region.contains({4,4}));
    // Complete 64-edge blocks, partial tails and wide edges in one boundary.
    for(int n:{63,64,65,127,128,129,255,256,257,511,512,513,1024}){
        Points p,q=qs,t{{0,0},{-1,0},{1,0},{0,1},{0,-1}};
        for(I64 i=0;i<n;i++){
            I64 x=i-n/2;
            p.push_back({x,x*x});
        }
        for(auto i:{0,n/4,n/2,n-1}){
            for(auto a:t)q.push_back(p[i]+a);
        }
        // Some queries violate only edges between the early probes.
        if(n>=512)for(I64 x=-201;x<201;x+=7)
            for(I64 y:{-1,0,1})q.push_back({x,(std::abs(x)+1)*(std::abs(x)+1)+y});
        check(p,t,q);
        for(auto& a:p)a=a+PtI{1000000000000LL,-2000000000000LL};
        check(p,t,{{1000000000000LL,-1999999999999LL},{h,l},{l,h}});
    }
    check(dense,{{l,0},{h,0},{0,l},{0,h},{0,0}},qs);
    // A translated center, a recentered bound or a query offset may overflow.
    Points corner(140,{h,h});
    corner.insert(corner.end(),{{-h,0},{0,-h}});
    corner.resize(200,{h,h});
    check(corner,{{0,0}},qs);
    check(corner,{{10,10}},qs);
    region.reset(dense,{{0,0},{1,0},{2,0},{3,0},{4,0}});
    region.reset(weak,{{0,0},{1,0}});
    assert(region.contains({1,0})&&!region.contains({0,0}));

    std::mt19937_64 rng(72923);
    for(int i=0;i<530;i++){
        Points p,t,q;
        int r=i>=500?128:24;
        for(int j=-r;j<=r;j++)p.push_back({j,j*j});
        p.push_back({0,r*r+124});
        std::rotate(p.begin(),p.begin()+rng()%p.size(),p.end());
        if(i%2)p.push_back(p.front());
        for(int j=0;j<(i>=500?1+i%5:i%39);j++)t.push_back({I64(rng()%13)-6,I64(rng()%61)-30});
        for(int j=0;j<40;j++)q.push_back({I64(rng()%(2*r+7))-r-3,I64(rng()%(r*r+224))-50});
        if(!t.empty())for(auto a:p)q.push_back(a+t.front());
        check(p,t,q);
    }
}
