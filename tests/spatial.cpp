#include "solver.hpp"
#include <chrono>
#include <iomanip>
#include <iostream>
#include <random>

using namespace gs;

template<class F>
void measure(const char* label, F run) {
    std::vector<double> samples;
    Real check = 0;
    for (int trial = 0; trial < 5; ++trial) {
        auto start = std::chrono::steady_clock::now();
        Real value = run();
        auto elapsed = std::chrono::steady_clock::now() - start;
        if (trial && check != value) throw std::runtime_error("unstable result");
        samples.push_back(std::chrono::duration<double, std::micro>(elapsed).count());
        check = value;
    }
    std::sort(samples.begin(), samples.end());
    std::cout << label << "  " << std::fixed << std::setprecision(3) << samples[2]
              << " us/case  checksum=" << std::setprecision(20) << check << std::endl;
}

static void directions() {
    std::mt19937 rng(7123);
    std::vector<PointI> pts;
    std::vector<I64> weights;
    std::vector<std::pair<PointI, PointI>> segments;
    auto draw = [&] { return int(rng()%2000001) - 1000000; };
    for (int i = 0; i < 50000; ++i) {
        pts.push_back({draw(), draw()});
        weights.push_back(1 + rng()%5000);
        segments.push_back({pts.back(), {draw(), draw()}});
    }
    auto turns = [&](const std::vector<PointI>& a) {
        I64 total = 0;
        for (size_t i = 2; i < a.size(); ++i)
            total += I64(i)*orient(a[i-2], a[i-1], a[i]);
        return total;
    };
    measure("orientation 50k", [&] { return turns(pts); });
    std::vector<PointI> large(pts.size());
    std::uniform_int_distribution<I64> wide(std::numeric_limits<I64>::min(),std::numeric_limits<I64>::max());
    for (auto& a : large) a = {wide(rng), wide(rng)};
    measure("wide orientation 50k", [&] { return turns(large); });
    measure("integer hull 50k", [&] { return convex_hull(pts, false).size(); });
    PolarDirectionCounterI counter;
    measure("polar build 50k", [&] {
        counter.reset(pts);
        return counter.distinct_direction_count();
    });
    measure("polar range 50k", [&] {
        I64 sum = 0;
        for (auto [a,b] : segments) sum += counter.count_counterclockwise_inclusive(a,b);
        return sum;
    });
    measure("polar exact 50k", [&] {
        I64 sum = 0;
        for (auto a : pts) sum += counter.direction_weight(a);
        return sum;
    });
    auto cover = [&] { return minimum_collinear_segment_cover(segments); };
    measure("segment lines 50k", cover);
    for (auto& [a,b] : segments) b.y = a.y = a.x%100;
    measure("segment rows 50k", cover);
    for (auto& [a,b] : segments) b.y = a.y = 0;
    measure("one line 50k", cover);
    auto sites = [&] {
        auto prob = nearest_site_direction_probabilities(pts);
        Real sum = 0;
        for (size_t i = 0; i < prob.size(); ++i) sum += (i+1)*prob[i];
        return sum;
    };
    measure("random sites 50k", sites);
    pts.resize(400);
    weights.resize(400);
    auto types = [&] {
        auto t = count_triangle_types(pts);
        return t.acute + 3*t.obtuse + 5*t.right + 7*t.degenerate;
    };
    measure("triangle types 400", types);
    auto castle = [&] { return count_castle_quadruples(pts); };
    measure("castle random 400", castle);
    measure("maximum angle 400", [&] { return maximum_angle_radians(pts); });
    auto line = [&] { return maximum_weight_on_line(pts, weights); };
    measure("positive line 400", line);
    for (int i = 0; i < 400; ++i) if (i%3 == 0) weights[i] = -weights[i];
    measure("mixed line 400", line);
    for (int i = 0; i < 400; ++i) pts[i] = {i, i%10};
    measure("rays line 400", line);
    // Use general position for comparisons with older castle implementations.
    for (int i = 0; i < 400; ++i) pts[i] = {i, i*i};
    measure("castle parabola 400", castle);
    measure("triangle parabola 400", types);
    for (int i = 0; i < 400; ++i) pts[i] = {i%20, i/20};
    measure("triangle grid 400", types);
    for (int i = 0; i < 400; ++i) pts[i] = {i, 0};
    measure("triangle line 400", types);
    for (int i = 0; i < 400; ++i) pts[i] = {i%100, 0};
    measure("triangle repeats 400", types);
    pts.clear();
    for (int i = 0; i < 20000; ++i) pts.push_back({i, i*i});
    measure("sorted sites 20k", sites);
}

