#include "solver.hpp"
#include <chrono>
#include <iomanip>
#include <random>

using namespace gs;

template<class F>void measure(const char* label,F run){
    auto start=std::chrono::steady_clock::now();
    auto answer=run();
    auto time=std::chrono::steady_clock::now()-start;
    std::cout<<label<<"  "<<std::chrono::duration<double,std::micro>(time).count()
             <<" us/case  checksum="<<std::setprecision(12)<<answer<<std::endl;
}

int main(){
    std::mt19937 gen(2110);
    Vec<PtI> p;
    for(int i=0;i<100000;i++)p.push_back({I64(gen()%1000000),I64(gen()%1000000)});
    KdTree2D t;
    measure("build random 100k",[&]{t.reset(p);return t.range_search(0,0,0,0).size();});
    measure("query random 100k",[&]{
        I64 s=0;
        for(auto [x,y]:p)s+=t.range_search(x,x+5000,y,y+5000).size();
        return s;
    });
    measure("orient random 100k",[&]{
        int s=0;
        for(size_t i=2;i<p.size();i++)s+=orient(p[i-2],p[i-1],p[i]);
        return s;
    });
    auto sites=[&]{
        auto r=nearest_site_direction_probabilities(p);
        Real s=0;
        for(size_t i=0;i<r.size();i++)s+=r[i]*i;
        return s;
    };
    measure("sites 100k",sites);
    for(int i=0;i<100000;i++)p[i]={i,I64(i)*i};
    measure("sites parabola 100k",sites);
    Vec<PtI> same(100000,PtI{12,34});
    measure("build identical 100k",[&]{t.reset(same);return t.range_search(0,0,0,0).size();});
    p.resize(500);
    auto angle=[&]{return maximum_angle_degrees(p);};
    measure("angle parabola 500",angle);
    for(auto&q:p)q={I64(gen()%1000000),I64(gen()%1000000)};
    measure("angle random 500",angle);
    for(int i=0;i<500;i++)p[i]={i,2*i};
    measure("angle line 500",angle);

    // Preserve the stream positions from the original three-size stress test.
    gen.seed(9876);
    for(int n:{1024,8192,65536}){
        gen.discard(3*n);
        p.resize(n);
        for(auto&q:p){
            I64 group=gen()%2;
            q={group*100000+I64(gen()%100),I64(gen()%100)};
        }
        if(n==8192){
            for(auto&q:p)std::swap(q.x,q.y);
            measure("vertical groups 8192",[&]{return maximum_bottleneck_triangle_distance2(p);});
        }
        if(n!=65536)continue;
        measure("two groups 65536",[&]{return maximum_bottleneck_triangle_distance2(p);});
    }
}
