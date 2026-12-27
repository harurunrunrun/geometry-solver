#include "solver.hpp"
#include <cassert>
#include <climits>
#include <random>
using namespace gs;
using Segment=std::pair<PtI,PtI>;

static bool same(PtI a,PtI b){return a.x==b.x&&a.y==b.y;}

// Consider every line through a pair, plus lines through only one location.
static I128 brute(const Vec<PtI>& p,const Vec<I64>& w){
    I128 best=0;
    for(auto a:p)for(auto b:p){
        I128 sum=0;
        for(size_t i=0;i<p.size();i++)
            if(same(a,b)?same(a,p[i]):!orient(a,b,p[i]))sum+=w[i];
        best=std::max(best,sum);
    }
    return best;
}

static bool overlap(I64 a,I64 b,I64 c,I64 d){
    return std::max(std::min(a,b),std::min(c,d))<=std::min(std::max(a,b),std::max(c,d));
}

// Connected components under collinear intersection, ignoring zero-length segments.
static int components(const Vec<Segment>& s){
    Vec<int> id;
    for(auto [a,b]:s)id.push_back(same(a,b)?-1:int(id.size()));
    for(size_t i=0;i<s.size();i++)for(size_t j=0;j<i;j++){
        if(id[i]<0||id[j]<0)continue;
        auto [a,b]=s[i];
        auto [c,d]=s[j];
        if(!orient(a,b,c)&&!orient(a,b,d)&&overlap(a.x,b.x,c.x,d.x)&&overlap(a.y,b.y,c.y,d.y)){
            int old=id[i];
            for(auto& k:id)if(k==old)k=id[j];
        }
    }
    std::set<int> groups(id.begin(),id.end());
    groups.erase(-1);
    return groups.size();
}

template<class F> void overflow(F run){
    try{run();assert(false);}catch(const IntegerOverflow&){}
}

int main(){
    constexpr I64 l=LLONG_MIN,h=LLONG_MAX;
    PtI a{l,l},b{h,h},c{h,l},d{l,h},o{};
    assert(maximum_weight_on_line({a,a},{5,-3})==2);
    assert(maximum_weight_on_line({{0,0},{0,0},{2,0},{0,1}},{5,-3,4,-7})==6);
    assert(maximum_weight_on_line({a,a,a},{h,h,l})==h-1);
    assert(maximum_weight_on_line({a,b,c,d,o},{3,4,7,9,-100})==16);
    assert(maximum_weight_on_line({a,b,o},{h,5,-10})==h);
    assert(maximum_weight_on_line({a,b,c},{l,l,l})==0);
    overflow([&]{maximum_weight_on_line({a,b},{1,h});});
    overflow([&]{maximum_weight_on_line({a,a},{1,h});});
    try{maximum_weight_on_line({a},{});assert(false);}catch(const std::invalid_argument&){}
    assert(minimum_collinear_segment_cover({{a,b},{o,a},{c,d},{d,c},{a,d},{a,c},{b,b}})==4);
    assert(minimum_collinear_segment_cover({{a,{h,h-1}},{{h,h-1},a},{a,{h-1,h}}})==2);
    assert(minimum_collinear_segment_cover({{{1,2},{1,4}},{{1,7},{1,5}},{{1,5},{1,4}}})==1);

    PolarDirectionCounterI t;
    assert(same(normalize_direction(a),{-1,-1}));
    assert(same(normalize_direction({l,0}),{-1,0}));
    assert(same(normalize_direction({l,h}),{l,h}));
    assert(same(normalize_direction(o),o));
    t.reset(Vec<PtI>{a,a,b,o,{0,l},{h,0},{l,0}});
    assert(t.distinct_direction_count()==5&&t.total_weight()==6);
    assert(t.direction_weight({-1,-1})==2&&t.direction_weight(o)==0);
    assert(t.count_clockwise_inclusive(b,a)==5);
    overflow([&]{t.reset(Vec<std::pair<PtI,I64>>{{a,h},{b,1}});});
    assert(t.total_weight()==6);
    t.reset(Vec<std::pair<PtI,I64>>{{a,h-1},{b,1},{o,1}});
    assert(t.count_counterclockwise_inclusive(a,b)==h);
    try{t.reset(Vec<std::pair<PtI,I64>>{{b,-1}});assert(false);}catch(const std::invalid_argument&){}
    Vec<PtI> sorted{{0,-1},{1,0},{0,0},{-1,0},{0,1}};
    sort_by_polar_angle(sorted);
    assert(same(sorted[0],o)&&sorted[1].x==1&&sorted[2].y==1&&sorted[3].x==-1&&sorted[4].y==-1);

    std::mt19937 gen(1883);
    I64 values[]={l,l+1,-1,0,1,h-1,h};
    for(int i=0;i<4000;i++){
        auto coord=[&](){return i%2?values[gen()%7]:I64(gen()%5)-2;};
        Vec<PtI> p;
        Vec<I64> w;
        Vec<Segment> s;
        int n=gen()%15;
        for(int j=0;j<n;j++){
            p.push_back({coord(),coord()});
            w.push_back(i%3?I64(gen()%17)-8:values[gen()%7]);
            s.emplace_back(p.back(),PtI{coord(),coord()});
        }
        auto expected=brute(p,w);
        if(expected>h)overflow([&]{maximum_weight_on_line(p,w);});
        else assert(maximum_weight_on_line(p,w)==expected);
        assert(minimum_collinear_segment_cover(s)==components(s));
    }

    Vec<PtI> rays{{1,0},{2,1},{1,1},{0,1},{-1,1},{-1,0},{-1,-1},{0,-1},{1,-1}};
    Vec<std::pair<PtI,I64>> entries;
    for(int i=0;i<9;i++)if(i%3){
        entries.push_back({rays[i],i});
        entries.push_back({rays[i]*2LL,1});
    }
    t.reset(entries);
    for(int i=0;i<9;i++)for(int j=0;j<9;j++){
        int count=0;
        for(int k=i;;k=(k+1)%9){
            if(k%3)count+=k+1;
            if(k==j)break;
        }
        assert(t.count_counterclockwise_inclusive(rays[i],rays[j]*5LL)==count);
        assert(t.count_clockwise_inclusive(rays[j],rays[i])==count);
    }
}
