#include "solver.hpp"
#include <chrono>
#include <random>
using namespace gs;

static void measure(const char* label,const Vec<PtI>& p){
    auto start=std::chrono::steady_clock::now();
    auto answer=maximum_bottleneck_triangle_distance2(p);
    auto time=std::chrono::steady_clock::now()-start;
    std::cout<<label<<"  "<<std::chrono::duration<double,std::micro>(time).count()
             <<" us/case  checksum="<<answer<<std::endl;
}

int main(){
    std::mt19937 gen(2110);
    Vec<PtI> p;
    for(int i=0;i<1024;i++)p.push_back({I64(gen()%2000001),I64(gen()%2000001)});
    measure("random",p);
    for(int i=0;i<1024;i++)p[i]={i%32,i/32};
    measure("grid",p);
    for(int i=0;i<1024;i++){
        Real t=i*acosl(-1)/512;
        p[i]={llround(1e6L*cosl(t)),llround(1e6L*sinl(t))};
    }
    measure("circle",p);
    for(int i=0;i<1024;i++)p[i]={i,2*i};
    measure("collinear",p);
    for(int i=0;i<1024;i++)p[i]={100000*(i%2)+I64(gen()%501),I64(gen()%501)};
    measure("two clusters",p);
    for(int i=0;i<1024;i++)p[i]={i%3,0};
    measure("duplicates",p);
}
