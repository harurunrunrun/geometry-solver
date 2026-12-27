#include "solver.hpp"
#include <cassert>
#include <climits>
#include <random>

using namespace gs;

int main() {
    assert(parse_fixed_decimal("-922337203685477.5808")==LLONG_MIN);
    assert(parse_fixed_decimal("+922337203685477.58079")==LLONG_MAX);
    assert(parse_fixed_decimal("-9223372036854775808.99",0)==LLONG_MIN);
    assert(parse_fixed_decimal(".0000000000000000001",19)==1);
    assert(parse_fixed_decimal("-.9223372036854775808",19)==LLONG_MIN);
    assert(parse_fixed_decimal("0001.")==10000);
    assert(parse_fixed_decimal("-.12349")==-1234);
    assert(parse_fixed_decimal("-0.00",INT_MAX)==0);
    assert(parse_fixed_decimal("."+std::string(999,'0')+"7",1000)==7);
    for(auto s:{"922337203685477.5808","-922337203685477.5809","99999999999999999999999","922337203685478"}){
        try { parse_fixed_decimal(s); assert(false); }
        catch(const IntegerOverflow&) {}
    }
    try { parse_fixed_decimal("1",INT_MAX); assert(false); }
    catch(const IntegerOverflow&) {}
    for(auto s:{"","+",".","-.","3.14m","1.00000x","1..0","2e4"," 2"}){
        try { parse_fixed_decimal(s); assert(false); }
        catch(const std::invalid_argument&) {}
    }
    try { parse_fixed_decimal("1",-1); assert(false); }
    catch(const std::invalid_argument&) {}
    assert(count_lattice_points_in_circle_scaled(parse_fixed_decimal("-0.5"),
        parse_fixed_decimal("+0"),parse_fixed_decimal(".5"))==2);
    // Test signed centers, asymmetric offsets, grid tangencies and empty bands.
    std::mt19937 gen(721);
    for (int t = 0; t < 10000; ++t) {
        int s = 1 + gen()%11, r = gen()%34, lo = gen()%36;
        int a = int(gen()%61)-30, b = int(gen()%61)-30;
        int w = gen()%14, h = gen()%14;
        int circle = 0, ring = 0, rectangles = 0;
        for (int x = (a-r)/s-1; x <= (a+r)/s+1; ++x)
            for (int y = (b-r)/s-1; y <= (b+r)/s+1; ++y) {
                int u = x*s-a, v = y*s-b, d = u*u + v*v;
                circle += d <= r*r;
                ring += lo*lo <= d && d <= r*r;
                bool fits = true;
                for (int i : {-w, w}) for (int j : {-h, h})
                    fits &= (u+i)*(u+i) + (v+j)*(v+j) <= r*r;
                rectangles += fits;
            }
        assert(count_lattice_points_in_circle_scaled(a,b,r,s) == circle);
        assert(count_lattice_points_in_annulus_scaled(a,b,lo,r,s) == ring);
        assert(count_lattice_rectangles_in_circle_scaled(a,b,r,w,h,s) == rectangles);
    }
    for (int r = 0; r <= 80; ++r) {
        int n = 0;
        for (int i = -r; i <= r; ++i) for (int j = -r; j <= r; ++j) {
            int x = 2*std::abs(i)+1, y = 2*std::abs(j)+1;
            n += x*x+y*y <= 4*r*r;
        }
        assert(count_unit_squares_in_circle(r) == n);
    }
    // 10^12 = 2^12 * 5^12 has 4*(12+1) ordered, signed representations as x^2+y^2.
    assert(count_lattice_points_in_annulus_scaled(0,0,1000000,1000000,1) == 52);
    assert(count_lattice_points_in_annulus_scaled(0,0,5,5,1) == 12);
    assert(count_lattice_points_in_annulus_scaled(0,0,0,0) == 1);
    assert(count_lattice_points_in_circle_scaled(LLONG_MIN, LLONG_MAX, 1, 1) == 5);
    assert(count_lattice_points_in_circle_scaled(LLONG_MAX, LLONG_MAX, LLONG_MAX, LLONG_MAX) == 5);
    assert(count_lattice_points_in_annulus_scaled(0,0,LLONG_MAX,LLONG_MAX,LLONG_MAX) == 4);
    assert(count_lattice_rectangles_in_circle_scaled(0,0,LLONG_MAX,LLONG_MAX,1,LLONG_MAX) == 0);
    try { count_lattice_points_in_circle_scaled(1,2,3,0); assert(false); }
    catch (const std::invalid_argument&) {}
    try { count_lattice_rectangles_in_circle_scaled(1,2,3,0,-1); assert(false); }
    catch (const std::invalid_argument&) {}
    try { count_lattice_points_in_circle_scaled(0,0,LLONG_MAX,1); assert(false); }
    catch (const std::overflow_error&) {}
}