static void hulls() {
    std::mt19937 rng(7123);
    std::vector<PointI> p;
    auto draw = [&] { return int(rng()%2000001) - 1000000; };
    for (int i = 0; i < 50000; ++i) {
        p.push_back({draw(),draw()});
        rng.discard(3);
    }
    auto hull = [&] { return convex_hull(p, false).size(); };
    measure("integer hull 50k", hull);
    measure("boundary hull 50k", [&] { return convex_hull(p, true).size(); });
    measure("nearest sites 50k", [&] {
        auto v = nearest_site_direction_probabilities(p);
        Real sum = 0;
        for (int i=0; i<int(p.size()); ++i) sum += (i+1)*v[i];
        return sum;
    });
    std::sort(p.begin(), p.end(), [](PointI a, PointI b) {
        return std::tie(a.x,a.y) < std::tie(b.x,b.y);
    });
    measure("sorted hull 50k", hull);
    std::mt19937_64 gen(315);
    std::uniform_int_distribution<I64> full(Lim<I64>::min(),Lim<I64>::max());
    for (auto& q:p) q = {full(gen),full(gen)};
    measure("wide hull 50k", hull);
    for (int i=0; i<50000; ++i) p[i]={i,I64(i)*i};
    measure("parabola 50k", hull);
    std::shuffle(p.begin(),p.end(),rng);
    measure("shuffled parabola 50k", hull);
    for (auto& q:p) q = {draw()%10,draw()%10};
    measure("duplicates 50k", hull);
    for (auto& q:p) q = {draw(),0};
    measure("line 50k", hull);
    p.resize(5000);
    for (auto& q:p) q = {draw(), draw()};
    auto layers = [&] { return convex_layers_count(p); };
    measure("random layers 5k", layers);
    p.clear();
    for (int i=1; i<=300; ++i)
        for (int x : {-i,i}) for (int y : {-i,i}) p.push_back({x,y});
    std::shuffle(p.begin(),p.end(),rng);
    measure("nested squares 1200", layers);
}

#ifndef GS_BENCH_SKIP_PACKING
static void packing() {
    std::mt19937 rng(51);
    std::vector<PointI> p(1000);
    auto draw = [&] { return int(rng()%1000000); };
    auto score = [&] { return maximum_bottleneck_triangle_distance2(p); };
    for (auto& q:p) q = {draw(),draw()};
    measure("packing random 1000",score);
    for (int i=0; i<1000; ++i) p[i] = {i,0};
    measure("packing line 1000",score);
    for (int i=0; i<1000; ++i) p[i] = {i%40,i/40};
    measure("packing grid 1000",score);
    for (int i=0; i<1000; ++i) {
        Real a = 2*acosl(-1)*i/1000;
        p[i] = {llround(1e7*cosl(a)),llround(1e7*sinl(a))};
    }
    measure("packing circle 1000",score);
    for (auto& q:p) q = {draw()%2,0};
    measure("packing two sites 1000",score);

    p.resize(50000);
    for (auto& q:p) q = {draw(),draw()};
    KdTree2D tree;
    auto build = [&] {
        tree.reset(p);
        return tree.range_count(0,500000,0,500000);
    };
    measure("KD build random 50k",build);
    auto counts = [&] {
        I64 sum = 0;
        for (int i=0; i<1000; ++i) sum += tree.count_in_disk(p[i],50000);
        return sum;
    };
    measure("KD disks 1k",counts);
    for (int i=0; i<50000; ++i) p[i] = {20*i,0};
    measure("KD build line 50k",build);
    measure("KD line disks 1k",counts);
}
#endif

static void overlap() {
    std::mt19937 rng(733);
    std::vector<PointR> p;
    std::vector<Real> w;
    for (int i=0; i<240; ++i) {
        p.push_back({Real(rng()%1000),Real(rng()%1000)});
        w.push_back(1 + Real(rng()%101)/100);
    }
    auto feasible = [&](int k, Real t){return weighted_distance_k_feasible(p,w,k,t);};
    measure("sparse 240", [&]{return feasible(10,4);});
    measure("dense no 240", [&]{return feasible(200,500);});
    measure("dense yes 240", [&]{return feasible(100,700);});
    measure("pair 240", [&]{return feasible(2,60);});
    measure("all 240", [&]{return feasible(240,500);});
    for (int n : {32,80}) {
        std::vector<PointR> a(p.begin(),p.begin()+n);
        std::vector<Real> b(w.begin(),w.begin()+n);
        auto kth = [&]{return llround(minimum_kth_weighted_distance(a,b,n/2,50)*1e6L);};
        measure(n==32?"minimum 32":"minimum 80",kth);
    }
    p.assign(240,{0,0});
    measure("concentric 240", [&]{return feasible(240,0);});
}

