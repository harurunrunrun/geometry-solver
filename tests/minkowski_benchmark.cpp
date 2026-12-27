#include "solver.hpp"
#include <chrono>
#include <iomanip>

using namespace gs;

template<class F>
void measure(const std::string& name,F run) {
    std::array<double,5> times;
    Real check=0;
    for (size_t i=0;i<times.size();++i) {
        auto start=std::chrono::steady_clock::now();
        Real value=run();
        auto elapsed=std::chrono::steady_clock::now()-start;
        times[i]=std::chrono::duration<double,std::micro>(elapsed).count();
        if (i && value!=check) throw std::runtime_error("unstable result");
        check=value;
    }
    std::sort(times.begin(),times.end());
    std::cout<<name<<"  "<<std::fixed<<std::setprecision(3)<<times[2]
             <<" us/case  checksum="<<std::scientific<<std::setprecision(11)<<check<<'\n';
}

int main() {
    std::vector<PointR> a,b;
    auto cases=[&](const std::string& name) {
        measure("real sum "+name,[&]{return polygon_area(minkowski_sum_convex(a,b));});
        measure("distance "+name,[&]{return distance_between_convex_polygons(a,b);});
        measure("disjoint "+name,[&]{return convex_polygons_disjoint(a,b);});
    };
    std::vector<PointI> p,q;
    for(int i=0;i<400;++i) {
        p.push_back({i,i*i});
        q.push_back({401+i,2*i*i});
        a.push_back({Real(i),Real(i*i)});
        b.push_back({Real(401+i),Real(2*i*i)});
    }
    cases("parabolas 400");
    measure("integer sum 400",[&]{return polygon_area2_exact(minkowski_sum_convex(p,q));});

    a.clear(); b.clear();
    for(int i=0;i<256;++i) {
        Real t=std::acos(-1.L)*i/128;
        a.push_back({2*std::cos(t),std::sin(t)});
        b.push_back({6+std::cos(t+0.01L),2*std::sin(t+0.01L)});
    }
    cases("ellipses 256");
    b=a;
    measure("coincident distance",[&]{return distance_between_convex_polygons(a,b);});
    a={{0,0},{1,0},{1,1},{0,1}};
    b={{3,0},{4,0},{4,1},{3,1}};
    cases("squares");
}
