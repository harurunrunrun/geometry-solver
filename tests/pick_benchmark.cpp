#include "solver.hpp"
#include <chrono>
#include <random>
using namespace gs;

template<class F>void measure(const std::string& label,F run){
    auto start=std::chrono::steady_clock::now();
    auto answer=run();
    auto time=std::chrono::steady_clock::now()-start;
    std::cout<<label<<"  "<<std::chrono::duration<double,std::micro>(time).count()
             <<" us/case  checksum="<<I64(answer)<<std::endl;
}

int main(){
    Vec<PtI> p;
    auto test=[&](std::string name){
        measure(name+" area",[&]{return polygon_area2_exact(p);});
        measure(name+" boundary",[&]{return lattice_polygon_boundary_points(p);});
        measure(name+" interior",[&]{return lattice_polygon_interior_points(p);});
    };
    constexpr int n=100000;
    for(int i=0;i<n;++i)p.push_back({i,I64(i)*i});
    test("parabola");
    p.clear();
    for(int i=0;i<n/2;++i){
        p.push_back({i,i});
        p.push_back({i+1,i});
    }
    p.push_back({0,n/2});
    test("steps");
    std::mt19937 gen(91);
    p.clear();
    I64 x=0;
    for(int i=0;i<n;++i){
        x+=1+gen()%10000;
        p.push_back({x,I64(gen()%1000000)+1});
    }
    p.push_back({x,0});p.push_back({0,0});
    test("irregular");
}