static void circles() {
    std::mt19937 rng(834);
    std::vector<CircleR> c;
    // Compare the areas to six decimal places, including the input copy.
    auto area = [&]{return llround(circle_union_area(c)*1e6L);};
    for (int i=0; i<1200; ++i) c.push_back({{Real(rng()%100000),Real(rng()%100000)},1});
    measure("disjoint 1200",area);
    for (int i=0; i<1200; ++i) c[i]={{0,Real(i)},0.75L};
    measure("vertical 1200",area);
    for (int i=0; i<1200; ++i) c[i]={{Real(i%40),Real(i/40)},0.6L};
    measure("grid 1200",area);
    c.resize(240);
    for (auto& a:c) a={{Real(rng()%1000),Real(rng()%1000)},500};
    measure("dense equal 240",area);
    for (auto& a:c) a.radius=Real(100+rng()%500);
    measure("dense mixed 240",area);
    c.resize(1200);
    for (int i=0; i<1200; ++i) c[i]={{0,0},Real(i+1)};
    measure("nested 1200",area);
    c.assign(1200,{{1,2},5});
    measure("identical 1200",area);
}

static void manhattan() {
    std::mt19937 rng(422);
    auto run = [&](const char* name, int n, int d, bool equal=false) {
        std::vector<std::vector<long long>> p(n,std::vector<long long>(d));
        for (auto& q:p) for (auto& x:q) x=equal ? 17 : int(rng()%200001)-100000;
        measure(name,[&]{ return farthest_manhattan_distance(p); });
    };
    run("1D 100000",100000,1);
    run("2D 100000",100000,2);
    run("5D 10000",10000,5);
    run("9D 1000",1000,9);
    run("9D identical 1000",1000,9,true);
    run("12D 96",96,12);
    run("16D 6",6,16);
}

static void clip() {
    std::vector<PointR> p;
    auto run=[&](const char* name,CircleR c) {
        measure(name,[&]{return llround(circle_polygon_intersection_area(c,p)*1e6L);});
    };
    int n=12000;
    for (int i=0;i<n;++i) {
        Real t=2*acosl(-1)*i/n;
        p.push_back({cosl(t),sinl(t)});
    }
    run("inside 12000",{{},2});
    run("surround 12000",{{},0.5L});
    run("separate 12000",{{3,2},1});
    run("partial 12000",{{0.6L,0.1L},0.8L});
    for (int i=0;i<n;i+=2) p[i]=p[i]*2;
    run("star 12000",{{},1.5L});
    p={{-2,-1},{1,-1},{1,1},{-2,1}};
    run("rectangle 4",{{0.25L,0},1.1L});
    measure("two cuts 12000", [&]{
        Real sum=0;
        for (int i=0;i<n;++i) {
            auto z=segment_circle_intersection({-2,0},{2,0},{0,Real(i)/(2*n)},1);
            sum+=z.second.x-z.first.x;
        }
        return llround(sum*1e6L);
    });
}

static void polygon() {
    std::vector<PointR> p;
    std::vector<PointI> q;
    for (int i=-50000;i<50000;++i) {
        long long y=1LL*i*i;
        p.push_back({Real(i),Real(y)});
        q.push_back({i,y});
    }
    measure("area", [&]{return polygon_area2(p);});
    measure("centroid", [&]{auto c=polygon_centroid(p);return llround(c.x+c.y);});
    measure("convex real", [&]{return is_convex_polygon(p);});
    measure("convex integer", [&]{return is_convex_polygon(q);});
    measure("inside real", [&]{return int(point_in_polygon(p,{0,10000}));});
    measure("outside real", [&]{return int(point_in_polygon(p,{0,-1}));});
    measure("inside integer", [&]{return int(point_in_polygon(q,{0,10000}));});
    measure("outside integer", [&]{return int(point_in_polygon(q,{0,-1}));});
}

