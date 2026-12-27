#include "solver.hpp"
#include <chrono>
#include <iomanip>
#include <random>

using namespace gs;

template<class F>
void measure(std::string label, F run) {
    std::vector<double> samples;
    Real check = 0;
    for (int i = 0; i < 5; ++i) {
        auto start = std::chrono::steady_clock::now();
        Real result = run();
        auto elapsed = std::chrono::steady_clock::now() - start;
        if (i && check != result) throw std::runtime_error("unstable result");
        samples.push_back(std::chrono::duration<double, std::micro>(elapsed).count());
        check = result;
    }
    std::sort(samples.begin(), samples.end());
    std::cout << label << "  " << std::fixed << std::setprecision(3) << samples[2]
              << " us/case  checksum=" << std::scientific << std::setprecision(11) << check << '\n';
}

int main() {
    std::mt19937 gen(1093);
    std::vector<PointR> points;
    std::vector<std::array<Real,3>> sides;
    for(int i=0;i<4096;i++){
        std::array<Real,3> t{Real(100+i%91),Real(120+i%73),Real(140+i%53)};
        std::rotate(t.begin(),t.begin()+i%3,t.end());
        sides.push_back(t);
    }
    auto triangles=[&](const std::string& label){
        measure(label, [&] {
            Real sum=0;
            for(auto [a,b,c]:sides)sum+=triangle_area_from_sides(a,b,c);
            return sum;
        });
    };
    triangles("triangle areas 4k");
    for(size_t i=0;i<sides.size();i+=4)sides[i]={1e24L,1e24L,1};
    triangles("mixed triangle areas 4k");
    for(auto& t:sides)t={1e24L,1e24L,1};
    triangles("thin triangle areas 4k");
    auto bounds = [&](std::string name) {
        measure("width " + name, [&] { return convex_polygon_minimum_width(points); });
        measure("area " + name, [&] { return minimum_area_bounding_rectangle(points).area; });
    };
    for (int i=0; i<1000; ++i) points.push_back({Real(i),Real(i*i)});
    bounds("parabola 1k");
    measure("signed area 1k", [&] { return polygon_area2(points); });
    measure("centroid 1k", [&] { auto c=polygon_centroid(points); return c.x+c.y; });
    for (auto& q : points) q=q+PointR{10000,10000};
    measure("moved area 1k", [&] { return polygon_area2(points); });
    measure("moved centroid 1k", [&] { auto c=polygon_centroid(points); return c.x+c.y; });
    points.clear();
    for (int i=0; i<1000; ++i) points.push_back({Real(i),Real(2*i)});
    measure("collinear centroid 1k", [&] { auto c=polygon_centroid(points); return c.x+c.y; });
    points.clear();
    for (int i=0; i<1600; ++i) {
        Real t = i*std::acos(-1.L)/800;
        points.push_back({500*std::cos(t), 200*std::sin(t)});
    }
    bounds("ellipse 1600");
    points.clear();
    for (int i=0; i<20000; ++i) points.push_back({Real(gen()), Real(gen())});
    bounds("random 20k");

    points.clear();
    for (int i=0; i<100000; ++i) points.push_back({Real(i),Real(i)*i});
    measure("diameter parabola 100k",[&]{return convex_diameter(points);});
    points.clear();
    for (int i=0; i<100000; ++i) {
        Real t=i*std::acos(-1.L)/50000;
        points.push_back({500*std::cos(t),200*std::sin(t)});
    }
    measure("diameter ellipse 100k",[&]{return convex_diameter(points);});

    std::vector<BoundingBoxR> boxes;
    for (int i=0; i<10000; ++i) {
        Real x=gen()%100000, y=gen()%100000;
        boxes.push_back({x,y,x+1+gen()%1500,y+1+gen()%1500,false});
    }
    measure("rectangle union 10k", [&] {
        auto r=axis_aligned_rectangle_union_measure(boxes);
        return r.area+r.perimeter*1e5L;
    });
}
