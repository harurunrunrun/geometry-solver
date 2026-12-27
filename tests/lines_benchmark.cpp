#include "solver.hpp"
#include <chrono>
#include <random>
using namespace gs;

template<class F>
void measure(const char* label,F run) {
    auto start=std::chrono::steady_clock::now();
    auto answer=run();
    auto time=std::chrono::steady_clock::now()-start;
    std::cout<<label<<"  "<<std::chrono::duration<double,std::micro>(time).count()
             <<" us/case  checksum="<<answer<<'\n';
}

int main(){
    std::mt19937 gen(97219);
    auto next=[&](){return I64(gen()%2000001)-1000000;};
    Vec<PtI> p;
    Vec<I64> w;
    for(int i=0;i<500;i++){
        p.push_back({i,next()});
        w.push_back(gen()%100+1);
    }
    measure("positive weights 500",[&]{return maximum_weight_on_line(p,w);});
    for(auto& t:w)t-=50;
    measure("mixed weights 500",[&]{return maximum_weight_on_line(p,w);});
    for(int i=0;i<500;i++)p[i]={i,3*i-5};
    measure("collinear mixed 500",[&]{return maximum_weight_on_line(p,w);});

    Vec<std::pair<PtI,PtI>> segments;
    p.clear();
    for(int i=0;i<40000;i++){
        p.push_back({next(),next()});
        segments.emplace_back(p.back(),PtI{next(),next()});
    }
    measure("segment cover 40000",[&]{return minimum_collinear_segment_cover(segments);});
    for(int i=0;i<40000;i++)segments[i]={{i,i%50},{i+60,i%50}};
    measure("50 parallel lines",[&]{return minimum_collinear_segment_cover(segments);});
    PolarDirectionCounterI counter;
    measure("polar build 40000",[&]{counter.reset(p);return counter.distinct_direction_count();});
    measure("polar queries 40000",[&]{
        I64 s=0;
        for(size_t i=0;i<p.size();i++)s+=counter.count_counterclockwise_inclusive(p[i],p[(i+1)%p.size()]);
        return s;
    });
}