static void diameter() {
    std::vector<PointR> p;
    auto ring=[&](int n){
        p.clear();
        for(int i=0;i<n;++i){
            Real a=2*acosl(-1)*i/n;
            p.push_back({cosl(a),sinl(a)});
        }
    };
    auto span=[&]{return llround(convex_diameter(p)*1e6L);};
    ring(100000);
    measure("diameter circle 100k",span);
    for(auto& q:p)q.y*=2;
    measure("diameter ellipse 100k",span);
    for(int i=0;i<100000;++i){
        Real x=(i-50000)/50000.L;
        p[i]={x,x*x};
    }
    measure("diameter parabola 100k",span);
    auto path=[&](Real y){
        auto r=shortest_path_avoiding_convex_polygon(p,{-2,y},{2,y});
        return llround(r.distance*1e9L);
    };
    ring(4096);
    measure("direct 4096",[&]{return path(2);});
    measure("detour 4096",[&]{return path(0.25L);});
    ring(32768);
    measure("direct 32768",[&]{return path(2);});
    measure("detour 32768",[&]{return path(0.25L);});
    measure("symmetric 32768",[&]{return path(0);});
}

static void unions() {
    std::mt19937 rng(314159);
    std::vector<BoundingBoxR> p;
    auto run=[&](const char* label) {
        measure(label,[&]{
            auto m=axis_aligned_rectangle_union_measure(p);
            return m.area+m.perimeter;
        });
    };
    for(int i=0;i<20000;++i){
        Real x=rng(),y=rng(),w=rng()%1000000000+1;
        p.push_back({x,y,x+w,y+w,false});
    }
    run("squares 20k");
    measure("area 20k",[&]{return axis_aligned_rectangle_union_area(p);});
    measure("perimeter 20k",[&]{return axis_aligned_rectangle_union_perimeter(p);});
    for(auto& a:p){
        Real x=rng(),y=rng(),w=rng(),h=rng();
        a={x,y,x+w,y+h,false};
    }
    run("dense 20k");
    for(auto& a:p){
        Real x=rng()%256,y=rng()%256;
        a={x,y,x+1,y+1,false};
    }
    run("tiles 20k");
    for(auto& a:p)a={0,0,1,1,false};
    run("identical 20k");
    for(int i=0;i<20000;++i)p[i]={Real(i),Real(-i),Real(i+1),Real(1-i),false};
    run("staircase 20k");
}

static void crossings() {
    std::mt19937_64 rng(7823);
    constexpr int n=50000;
    std::vector<AxisAlignedSegmentI> s(n);
    auto run=[&](const char* name) {
        measure(name,[&]{return count_manhattan_segment_intersections(s);});
    };
    for (int i=0;i<n;++i) {
        PointI a{I64(rng()),I64(rng())},b=a;
        if (i%2) b.x=I64(rng()); else b.y=I64(rng());
        s[i]={a,b};
    }
    run("random 50k");
    for (int i=0;i<n;++i) {
        int x=rng()%256, y=rng()%256;
        if (i%2) s[i]={{x,y},{x+32,y}};
        else s[i]={{x,y+32},{x,y}};
    }
    run("grid 50k");
    for (int i=0;i<n;++i) {
        if (i%2) s[i]={{-n,i},{n,i}};
        else s[i]={{i,n},{i,-n}};
    }
    run("all pairs 50k");
    for (int i=0;i<n;i+=2) s[i]={{i,0},{i,-n}};
    run("separated 50k");
    for (int i=0;i<n;++i) s[i]={{-n,i},{n,i}};
    run("horizontal 50k");
    for (int i=0;i<n;++i) s[i]={{i,n},{i,-n}};
    run("vertical 50k");

    // Other users of the same sweep helpers.
    std::vector<PointI> points;
    std::vector<std::array<I64,4>> boxes;
    std::vector<BoundingBoxR> p;
    for (int i=0;i<20000;++i) {
        I64 x=rng()%100000, y=rng()%100000;
        points.push_back({x,y});
        boxes.push_back({x-500,y-500,x+500,y+500});
        p.push_back({Real(x),Real(y),Real(x+500),Real(y+500),false});
    }
    measure("range counts 20k",[&]{
        auto v=count_points_in_rectangles(points,boxes);
        return std::accumulate(v.begin(),v.end(),0LL);
    });
    measure("union 20k",[&]{
        auto m=axis_aligned_rectangle_union_measure(p);
        return m.area+m.perimeter;
    });
}

