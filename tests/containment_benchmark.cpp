#include "solver.hpp"
#include <chrono>
#include <ctime>
#include <random>
using namespace gs;
template<class F>void bench(const char* name,F run){
#ifdef GS_BENCH_CPU
    auto start=std::clock();
    auto result=run();
    auto elapsed=double(std::clock()-start)*1e6/CLOCKS_PER_SEC;
#else
    auto start=std::chrono::steady_clock::now();
    auto result=run();
    auto dt=std::chrono::steady_clock::now()-start;
    auto elapsed=std::chrono::duration<double,std::micro>(dt).count();
#endif
    std::cout<<name<<"  "<<elapsed<<" us/case  checksum="<<result<<std::endl;
}
using Points=Vec<PtI>;
static Points circle(int n,I64 r){
    Points p;
    for(int i=0;i<n;i++){
        auto a=2*acosl(-1)*i/n;
        p.push_back({llround(r*cosl(a)),llround(r*sinl(a))});
    }
    return p;
}
int main(){
    auto p=circle(4096,1000000000),shifts=circle(8192,100000000);
    TranslatedConvexIntersectionI t;
    bench("build circle",[&]{t.reset(p,shifts);return t.edge_count();});
    bench("inside",[&]{int s=0;for(int i=0;i<1000;i++)s+=t.contains({i,123});return s;});
    std::mt19937 gen(93448);
    Points q;
    for(int i=0;i<2000;i++)q.push_back({I64(gen()%2400000001U)-1200000000,I64(gen()%2400000001U)-1200000000});
    bench("spread inside",[&]{int s=0;for(auto x:q)s+=t.contains({x.x/2,x.y/2});return s;});
    auto outside=circle(2000,1100000000);
    bench("outside",[&]{int s=0;for(auto x:outside)s+=t.contains(x);return s;});
    bench("mixed",[&]{int s=0;for(auto x:q)s+=t.contains(x);return s;});
    bench("polygon",[&]{int s=0;for(auto x:q)s+=int(point_in_polygon(p,x));return s;});
    bench("convex",[&]{int s=0;for(auto x:q)s+=int(point_in_convex_polygon(p,x));return s;});
    Vec<PtR> real,queries;
    for(auto x:p)real.push_back({Real(x.x),Real(x.y)});
    for(auto x:q)queries.push_back({Real(x.x),Real(x.y)});
    bench("real polygon",[&]{int s=0;for(auto x:queries)s+=int(point_in_polygon(real,x));return s;});
    bench("real convex",[&]{int s=0;for(auto x:queries)s+=int(point_in_convex_polygon(real,x));return s;});
    // The same scene far from the origin, with identical answers.
    PtI offset{1000000000000LL,-2000000000000LL};
    auto moved=p;
    for(auto&x:moved)x=x+offset;
    t.reset(moved,shifts);
    bench("offset mixed",[&]{int s=0;for(auto x:q)s+=t.contains(x+offset);return s;});
    for(int m:{1,4}){
        Points few(shifts.begin(),shifts.begin()+m);
        bench(m==1?"one build":"four build",[&]{
            size_t s=0;
            for(int i=0;i<50;i++){t.reset(p,few);s+=t.edge_count();}
            return s;
        });
        bench(m==1?"one mixed":"four mixed",[&]{int s=0;for(auto x:q)s+=t.contains(x);return s;});
    }
    t.reset(p,{shifts[0],shifts[2048],shifts[4096],shifts[6144]});
    bench("four separated",[&]{int s=0;for(auto x:q)s+=t.contains(x);return s;});
    bench("small build",[&]{size_t s=0;for(auto x:q){t.reset({{0,0},{5,0},{5,4},{0,4}},{x});s+=t.edge_count();}return s;});
    t.reset({{0,0},{5,0},{5,4},{0,4}},{{1,1}});
    bench("small mixed",[&]{
        int s=0;
        for(auto x:q)s+=t.contains({x.x%8,x.y%7});
        return s;
    });
    auto hull=[&](const Points& points){
        size_t checksum=0;
        for(int i=0;i<8;i++){
            auto h=convex_hull(points,false);
            for(auto x:h)checksum=checksum*31+size_t(x.x)+size_t(x.y)*7;
        }
        return checksum;
    };
    Points order=shifts;
    bench("ordered hull",[&]{return hull(order);});
    std::reverse(order.begin(),order.end());
    bench("reversed hull",[&]{return hull(order);});
    std::shuffle(order.begin(),order.end(),gen);
    bench("shuffled hull",[&]{return hull(order);});
    bench("shuffled build",[&]{t.reset(p,order);return t.edge_count();});
    DynamicConvexHullI dyn;
    Points cloud;
    for(int i=0;i<50000;i++)cloud.push_back({I64(gen()%2000001)-1000000,I64(gen()%2000001)-1000000});
    bench("dynamic cloud",[&]{
        for(auto x:cloud)dyn.add(x);
        return dyn.upper_size()+dyn.lower_size();
    });
    bench("dynamic queries",[&]{
        int hits=0;
        for(auto x:cloud)hits+=dyn.contains({x.x+x.x/8,x.y});
        return hits;
    });
    dyn.clear();
    bench("dynamic sorted",[&]{
        for(I64 i=-25000;i<25000;i++)dyn.add({i,i*i});
        return dyn.upper_size()+dyn.lower_size();
    });
    Points rect{{-1000000000,-1000000000},{1000000000,-1000000000},
                {1000000000,1000000000},{-1000000000,1000000000}};
    bench("box build",[&]{
        size_t s=0;
        for(int i=0;i<50;i++){
            t.reset(rect,shifts);
            s+=t.contains(q[i]);
        }
        return s;
    });
    bench("box mixed",[&]{int s=0;for(auto x:cloud)s+=t.contains({x.x*1200,x.y*1200});return s;});
    bench("small base",[&]{t.reset({{0,0},{5,0},{5,4},{0,4}},shifts);return t.edge_count();});
}