int main(int argc, char** argv) {
    if (argc == 2 && std::string(argv[1]) == "--crossings") { crossings(); return 0; }
    if (argc == 2 && std::string(argv[1]) == "--unions") { unions(); return 0; }
    if (argc == 2 && std::string(argv[1]) == "--diameter") { diameter(); return 0; }
    if (argc == 2 && std::string(argv[1]) == "--polygon") { polygon(); return 0; }
    if (argc == 2 && std::string(argv[1]) == "--clip") { clip(); return 0; }
    if (argc == 2 && std::string(argv[1]) == "--manhattan") { manhattan(); return 0; }
    if (argc == 2 && std::string(argv[1]) == "--circles") {
        circles();
        return 0;
    }
    if (argc == 2 && std::string(argv[1]) == "--overlap") {
        overlap();
        return 0;
    }
#ifndef GS_BENCH_SKIP_PACKING
    if (argc == 2 && std::string(argv[1]) == "--packing") {
        packing();
        return 0;
    }
#endif
    if (argc == 2 && std::string(argv[1]) == "--hulls") {
        hulls();
        return 0;
    }
    if (argc == 2 && std::string(argv[1]) == "--directions") {
        directions();
        return 0;
    }
    std::mt19937 rng(1812);
    std::vector<PointR> pts;
    auto pair = [&] {
        auto p = closest_pair(pts);
        return (Real(p.first) * pts.size() + p.second) + p.distance;
    };
    pts.assign(1024, {1, 1});
    measure("duplicates 1024", pair);
    pts.resize(2048, {1, 1});
    measure("duplicates 2048", pair);
    pts.resize(200000);
    for (auto& p : pts) p = {Real(rng()), Real(rng())};
    measure("closest pair 200k", pair);
    measure("distance 200k", [&] { return closest_pair_distance(pts); });
    for (int i = 0; i < 200000; ++i) pts[i] = {Real(i % 500), Real(i / 500)};
    measure("grid 200k", pair);
    for (int i = 0; i < 200000; ++i) pts[i] = {1, Real(i)};
    measure("vertical 200k", pair);
    for (int i = 0; i < 200000; ++i) pts[i] = {Real(i), Real(i)};
    measure("diagonal 200k", pair);

    std::vector<PointI> points;
    std::vector<std::array<long long, 4>> boxes;
    for (int i = 0; i < 200000; ++i) {
        points.push_back({I64(rng()), I64(rng())});
        long long x = rng(), y = rng(), r = rng() % 1000000000;
        boxes.push_back({x-r, y-r, x+r, y+r});
    }
    measure("rectangles 200k", [&] {
        auto counts = count_points_in_rectangles(points, boxes);
        return std::accumulate(counts.begin(), counts.end(), 0LL);
    });

    std::vector<std::array<I64, 3>> balls;
    std::vector<BoundingBoxR> regions;
    for (auto [a, b, c, d] : boxes) {
        balls.push_back({(a+c)/2, (b+d)/2, (c-a)/2});
        if (regions.size() < 20000) regions.push_back({Real(a), Real(b), Real(c), Real(d), false});
    }
    measure("Manhattan 200k", [&] {
        auto counts = count_points_in_manhattan_balls(points, balls);
        return std::accumulate(counts.begin(), counts.end(), 0LL);
    });
    measure("rectangle union 20k", [&] {
        auto result = axis_aligned_rectangle_union_measure(regions);
        return result.area + result.perimeter;
    });

    KdTree2D tree(points);
    measure("KD full search 200k", [&] {
        auto ids = tree.range_search(0, 1LL << 32, 0, 1LL << 32);
        return std::accumulate(ids.begin(), ids.end(), 0LL);
    });

    std::vector<PointR> hull;
    for (int i = -1024; i <= 1024; ++i) hull.push_back({2048.L * i, Real(i * i)});
    measure("minimum width 2049", [&] { return convex_polygon_minimum_width(hull); });
    measure("minimum area 2049", [&] { return minimum_area_bounding_rectangle(hull).area; });

    std::vector<PointR> a, b;
    for (int i = 0; i < 384; ++i) {
        a.push_back({Real(i), Real(i * i)});
        b.push_back({Real(i + 500), Real(i * i + i)});
    }
    measure("Minkowski sum 384+384", [&] { return polygon_area2(minkowski_sum_convex(a, b)); });
    measure("convex distance 384+384", [&] { return distance_between_convex_polygons(a, b); });

    points.resize(400);
    measure("triangle types 400", [&] {
        auto t = count_triangle_types(points);
        return t.acute + 3 * t.obtuse + 5 * t.right + 7 * t.degenerate;
    });
}
