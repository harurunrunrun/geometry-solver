#ifndef GS_SOLVER_HPP_INCLUDED
#define GS_SOLVER_HPP_INCLUDED
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <functional>
#include <tuple>
#include <numeric>
#include <set>
#include <map>
#include <iostream>
#include <limits>
#include <optional>
#include <queue>
#include <stdexcept>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>
#ifndef GS_USE_CPP_INT
#define GS_USE_CPP_INT 1
#endif
#if GS_USE_CPP_INT
#include <boost/multiprecision/cpp_int.hpp>
#endif
#ifndef GS_MAX_POINTS
#define GS_MAX_POINTS 16
#endif
#ifndef GS_MAX_CONSTRAINTS
#define GS_MAX_CONSTRAINTS 64
#endif
#ifndef GS_MAX_VARIABLES
#define GS_MAX_VARIABLES (2 * GS_MAX_POINTS)
#endif
#ifndef GS_MAX_CONSTRUCTIONS
#define GS_MAX_CONSTRUCTIONS GS_MAX_CONSTRAINTS
#endif
#ifndef GS_MAX_ROOT_INTERVALS
#define GS_MAX_ROOT_INTERVALS 64
#endif
#ifndef GS_ROOT_REFINE_STEPS
#define GS_ROOT_REFINE_STEPS 12
#endif
#ifndef GS_ENABLE_INTERVAL_CERTIFICATION
#define GS_ENABLE_INTERVAL_CERTIFICATION 1
#endif
#ifndef GS_ENABLE_SMALL_LINEAR_FAST_PATH
#define GS_ENABLE_SMALL_LINEAR_FAST_PATH 1
#endif
#ifndef GS_ENABLE_QUADRATIC_CANCELLATION
#define GS_ENABLE_QUADRATIC_CANCELLATION 1
#endif
#ifndef GS_QUADRATIC_SEMIDEFINITE_COMBINATION_MAX
#define GS_QUADRATIC_SEMIDEFINITE_COMBINATION_MAX 512
#endif
#ifndef GS_ENABLE_LEVENBERG_MARQUARDT
#define GS_ENABLE_LEVENBERG_MARQUARDT 1
#endif
#ifndef GS_LM_MAX_ITERATIONS
#define GS_LM_MAX_ITERATIONS 180
#endif
#ifndef GS_LM_STARTS
#define GS_LM_STARTS 96
#endif
#ifndef GS_LM_MAX_FREE_VARIABLES
#define GS_LM_MAX_FREE_VARIABLES 12
#endif
#ifndef GS_NUMERIC_CLUSTER_TOL
#define GS_NUMERIC_CLUSTER_TOL 1e-9L
#endif
#ifndef GS_MAX_RAW_POLYNOMIALS
#define GS_MAX_RAW_POLYNOMIALS (2 * GS_MAX_CONSTRAINTS)
#endif
#ifndef GS_OPTIMIZATION_ROOT_REFINE_STEPS
#if GS_USE_CPP_INT
#define GS_OPTIMIZATION_ROOT_REFINE_STEPS 80
#else
#define GS_OPTIMIZATION_ROOT_REFINE_STEPS 28
#endif
#endif
#ifndef GS_OPTIMIZATION_BOUNDARY_REFINE_STEPS
#if GS_USE_CPP_INT
#define GS_OPTIMIZATION_BOUNDARY_REFINE_STEPS 48
#else
#define GS_OPTIMIZATION_BOUNDARY_REFINE_STEPS 24
#endif
#endif
#ifndef GS_ENABLE_INTERVAL_BRANCH
#define GS_ENABLE_INTERVAL_BRANCH 1
#endif
#ifndef GS_INTERVAL_BRANCH_MAX_VARIABLES
#define GS_INTERVAL_BRANCH_MAX_VARIABLES 6
#endif
#ifndef GS_INTERVAL_BRANCH_MAX_NODES
#define GS_INTERVAL_BRANCH_MAX_NODES 50000
#endif
#ifndef GS_INTERVAL_BRANCH_MAX_DEPTH
#define GS_INTERVAL_BRANCH_MAX_DEPTH 72
#endif
#ifndef GS_INTERVAL_BRANCH_MIN_RELATIVE_WIDTH
#define GS_INTERVAL_BRANCH_MIN_RELATIVE_WIDTH 1e-12L
#endif
#ifndef GS_INTERVAL_ENUM_MAX_NODES
#define GS_INTERVAL_ENUM_MAX_NODES 120000
#endif
#ifndef GS_INTERVAL_ENUM_MAX_DEPTH
#define GS_INTERVAL_ENUM_MAX_DEPTH 96
#endif
#ifndef GS_INTERVAL_ENUM_MIN_RELATIVE_WIDTH
#define GS_INTERVAL_ENUM_MIN_RELATIVE_WIDTH 1e-14L
#endif
#ifndef GS_INTERVAL_OPT_MAX_NODES
#define GS_INTERVAL_OPT_MAX_NODES 160000
#endif
#ifndef GS_INTERVAL_OPT_MAX_DEPTH
#define GS_INTERVAL_OPT_MAX_DEPTH 96
#endif
#ifndef GS_INTERVAL_OPT_ABS_GAP
#define GS_INTERVAL_OPT_ABS_GAP 1e-8L
#endif
#ifndef GS_INTERVAL_OPT_REL_GAP
#define GS_INTERVAL_OPT_REL_GAP 1e-8L
#endif
#ifndef GS_INTERVAL_SPLIT_OVERLAP
#define GS_INTERVAL_SPLIT_OVERLAP 1e-6L
#endif
#ifndef GS_ENABLE_KKT_OPTIMIZATION
#define GS_ENABLE_KKT_OPTIMIZATION 1
#endif
#ifndef GS_KKT_MAX_ACTIVE_SETS
#define GS_KKT_MAX_ACTIVE_SETS 192
#endif
#ifndef GS_KKT_MAX_CLOSED_INEQUALITIES
#define GS_KKT_MAX_CLOSED_INEQUALITIES 6
#endif
#ifndef GS_KKT_STARTS
#define GS_KKT_STARTS 40
#endif
#ifndef GS_BOUND_PROPAGATION_ITERATIONS
#define GS_BOUND_PROPAGATION_ITERATIONS 32
#endif
#ifndef GS_ENABLE_FRITZ_JOHN_OPTIMIZATION
#define GS_ENABLE_FRITZ_JOHN_OPTIMIZATION 1
#endif
#ifndef GS_FJ_MAX_ACTIVE_SETS
#define GS_FJ_MAX_ACTIVE_SETS 256
#endif
#ifndef GS_FJ_STARTS
#define GS_FJ_STARTS 48
#endif
#ifndef GS_ENABLE_EXACT_LINEAR_PROGRAM
#define GS_ENABLE_EXACT_LINEAR_PROGRAM 1
#endif
#ifndef GS_EXACT_LP_MAX_ROWS
#define GS_EXACT_LP_MAX_ROWS 160
#endif
#ifndef GS_EXACT_LP_MAX_COLUMNS
#define GS_EXACT_LP_MAX_COLUMNS 192
#endif
#ifndef GS_ENABLE_EXACT_CONVEX_QP
#define GS_ENABLE_EXACT_CONVEX_QP 1
#endif
#ifndef GS_EXACT_QP_MAX_INEQUALITIES
#define GS_EXACT_QP_MAX_INEQUALITIES 14
#endif
#ifndef GS_EXACT_QP_MAX_ACTIVE_SETS
#define GS_EXACT_QP_MAX_ACTIVE_SETS 20000
#endif
#ifndef GS_ENABLE_ELLIPSOID_QUADRATIC_OPTIMIZATION
#define GS_ENABLE_ELLIPSOID_QUADRATIC_OPTIMIZATION 1
#endif
#ifndef GS_ELLIPSOID_QUADRATIC_MAX_VARIABLES
#define GS_ELLIPSOID_QUADRATIC_MAX_VARIABLES 7
#endif
#ifndef GS_ENABLE_GENERAL_ELLIPSOID_QUADRATIC_OPTIMIZATION
#define GS_ENABLE_GENERAL_ELLIPSOID_QUADRATIC_OPTIMIZATION 1
#endif
#ifndef GS_GENERAL_ELLIPSOID_MAX_VARIABLES
#define GS_GENERAL_ELLIPSOID_MAX_VARIABLES 5
#endif
#ifndef GS_GENERAL_ELLIPSOID_ROOT_REFINE_STEPS
#if GS_USE_CPP_INT
#define GS_GENERAL_ELLIPSOID_ROOT_REFINE_STEPS 72
#else
#define GS_GENERAL_ELLIPSOID_ROOT_REFINE_STEPS 4
#endif
#endif
namespace gs{
using std::min,std::max,std::pair,std::nullopt,std::fabs;
using BadArg=std::invalid_argument;using DomainErr=std::domain_error;
using I64=long long;using U64=unsigned long long;using I128=__int128;using U128=__uint128_t;
template<class T>using Lim=std::numeric_limits<T>;
template<class T>using Opt=std::optional<T>;
template<class T,std::size_t N>using Arr=std::array<T,N>;
template<class T>using Vec=std::vector<T>;
using Real=long double;struct IntegerOverflow:std::overflow_error{IntegerOverflow():std::overflow_error("integer overflow"){}};
#if GS_USE_CPP_INT
using Integer=boost::multiprecision::cpp_int;
#else
struct Ci{I128 value{0};Ci()=default;
template<class T,class=std::enable_if_t<std::is_integral_v<T>>>Ci(T v):value(I128(v)){}explicit operator I128()const{return value;}
static Ci from(I128 v){Ci r;r.value=v;return r;}
friend Ci operator+(Ci a,Ci b){I128 r;if(__builtin_add_overflow(a.value,b.value,&r))throw IntegerOverflow();return from(r);}
friend Ci operator-(Ci a,Ci b){I128 r;if(__builtin_sub_overflow(a.value,b.value,&r))throw IntegerOverflow();return from(r);}
friend Ci operator*(Ci a,Ci b){I128 r;if(__builtin_mul_overflow(a.value,b.value,&r))throw IntegerOverflow();return from(r);}
friend Ci operator/(Ci a,Ci b){if(!b.value)throw DomainErr("integer division by zero");constexpr I128 mn=Lim<I128>::min();if(a.value==mn&&b.value==-1)throw IntegerOverflow();return from(a.value/b.value);}
friend Ci operator%(Ci a,Ci b){if(!b.value)throw DomainErr("integer modulo by zero");constexpr I128 mn=Lim<I128>::min();if(a.value==mn&&b.value==-1)return from(0);return from(a.value%b.value);}
friend Ci operator-(Ci a){I128 r;if(__builtin_sub_overflow((I128)0,a.value,&r))throw IntegerOverflow();return from(r);}
friend Ci operator<<(Ci a,int b){if(b<0||b>=127)throw IntegerOverflow();if(!a.value)return a;I128 r;if(__builtin_mul_overflow(a.value,(I128)((U128)1<<b),&r))throw IntegerOverflow();return from(r);}
friend Ci operator>>(Ci a,int b){if(b<0||b>=128)throw IntegerOverflow();return from(a.value>>b);}Ci&operator+=(Ci b){return*this=*this+b;}Ci&operator-=(Ci b){return*this=*this-b;}Ci&operator*=(Ci b){return*this=*this*b;}
Ci&operator/=(Ci b){return*this=*this/b;}Ci&operator%=(Ci b){return*this=*this%b;}Ci&operator++(){return*this+=1;}Ci operator++(int){auto r=*this;++*this;return r;}Ci&operator--(){return*this-=1;}Ci operator--(int){auto r=*this;--*this;return r;
}
friend bool operator==(Ci a,Ci b){return a.value==b.value;}
friend bool operator!=(Ci a,Ci b){return a.value!=b.value;}
friend bool operator<(Ci a,Ci b){return a.value<b.value;}
friend bool operator>(Ci a,Ci b){return a.value>b.value;}
friend bool operator<=(Ci a,Ci b){return a.value<=b.value;}
friend bool operator>=(Ci a,Ci b){return a.value>=b.value;}};using Integer=Ci;
#endif
inline Integer integer_abs(Integer x){return x<0?-x:x;}
inline Integer integer_gcd(Integer a,Integer b){if(a==1||b==1)return 1;while(b!=0){Integer r=a%b;a=std::move(b);b=std::move(r);}return a<0?-a:a;}
inline int integer_sign(const Integer&x){return(x>0)-(x<0);}
inline Real integer_to_real(const Integer&x){
#if GS_USE_CPP_INT
return x.convert_to<Real>();
#else
return Real(I128(x));
#endif
}
struct Rational{Integer num{0};Integer den{1};Rational()=default;Rational(I64 v):num(v),den(1){}Rational(Integer n,Integer d):num(std::move(n)),den(std::move(d)){normalize();}
void normalize(){if(den==1)return;if(den==0)throw DomainErr("Rational denominator is zero");if(den<0){num=-num;den=-den;}if(num==0){den=1;return;}Integer g=integer_gcd(num,den);if(g!=1){num/=g;den/=g;}}
bool is_zero()const{return num==0;}
int sign()const{return integer_sign(num);}
Real to_real()const{if(is_zero())return 0;Real n=integer_to_real(num);return den==1?n:n/integer_to_real(den);}
private:
static Rational reduced(Integer n,Integer d){Rational r;if(d<0){n=-n;d=-d;}r.num=std::move(n);r.den=std::move(d);return r;}
// After addition only a factor of gcd(a.den,b.den) can remain common.
static Rational sum(const Rational&a,const Rational&b,bool sub){
	if(b.is_zero())return a;
	if(a.is_zero())return sub?-b:b;
	if(a.den==b.den){
		if(sub)return Rational(a.num-b.num,a.den);
		return Rational(a.num+b.num,a.den);
	}
	Integer g=integer_gcd(a.den,b.den),ad=a.den/g,bd=b.den/g;
	Integer n=a.num*bd;
	if(sub)n-=b.num*ad;else n+=b.num*ad;
	Integer h=integer_gcd(n,g);
	return reduced(n/h,ad*(b.den/h));
}
public:
friend Rational operator+(const Rational&a,const Rational&b){return sum(a,b,false);}
friend Rational operator-(const Rational&a,const Rational&b){return sum(a,b,true);}
friend Rational operator*(const Rational&a,const Rational&b){if(a.is_zero()||b.is_zero())return{};if(a.den==1&&b.den==1)return Rational(a.num*b.num,1);Integer g=integer_gcd(a.num,b.den),h=integer_gcd(b.num,a.den);
return reduced((a.num/g)*(b.num/h),(a.den/h)*(b.den/g));}
friend Rational operator/(const Rational&a,const Rational&b){if(b.is_zero())throw DomainErr("Division by zero Rational");if(a.is_zero())return{};if(a.den==1&&b.den==1)return Rational(a.num,b.num);
Integer g=integer_gcd(a.num,b.num),h=integer_gcd(b.den,a.den);return reduced((a.num/g)*(b.den/h),(a.den/h)*(b.num/g));}Rational operator-()const{return reduced(-num,den);}Rational&operator+=(const Rational&ey){return*this=*this+ey;}
Rational&operator-=(const Rational&ey){return*this=*this-ey;}Rational&operator*=(const Rational&ey){return*this=*this*ey;}Rational&operator/=(const Rational&ey){return*this=*this/ey;}
friend bool operator==(const Rational&a,const Rational&b){return a.num==b.num&&a.den==b.den;}
friend bool operator!=(const Rational&a,const Rational&b){return!(a==b);}
friend bool operator<(const Rational&a,const Rational&b){return a.num*b.den<b.num*a.den;}
friend bool operator>(const Rational&a,const Rational&b){return b<a;}
friend bool operator<=(const Rational&a,const Rational&b){return!(b<a);}
friend bool operator>=(const Rational&a,const Rational&b){return!(a<b);}};using Rat=Rational;
inline std::string integer_to_string(const Integer&x){
#if GS_USE_CPP_INT
return x.convert_to<std::string>();
#else
if(x==0)return "0";I128 raw=I128(x);bool neg=raw<0;U128 u=neg?(U128)(-(raw+1))+1:(U128)raw;std::string s;while(u>0){s.push_back(char('0'+u%10));u/=10;}if(neg)s.push_back('-');std::reverse(s.begin(),s.end());return s;
#endif
}
inline std::ostream&operator<<(std::ostream&os,const Rat&r){os<<integer_to_string(r.num);if(r.den!=1)os<<'/'<<integer_to_string(r.den);return os;}
inline Rat rational_abs(const Rat&x){return x.sign()<0?-x:x;}
inline Integer integer_sqrt_floor(const Integer&n){if(n<0)throw DomainErr("integer square root of negative value");if(n<2)return n;Integer x=n;Integer y=(x+1)/2;while(y<x){x=y;y=(x+n/x)/2;}return x;}
inline Opt<Rat>rational_sqrt_exact(const Rat&x){if(x.sign()<0)return nullopt;Integer a=integer_sqrt_floor(x.num);Integer b=integer_sqrt_floor(x.den);if(a*a!=x.num||b*b!=x.den)return nullopt;return Rat(a,b);}
inline Opt<pair<Rat,Rat>>rational_sqrt_enclosure(const Rat&x){if(x.sign()<0)return nullopt;if(auto exact=rational_sqrt_exact(x))return pair{*exact,*exact};
#if GS_USE_CPP_INT
constexpr int ip=48;Integer ac=Integer(1)<<ip;Integer hp=x.num*ac*ac;Integer j5=hp/x.den;Integer gg=integer_sqrt_floor(j5);Rat lower(gg,ac);Rat upper(gg+1,ac);return pair{lower,upper};
#else
return nullopt;
#endif
}
inline Opt<Rat>rational_reconstruct(Real x,I64 max_denominator=1000000,Real tolerance=1e-12L){if(!std::isfinite(x)||fabs(x)>1e12L)return nullopt;bool negative=x<0;x=fabs(x);I64 h0=0,h1=1,k0=1,k1=0;Real value=x;for(int iteration=0;iteration<48;
++iteration){Real af=std::floor(value);if(af>Real(Lim<I64>::max()/4))break;I64 a=I64(af);I128 hn=(I128)a*h1+h0,kn=(I128)a*k1+k0;if(kn<=0||kn>max_denominator||hn>Lim<I64>::max())break;I64 h2=(I64)hn,k2=(I64)kn;
Real candidate=Real(h2)/k2;if(fabs(candidate-x)<=tolerance*(1+fabs(x)))return Rat(negative?-h2:h2,k2);h0=h1;h1=h2;k0=k1;k1=k2;Real fraction=value-af;if(fabs(fraction)<=Lim<Real>::epsilon())break;value=1/fraction;}
if(k1>0){Real candidate=Real(h1)/k1;if(fabs(candidate-x)<=tolerance*(1+fabs(x)))return Rat(negative?-h1:h1,k1);}return nullopt;}
template<class T>struct Vec2{T x{};T y{};
friend Vec2 operator+(const Vec2&a,const Vec2&b){return{a.x+b.x,a.y+b.y};}
friend Vec2 operator-(const Vec2&a,const Vec2&b){return{a.x-b.x,a.y-b.y};}
friend Vec2 operator*(const Vec2&a,const T&k){return{a.x*k,a.y*k};}
friend Vec2 operator/(const Vec2&a,const T&k){return{a.x/k,a.y/k};}};
template<class T>inline T dot(const Vec2<T>&a,const Vec2<T>&b){return a.x*b.x+a.y*b.y;}
template<class T>inline T cross(const Vec2<T>&a,const Vec2<T>&b){return a.x*b.y-a.y*b.x;}
template<class T>inline T norm2(const Vec2<T>&a){return dot(a,a);}
template<class T>inline T distance2(const Vec2<T>&a,const Vec2<T>&b){return norm2(a-b);}
template<class T>inline T circle_power(const Vec2<T>&p,const Vec2<T>&center,const T&rad2){return distance2(p,center)-rad2;}using PointR=Vec2<Real>;using PtR=PointR;
using PointI=Vec2<I64>;using PtI=PointI;
inline pair<int,U128>f4a(I128 a,I128 b){if(!a||!b)return{0,0};int sign=(a<0)^(b<0)?-1:1;auto magnitude=[](I128 v){return v<0?(U128)(-(v+1))+1:(U128)v;};return{sign,magnitude(a)*magnitude(b)};}
inline int f4b(pair<int,U128>a,pair<int,U128>b){if(!a.first)return b.first;if(!b.first)return a.first;if(a.first==b.first)return a.first;if(a.second==b.second)return 0;return a.second>b.second?a.first:b.first;}
namespace detail{
inline I128 det(PtI a,PtI b){return I128(a.x)*b.y-I128(a.y)*b.x;}
inline int edge_cross(PtI a,PtI b,PtI c,PtI d){
  return f4b(f4a(I128(b.x)-a.x,I128(d.y)-c.y),f4a(I128(a.y)-b.y,I128(d.x)-c.x));
}
inline Real edge_cross(PtR a,PtR b,PtR c,PtR d){return cross(b-a,d-c);}
}
inline int orient(const PtI&a,const PtI&b,const PtI&c){using detail::det;
  I128 x=det(a,b),y=det(a,c),z;
  if(__builtin_add_overflow(x,det(b,c),&z))return x>0?1:-1;
  return (z>y)-(z<y);
}
inline bool on_segment(const PtI&p,const PtI&a,const PtI&b){if(orient(a,b,p)!=0)return false;return min(a.x,b.x)<=p.x&&p.x<=max(a.x,b.x)&&min(a.y,b.y)<=p.y&&p.y<=max(a.y,b.y);}
inline bool segments_intersect(const PtI&a,const PtI&b,const PtI&c,const PtI&d){int k4=orient(a,b,c),k3=orient(a,b,d);int k1=orient(c,d,a),k0=orient(c,d,b);if(k4==0&&on_segment(c,a,b))return true;if(k3==0&&on_segment(d,a,b))return true;
if(k1==0&&on_segment(a,c,d))return true;if(k0==0&&on_segment(b,c,d))return true;return k4*k3<0&&k1*k0<0;}
enum class IntersectionKind:uint8_t{None,One,Two,Infinite,Degenerate};using Ik=IntersectionKind;
template<class T>struct IntersectionResult{Ik kind{Ik::None};T first{};T second{};};
inline Real sqr(Real x){return x*x;}
inline IntersectionResult<PtR>line_line_intersection(const PtR&a,const PtR&b,const PtR&c,const PtR&d,Real eps=1e-18L){PtR u=b-a,v=d-c;Real det=cross(u,v);Real ac=std::sqrt(max<Real>(0,norm2(u)*norm2(v)));
if(norm2(u)<=eps||norm2(v)<=eps)return{Ik::Degenerate,{},{}};if(fabs(det)<=eps*(1+ac)){if(fabs(cross(c-a,u))<=eps*(1+std::sqrt(norm2(c-a)*norm2(u))))return{Ik::Infinite,{},{}};return{Ik::None,{},{}};}Real t=cross(c-a,v)/det;PtR p=a+u*t;
return{Ik::One,p,p};}
inline IntersectionResult<PtR>line_circle_intersection(const PtR&a,const PtR&b,const PtR&o,Real g8,Real eps=1e-18L){PtR d=b-a;Real A=norm2(d);if(A<=eps)return{Ik::Degenerate,{},{}};PtR f=a-o;Real B=2*dot(f,d);Real C=norm2(f)-g8;
Real js=B*B-4*A*C;Real ac=B*B+fabs(4*A*C)+1;if(js<-eps*ac)return{Ik::None,{},{}};if(fabs(js)<=eps*ac){Real t=-B/(2*A);PtR p=a+d*t;return{Ik::One,p,p};}Real d8=std::sqrt(max<Real>(0,js));Real t1=(-B-d8)/(2*A);Real t2=(-B+d8)/(2*A);
return{Ik::Two,a+d*t1,a+d*t2};}
inline IntersectionResult<PtR>circle_circle_intersection(const PtR&o1,Real ij,const PtR&o2,Real j4,Real eps=1e-18L){if(ij<0||j4<0)return{Ik::Degenerate,{},{}};PtR jk=o2-o1;Real d2=norm2(jk);
if(d2<=eps){if(fabs(ij-j4)<=eps*(1+fabs(ij)+fabs(j4)))return{Ik::Infinite,{},{}};return{Ik::None,{},{}};}Real d=std::sqrt(d2);Real r1=std::sqrt(max<Real>(0,ij));Real r2=std::sqrt(max<Real>(0,j4));
if(d>r1+r2+eps*(1+d+r1+r2))return{Ik::None,{},{}};if(d+min(r1,r2)+eps*(1+d+r1+r2)<max(r1,r2))return{Ik::None,{},{}};Real x=(d2+ij-j4)/(2*d);Real h2=ij-x*x;Real ac=ij+x*x+1;if(h2<-eps*ac)return{Ik::None,{},{}};PtR jl=jk/d;
PtR dg=o1+jl*x;if(fabs(h2)<=eps*ac)return{Ik::One,dg,dg};Real h=std::sqrt(max<Real>(0,h2));PtR jx{-jl.y,jl.x};return{Ik::Two,dg+jx*h,dg-jx*h};}
static constexpr uint16_t INVALID_ID=0xffff;static constexpr int16_t INVALID_VAR=-1;
struct PointId{uint16_t value{INVALID_ID};};using Pid=PointId;
struct ConstraintId{uint16_t value{INVALID_ID};};using Cid=ConstraintId;
struct ConstructionId{uint16_t value{INVALID_ID};};using Kid=ConstructionId;
inline bool valid(Pid p){return p.value!=INVALID_ID;}
struct PointValue{Real x{0};Real y{0};bool exact{false};Rat x_exact{};Rat y_exact{};};
enum class SolveStatus:uint8_t{ExactRational,DerivedValue,VerifiedNumeric,MultipleSolutionsSameValue,MultipleValues,Underdetermined,FrameDependent,Infeasible,BranchLimit,NumericallyUncertain,OverflowRisk,Unsupported,Unbounded,OptimumNotAttained,CertifiedAlgebraic};using St=SolveStatus;
template<class T>struct SolveResult{St status{St::Unsupported};T value{};Real error_bound{0};uint16_t solution_count{0};int16_t local_dimension{-1};bool feasibility_certified{false};bool solution_set_complete{false};};
template<class T>struct SolutionSetResult{St status{St::Unsupported};Vec<T>values;Real error_bound{0};int16_t local_dimension{-1};bool feasibility_certified{false};bool solution_set_complete{false};};
struct OptimizationResult{St status{St::Unsupported};Real value{0};Real lower_bound{0};Real upper_bound{0};Real error_bound{0};uint16_t candidate_count{0};int16_t local_dimension{-1};bool feasibility_certified{false};
bool optimality_certified{false};bool attained{false};};using OptRes=OptimizationResult;
template<int N>struct AffineExpr{Rat constant{};Arr<Rat,N>coefficient{};static AffineExpr constant_expr(const Rat&c){AffineExpr r;r.constant=c;return r;}
static AffineExpr variable_expr(int var){AffineExpr r;r.coefficient[var]=Rat(1);return r;}};
template<int N>using Aff=AffineExpr<N>;
template<int N>inline Aff<N>operator+(const Aff<N>&a,const Aff<N>&b){Aff<N>r;r.constant=a.constant+b.constant;for(int i=0;i<N;++i)r.coefficient[i]=a.coefficient[i]+b.coefficient[i];return r;}
template<int N>inline Aff<N>operator-(const Aff<N>&a,const Aff<N>&b){Aff<N>r;r.constant=a.constant-b.constant;for(int i=0;i<N;++i)r.coefficient[i]=a.coefficient[i]-b.coefficient[i];return r;}
template<int N>inline Aff<N>operator*(const Aff<N>&a,const Rat&k){Aff<N>r;r.constant=a.constant*k;for(int i=0;i<N;++i)r.coefficient[i]=a.coefficient[i]*k;return r;}
template<int N>struct QuadPoly{static constexpr int QUAD_COUNT=N*(N+1)/2;Rat constant{};Arr<Rat,N>linear{};Arr<Rat,QUAD_COUNT>quadratic{};static constexpr int qindex(int i,int j){if(i>j)std::swap(i,j);return i*N-i*(i-1)/2+(j-i);}
static QuadPoly constant_poly(const Rat&c){QuadPoly r;r.constant=c;return r;}
static QuadPoly variable_poly(int var){QuadPoly r;r.linear[var]=Rat(1);return r;}
bool is_constant(int variable_count=N)const{for(int i=0;
i<variable_count;++i)if(!linear[i].is_zero())return false;return is_linear(variable_count);}
bool is_linear(int variable_count=N)const{for(int i=0;i<variable_count;++i)for(int j=i;j<variable_count;++j)if(!quadratic[qindex(i,j)].is_zero())return false;return true;}
Rat q(int i,int j)const{return quadratic[qindex(i,j)];}
Rat&q(int i,int j){return quadratic[qindex(i,j)];}
Real evaluate(const Arr<Real,N>&x,int variable_count=N)const{Real v=constant.to_real();for(int i=0;i<variable_count;++i)v+=linear[i].to_real()*x[i];for(int i=0;i<variable_count;++i)for(int j=i;j<variable_count;++j)v+=q(i,j).to_real()*x[i]*x[j];
return v;}
Rat evaluate_exact(const Arr<Rat,N>&x,int variable_count=N)const{Rat v=constant;for(int i=0;i<variable_count;++i)if(!linear[i].is_zero())v+=linear[i]*x[i];
for(int i=0;i<variable_count;++i)for(int j=i;j<variable_count;++j)if(const auto&c=quadratic[qindex(i,j)];!c.is_zero())v+=c*x[i]*x[j];return v;}};
template<int N>using Qp=QuadPoly<N>;
template<int N>inline Qp<N>operator+(const Qp<N>&a,const Qp<N>&b){Qp<N>r;r.constant=a.constant+b.constant;for(int i=0;i<N;++i)if(!a.linear[i].is_zero()||!b.linear[i].is_zero())r.linear[i]=a.linear[i]+b.linear[i];for(int i=0;i<Qp<N>::QUAD_COUNT;
++i)if(!a.quadratic[i].is_zero()||!b.quadratic[i].is_zero())r.quadratic[i]=a.quadratic[i]+b.quadratic[i];return r;}
template<int N>inline Qp<N>operator-(const Qp<N>&a,const Qp<N>&b){Qp<N>r;r.constant=a.constant-b.constant;for(int i=0;i<N;++i)if(!a.linear[i].is_zero()||!b.linear[i].is_zero())r.linear[i]=a.linear[i]-b.linear[i];for(int i=0;i<Qp<N>::QUAD_COUNT;
++i)if(!a.quadratic[i].is_zero()||!b.quadratic[i].is_zero())r.quadratic[i]=a.quadratic[i]-b.quadratic[i];return r;}
template<int N>inline Qp<N>operator*(const Qp<N>&a,const Rat&k){Qp<N>r;r.constant=a.constant*k;for(int i=0;i<N;++i)if(!a.linear[i].is_zero())r.linear[i]=a.linear[i]*k;
for(int i=0;i<Qp<N>::QUAD_COUNT;++i)if(!a.quadratic[i].is_zero())r.quadratic[i]=a.quadratic[i]*k;return r;}
template<int N>inline Qp<N>affine_product(const Aff<N>&a,const Aff<N>&b){Qp<N>r;r.constant=a.constant*b.constant;for(int i=0;i<N;++i)r.linear[i]=a.coefficient[i]*b.constant+b.coefficient[i]*a.constant;
for(int i=0;i<N;++i)if(!a.coefficient[i].is_zero())for(int j=0;j<N;++j)if(!b.coefficient[j].is_zero())r.q(i,j)+=a.coefficient[i]*b.coefficient[j];return r;}
struct Interval{Real lower{0};Real upper{0};Interval()=default;explicit Interval(Real value):lower(value),upper(value){}Interval(Real lo,Real hi):lower(min(lo,hi)),upper(max(lo,hi)){}
Real midpoint()const{return(lower+upper)/2;}
Real radius()const{return(upper-lower)/2;}
bool contains(Real value)const{return lower<=value&&value<=upper;}
bool interior_contains(const Interval&ey)const{return lower<ey.lower&&ey.upper<upper;}};using Iv=Interval;
inline Real interval_down(Real value){return std::nextafter(value,-Lim<Real>::infinity());}
inline Real interval_up(Real value){return std::nextafter(value,Lim<Real>::infinity());}
inline Iv operator+(const Iv&a,const Iv&b){return{interval_down(a.lower+b.lower),interval_up(a.upper+b.upper)};}
inline Iv operator-(const Iv&a,const Iv&b){return{interval_down(a.lower-b.upper),interval_up(a.upper-b.lower)};}
inline Iv operator-(const Iv&a){return{interval_down(-a.upper),interval_up(-a.lower)};}
inline Iv operator*(const Iv&a,const Iv&b){Real p[4]{a.lower*b.lower,a.lower*b.upper,a.upper*b.lower,a.upper*b.upper};auto[lo,hi]=std::minmax_element(std::begin(p),std::end(p));return{interval_down(*lo),interval_up(*hi)};}
inline Iv operator*(const Iv&a,Real b){return a*Iv(b);}
inline Iv operator*(Real a,const Iv&b){return Iv(a)*b;}
inline Iv interval_square(const Iv&x){if(x.lower<=0&&0<=x.upper){Real hi=max(x.lower*x.lower,x.upper*x.upper);return{0,interval_up(hi)};}Real a=x.lower*x.lower,b=x.upper*x.upper;
return{interval_down(min(a,b)),interval_up(max(a,b))};}
template<int N>inline Iv evaluate_interval(const Qp<N>&p,const Arr<Iv,N>&x,int nvar){Iv value(p.constant.to_real());for(int i=0;i<nvar;++i)value=value+x[i]*p.linear[i].to_real();
for(int i=0;i<nvar;++i){value=value+interval_square(x[i])*p.q(i,i).to_real();for(int j=i+1;j<nvar;++j)value=value+(x[i]*x[j])*p.q(i,j).to_real();}return value;}
inline Iv fd(Real quadratic,Real linear,const Iv&x){auto evaluate=[&](Real value){return std::fma(quadratic,value*value,linear*value);};Real first=evaluate(x.lower),second=evaluate(x.upper);
Real lo=min(first,second),hi=max(first,second);if(quadratic!=0){Real f5=-linear/(2*quadratic);if(x.lower<=f5&&f5<=x.upper){Real value=evaluate(f5);lo=min(lo,value);hi=max(hi,value);}}return{interval_down(lo),interval_up(hi)};
}
template<int N>inline Iv f4d(const Qp<N>&p,const Arr<Iv,N>&x,int nvar){Iv value(p.constant.to_real());for(int i=0;i<nvar;++i)value=value+fd(p.q(i,i).to_real(),p.linear[i].to_real(),x[i]);
for(int i=0;i<nvar;++i)for(int j=i+1;j<nvar;++j)value=value+(x[i]*x[j])*p.q(i,j).to_real();return value;}
template<int N>inline Real fe(const Qp<N>&p,const Arr<Real,N>&x,int nvar){Real ac=1+fabs(p.constant.to_real());for(int i=0;i<nvar;++i)ac+=fabs(p.linear[i].to_real()*x[i]);
for(int i=0;i<nvar;++i)for(int j=i;j<nvar;++j)ac+=fabs(p.q(i,j).to_real()*x[i]*x[j]);return ac;}
template<int N>inline Arr<Real,N>f10(const Qp<N>&p,const Arr<Real,N>&x,int nvar){Arr<Real,N>gradient{};for(int i=0;i<nvar;++i){gradient[i]=p.linear[i].to_real()+2*p.q(i,i).to_real()*x[i];
for(int j=0;j<nvar;++j)if(j!=i)gradient[i]+=p.q(i,j).to_real()*x[j];}return gradient;}
template<int N>inline Arr<Iv,N>ff(const Qp<N>&p,const Arr<Iv,N>&x,int nvar){Arr<Iv,N>gradient{};for(int i=0;i<nvar;++i){gradient[i]=Iv(p.linear[i].to_real())+x[i]*(2*p.q(i,i).to_real());
for(int j=0;j<nvar;++j)if(j!=i)gradient[i]=gradient[i]+x[j]*p.q(i,j).to_real();}return gradient;}
inline bool f11(Vec<Vec<Real>>a,Vec<Real>b,Vec<Real>&sol,Real d9=1e-24L){int n=int(a.size());if(n==0||int(b.size())!=n)return false;for(const auto&row:a)if(int(row.size())!=n)return false;Real fj=1;
for(const auto&row:a)for(Real value:row)fj=max(fj,fabs(value));for(int col=0;col<n;++col){int bn=col;for(int row=col+1;row<n;++row)if(fabs(a[row][col])>fabs(a[bn][col]))bn=row;if(fabs(a[bn][col])<=d9*fj)return false;std::swap(a[bn],a[col]);
std::swap(b[bn],b[col]);Real c5=1/a[col][col];for(int j=col;j<n;++j)a[col][j]*=c5;b[col]*=c5;for(int row=0;row<n;++row)if(row!=col){Real ec=a[row][col];if(ec==0)continue;for(int j=col;j<n;++j)a[row][j]-=ec*a[col][j];b[row]-=ec*b[col];}}
sol=std::move(b);return true;}
inline bool f12(const Vec<Vec<Real>>&mtx,Vec<Vec<Real>>&c5){int n=int(mtx.size());c5.assign(n,Vec<Real>(n));for(int c3=0;c3<n;++c3){Vec<Real>rhs(n);rhs[c3]=1;Vec<Real>je;if(!f11(mtx,rhs,je))return false;
for(int row=0;row<n;++row)c5[row][c3]=je[row];}return true;}
inline int f13(Vec<Vec<Real>>mtx,int cq,Real d9=1e-12L){int dj=int(mtx.size());if(dj==0||cq==0)return 0;Real ac=1;for(const auto&row:mtx)for(int col=0;col<cq;++col)ac=max(ac,fabs(row[col]));int rank=0;for(int col=0;
col<cq&&rank<dj;++col){int bn=rank;for(int row=rank+1;row<dj;++row)if(fabs(mtx[row][col])>fabs(mtx[bn][col]))bn=row;if(fabs(mtx[bn][col])<=d9*ac)continue;std::swap(mtx[bn],mtx[rank]);Real c5=1/mtx[rank][col];
for(int j=col;j<cq;++j)mtx[rank][j]*=c5;for(int row=rank+1;row<dj;++row){Real ec=mtx[row][col];for(int j=col;j<cq;++j)mtx[row][j]-=ec*mtx[rank][j];}++rank;}return rank;}
template<int N>inline int f14(const Vec<Qp<N>>&eqs,const Arr<Real,N>&x,int nvar){Vec<Vec<Real>>mtx;
mtx.reserve(eqs.size());for(const auto&a8:eqs){auto gradient=f10<N>(a8,x,nvar);mtx.emplace_back(gradient.begin(),gradient.begin()+nvar);}
return f13(std::move(mtx),nvar);}
template<int N>inline Vec<Rat>f15(const Qp<N>&p,int nvar){Vec<Rat>res;res.reserve(1+nvar+nvar*(nvar+1)/2);res.push_back(p.constant);for(int i=0;i<nvar;++i)res.push_back(p.linear[i]);
for(int i=0;i<nvar;++i)for(int j=i;j<nvar;++j)res.push_back(p.q(i,j));return res;}
template<int N>inline bool f16(const Vec<Qp<N>>&jc,const Qp<N>&ii,int nvar){if(jc.empty())return ii.is_constant(nvar)&&ii.constant.is_zero();auto rhs=f15<N>(ii,nvar);int dj=int(rhs.size());int cq=int(jc.size());
Vec<Vec<Rat>>mtx(dj,Vec<Rat>(cq+1));for(int row=0;row<dj;++row)mtx[row][cq]=rhs[row];for(int c3=0;c3<cq;++c3){auto value=f15<N>(jc[c3],nvar);for(int row=0;row<dj;++row)mtx[row][c3]=value[row];}int df=0;for(int c3=0;c3<cq&&df<dj;++c3){int bn=df;
while(bn<dj&&mtx[bn][c3].is_zero())++bn;if(bn==dj)continue;std::swap(mtx[bn],mtx[df]);Rat c5=Rat(1)/mtx[df][c3];for(int j=c3;j<=cq;++j)mtx[df][j]*=c5;for(int row=0;row<dj;++row)if(row!=df&&!mtx[row][c3].is_zero()){Rat ec=mtx[row][c3];
for(int j=c3;j<=cq;++j)mtx[row][j]-=ec*mtx[df][j];}++df;}for(int row=0;row<dj;++row){bool iy=true;for(int c3=0;c3<cq;++c3)if(!mtx[row][c3].is_zero()){iy=false;break;}if(iy&&!mtx[row][cq].is_zero())return false;}return true;}
template<int N>inline Opt<Arr<Iv,N>>f17(const Vec<Qp<N>>&eqs,const Vec<Qp<N>>&geq,const Vec<Qp<N>>&gtr,const Arr<Real,N>&as,int nvar){
#if !GS_ENABLE_INTERVAL_CERTIFICATION
(void)eqs;(void)geq;(void)gtr;(void)as;(void)nvar;return nullopt;
#else
if(nvar<=0||int(eqs.size())<nvar)return nullopt;Vec<int>ci;Vec<Vec<Real>>bv;int bp=0;for(int index=0;index<int(eqs.size())&&bp<nvar;++index){auto gradient=f10<N>(eqs[index],as,nvar);auto fq=bv;
fq.emplace_back(gradient.begin(),gradient.begin()+nvar);int rank=f13(fq,nvar,1e-14L);if(rank>bp){ci.push_back(index);bv=std::move(fq);bp=rank;}}if(bp<nvar)return nullopt;Vec<Qp<N>>ar;ar.reserve(nvar);for(int index:ci)ar.push_back(eqs[index]);
for(const auto&a8:eqs)if(!f16<N>(ar,a8,nvar))return nullopt;Vec<Vec<Real>>jacobian(nvar,Vec<Real>(nvar));Vec<Real>residual(nvar);for(int row=0;row<nvar;++row){residual[row]=ar[row].evaluate(as,nvar);auto gradient=f10<N>(ar[row],as,nvar);
for(int col=0;col<nvar;++col)jacobian[row][col]=gradient[col];}Vec<Vec<Real>>c5;if(!f12(jacobian,c5))return nullopt;const Real gh[]{1e-11L,1e-9L,1e-7L,1e-5L};for(Real multiplier:gh){Arr<Iv,N>box{};Arr<Iv,N>dp{};
for(int i=0;i<nvar;++i){Real radius=max<Real>(64*Lim<Real>::epsilon()*(1+fabs(as[i])),multiplier*(1+fabs(as[i])));box[i]=Iv(as[i]-radius,as[i]+radius);dp[i]=Iv(-radius,radius);}Vec<Vec<Iv>>interval_jacobian(nvar,Vec<Iv>(nvar));
for(int row=0;row<nvar;++row){auto gradient=ff<N>(ar[row],box,nvar);for(int col=0;col<nvar;++col)interval_jacobian[row][col]=gradient[col];}Arr<Iv,N>ia{};bool hz=true;for(int i=0;i<nvar;++i){Real hj=as[i];
for(int row=0;row<nvar;++row)hj-=c5[i][row]*residual[row];Iv value(hj);for(int j=0;j<nvar;++j){Iv matrix_entry(i==j?1.0L:0.0L);for(int row=0;row<nvar;++row)matrix_entry=matrix_entry-c5[i][row]*interval_jacobian[row][j];
value=value+matrix_entry*dp[j];}ia[i]=value;if(!box[i].interior_contains(value)){hz=false;break;}}if(!hz)continue;for(int i=0;i<nvar;++i)box[i]=ia[i];bool et=true;for(const auto&a8:eqs){Iv value=evaluate_interval<N>(a8,box,nvar);
if(!value.contains(0)){et=false;break;}}if(!et)continue;bool cp=true;for(const auto&a1:geq)if(evaluate_interval<N>(a1,box,nvar).lower<0){cp=false;break;}if(!cp)continue;
for(const auto&a1:gtr)if(evaluate_interval<N>(a1,box,nvar).lower<=0){cp=false;break;}if(cp)return box;}return nullopt;
#endif
}
template<int N>inline bool f18(const Vec<Qp<N>>&eqs,const Vec<Qp<N>>&geq,const Vec<Qp<N>>&gtr,const Arr<Real,N>&as,int nvar){return f17<N>(eqs,geq,gtr,as,nvar).has_value();}
enum class T0:uint8_t{Unknown,Excluded,UniqueFeasibleRoot};
template<int N>struct T1{T0 classification{T0::Unknown};Arr<Iv,N>box{};};
template<int N>inline T1<N>f19(const Vec<Qp<N>>&eqs,const Vec<Qp<N>>&geq,const Vec<Qp<N>>&gtr,const Arr<Iv,N>&bs,int nvar){T1<N>res;res.box=bs;
#if !GS_ENABLE_INTERVAL_CERTIFICATION
(void)eqs;(void)geq;(void)gtr;(void)nvar;return res;
#else
for(const auto&a8:eqs){Iv value=evaluate_interval<N>(a8,bs,nvar);if(!value.contains(0)){res.classification=T0::Excluded;return res;}}for(const auto&a0:geq){Iv value=evaluate_interval<N>(a0,bs,nvar);
if(value.upper<0){res.classification=T0::Excluded;return res;}}for(const auto&a0:gtr){Iv value=evaluate_interval<N>(a0,bs,nvar);if(value.upper<=0){res.classification=T0::Excluded;return res;}}
if(nvar<=0||int(eqs.size())<nvar)return res;Arr<Real,N>as{};for(int i=0;i<nvar;++i)as[i]=bs[i].midpoint();Vec<int>ci;Vec<Vec<Real>>bv;int bp=0;for(int index=0;
index<int(eqs.size())&&bp<nvar;++index){auto gradient=f10<N>(eqs[index],as,nvar);auto fq=bv;fq.emplace_back(gradient.begin(),gradient.begin()+nvar);int rank=f13(fq,nvar,1e-14L);if(rank>bp){ci.push_back(index);bv=std::move(fq);
bp=rank;}}if(bp<nvar)return res;Vec<Qp<N>>ar;ar.reserve(nvar);for(int index:ci)ar.push_back(eqs[index]);Vec<Vec<Real>>jacobian(nvar,Vec<Real>(nvar));Vec<Real>residual(nvar);for(int row=0;row<nvar;++row){residual[row]=ar[row].evaluate(as,nvar);
auto gradient=f10<N>(ar[row],as,nvar);for(int col=0;col<nvar;++col)jacobian[row][col]=gradient[col];}Vec<Vec<Real>>c5;if(!f12(jacobian,c5))return res;Vec<Vec<Iv>>interval_jacobian(nvar,Vec<Iv>(nvar));
for(int row=0;row<nvar;++row){auto gradient=ff<N>(ar[row],bs,nvar);for(int col=0;col<nvar;++col)interval_jacobian[row][col]=gradient[col];}Arr<Iv,N>dp{};for(int i=0;i<nvar;++i)dp[i]=Iv(bs[i].lower-as[i],bs[i].upper-as[i]);bool dr=true;
bool dw=true;Real du=0;for(int i=0;i<nvar;++i){Real hj=as[i];for(int row=0;row<nvar;++row)hj-=c5[i][row]*residual[row];Iv value(hj);Real i6=0;for(int j=0;j<nvar;++j){Iv matrix_entry(i==j?1.0L:0.0L);
for(int row=0;row<nvar;++row)matrix_entry=matrix_entry-c5[i][row]*interval_jacobian[row][j];i6+=max(fabs(matrix_entry.lower),fabs(matrix_entry.upper));value=value+matrix_entry*dp[j];}du=max(du,i6);
Real lo=max(bs[i].lower,value.lower);Real hi=min(bs[i].upper,value.upper);if(lo>hi){res.classification=T0::Excluded;return res;}res.box[i]=Iv(lo,hi);dr=dr&&bs[i].interior_contains(value);
dw=dw&&bs[i].lower<=value.lower&&value.upper<=bs[i].upper;}bool jm=dr||(dw&&du<1);if(!jm)return res;bool cv=true;for(const auto&a8:eqs){if(!f16<N>(ar,a8,nvar)){Iv value=evaluate_interval<N>(a8,res.box,nvar);
if(!value.contains(0)){res.classification=T0::Excluded;return res;}cv=false;}}if(!cv)return res;bool ch=true;for(const auto&a0:geq){Iv value=evaluate_interval<N>(a0,res.box,nvar);if(value.upper<0){res.classification=T0::Excluded;return res;}
if(value.lower<0)ch=false;}for(const auto&a0:gtr){Iv value=evaluate_interval<N>(a0,res.box,nvar);if(value.upper<=0){res.classification=T0::Excluded;return res;}if(value.lower<=0)ch=false;}if(ch)res.classification=T0::UniqueFeasibleRoot;
return res;
#endif
}
template<int N>struct T2{Vec<Arr<Iv,N>>root_boxes;bool complete{false};int visited_nodes{0};};
template<int N>inline T2<N>f1a(const Vec<Qp<N>>&eqs,const Vec<Qp<N>>&geq,const Vec<Qp<N>>&gtr,const Arr<Iv,N>&cf,int nvar){T2<N>res;
#if !GS_ENABLE_INTERVAL_BRANCH
(void)eqs;(void)geq;(void)gtr;(void)cf;(void)nvar;return res;
#else
if(nvar<=0||nvar>GS_INTERVAL_BRANCH_MAX_VARIABLES||eqs.empty())return res;
struct Node{Arr<Iv,N>box{};int depth{0};};Vec<Node>cw;cw.push_back({cf,0});bool truncated=false;while(!cw.empty()){if(++res.visited_nodes>GS_INTERVAL_ENUM_MAX_NODES){truncated=true;break;}Node b9=cw.back();cw.pop_back();
auto es=f19<N>(eqs,geq,gtr,b9.box,nvar);if(es.classification==T0::Excluded)continue;b9.box=es.box;if(es.classification==T0::UniqueFeasibleRoot){for(int an=0;an<5;++an){auto fk=f19<N>(eqs,geq,gtr,b9.box,nvar);
if(fk.classification==T0::Excluded)break;bool bk=false;for(int i=0;i<nvar;++i){bk=bk||fk.box[i].lower>b9.box[i].lower||fk.box[i].upper<b9.box[i].upper;b9.box[i]=fk.box[i];}if(!bk)break;}res.root_boxes.push_back(b9.box);continue;}int bu=-1;
Real ei=0;for(int i=0;i<nvar;++i){Real ac=1+fabs(b9.box[i].midpoint());Real e5=(b9.box[i].upper-b9.box[i].lower)/ac;if(e5>ei){ei=e5;bu=i;}}if(bu<0||ei<=GS_INTERVAL_ENUM_MIN_RELATIVE_WIDTH||b9.depth>=GS_INTERVAL_ENUM_MAX_DEPTH){truncated=true;
continue;}Real b1=b9.box[bu].midpoint();if(!(b9.box[bu].lower<b1&&b1<b9.box[bu].upper)){truncated=true;continue;}Node left=b9,right=b9;left.depth=right.depth=b9.depth+1;
Real gm=max<Real>(64*Lim<Real>::epsilon()*(1+fabs(b1)),GS_INTERVAL_SPLIT_OVERLAP*(b9.box[bu].upper-b9.box[bu].lower));left.box[bu].upper=min(b9.box[bu].upper,interval_up(b1+gm));
right.box[bu].lower=max(b9.box[bu].lower,interval_down(b1-gm));cw.push_back(std::move(right));cw.push_back(std::move(left));}res.complete=!truncated&&cw.empty();Vec<Arr<Iv,N>>fh;for(const auto&a3:res.root_boxes){bool ce=false;
for(const auto&b5:fh){bool gl=true;for(int i=0;i<nvar;++i){Real a=a3[i].midpoint(),b=b5[i].midpoint();if(fabs(a-b)>GS_NUMERIC_CLUSTER_TOL*(1+fabs(a)+fabs(b))){gl=false;break;}}if(gl){ce=true;break;}}if(!ce)fh.push_back(a3);}
res.root_boxes=std::move(fh);return res;
#endif
}
template<int N>struct T3{bool used{false};bool infeasible_certified{false};bool has_certified_feasible{false};bool optimality_certified{false};bool exhausted{false};bool attained{false};Real value{0};Real lower_bound{-Lim<Real>::infinity()};
Real upper_bound{Lim<Real>::infinity()};int candidate_count{0};int visited_nodes{0};};
template<int N>inline T3<N>f1b(const Vec<Qp<N>>&eqs,const Vec<Qp<N>>&geq,const Vec<Qp<N>>&gtr,const Qp<N>&goal,const Arr<Iv,N>&cf,int nvar,bool a6,const Vec<Arr<Iv,N>>*d1=nullptr){T3<N>res;
#if !GS_ENABLE_INTERVAL_BRANCH
(void)eqs;(void)geq;(void)gtr;(void)goal;(void)cf;(void)nvar;(void)a6;return res;
#else
if(nvar<=0||nvar>GS_INTERVAL_BRANCH_MAX_VARIABLES)return res;res.used=true;
struct Node{Arr<Iv,GS_INTERVAL_BRANCH_MAX_VARIABLES>box{};Iv objective{};Real priority{0};int depth{0};bool operator<(const Node&ey)const{return priority>ey.priority;}};auto make_node=[&](const Arr<Iv,N>&box,int depth){Node b9;for(int i=0;
i<nvar;++i)b9.box[i]=box[i];b9.objective=f4d<N>(goal,box,nvar);b9.priority=a6?b9.objective.lower:-b9.objective.upper;b9.depth=depth;return b9;};std::priority_queue<Node>f9;f9.push(make_node(cf,0));bool bc=false;bool cj=false;bool b2=false;
Real d6=a6?Lim<Real>::infinity():-Lim<Real>::infinity();Real ag=d6;Real aa=a6?Lim<Real>::infinity():-Lim<Real>::infinity();bool cb=false;bool truncated=false;auto relax=[&](const Iv&range){cb=true;if(a6)aa=min(aa,range.lower);
else aa=max(aa,range.upper);};auto certify=[&](const Iv&range,Real f4,bool jn=false){bool hl=false;if(a6){if(!bc||range.upper<ag){ag=range.upper;d6=f4;hl=true;}}else{if(!bc||range.lower>ag){ag=range.lower;d6=f4;hl=true;
}}if(hl)++res.candidate_count;bc=true;cj=true;b2=b2||jn;res.has_certified_feasible=true;};auto gapTol=[&](Real a,Real b){return GS_INTERVAL_OPT_ABS_GAP+GS_INTERVAL_OPT_REL_GAP*max<Real>({1,fabs(a),fabs(b)});};
auto queueBound=[&]()->Real{if(f9.empty())return a6?Lim<Real>::infinity():-Lim<Real>::infinity();return a6?f9.top().objective.lower:f9.top().objective.upper;};if(d1){for(const auto&go:*d1){Iv range=f4d<N>(goal,go,nvar);
Arr<Iv,N>gn{};for(int i=0;i<nvar;++i)gn[i]=Iv(go[i].midpoint());Real f4=f4d<N>(goal,gn,nvar).midpoint();certify(range,f4,true);}}while(!f9.empty()){if(++res.visited_nodes>GS_INTERVAL_OPT_MAX_NODES){truncated=true;break;}
if(bc){Real f3=queueBound();Real gap=a6?ag-f3:f3-ag;if(gap<=gapTol(f3,ag))break;}Node b9=f9.top();f9.pop();Arr<Iv,N>box{};for(int i=0;i<nvar;++i)box[i]=b9.box[i];bool cc=false;
for(const auto&a8:eqs){Iv value=evaluate_interval<N>(a8,box,nvar);if(!value.contains(0)){cc=true;break;}}if(cc)continue;for(const auto&a0:geq){if(evaluate_interval<N>(a0,box,nvar).upper<0){cc=true;break;}}if(cc)continue;
for(const auto&a0:gtr){if(evaluate_interval<N>(a0,box,nvar).upper<=0){cc=true;break;}}if(cc)continue;if(!eqs.empty()){auto es=f19<N>(eqs,geq,gtr,box,nvar);if(es.classification==T0::Excluded)continue;box=es.box;
b9.objective=f4d<N>(goal,box,nvar);b9.priority=a6?b9.objective.lower:-b9.objective.upper;if(es.classification==T0::UniqueFeasibleRoot){Arr<Iv,N>br{};for(int i=0;i<nvar;++i)br[i]=Iv(box[i].midpoint());Iv bl=f4d<N>(goal,br,nvar);
certify(b9.objective,bl.midpoint(),true);relax(b9.objective);continue;}}if(eqs.empty()){Arr<Iv,N>br{};for(int i=0;i<nvar;++i)br[i]=Iv(box[i].midpoint());bool dk=true;
for(const auto&a0:geq)if(evaluate_interval<N>(a0,br,nvar).lower<0){dk=false;break;}if(dk)for(const auto&a0:gtr)if(evaluate_interval<N>(a0,br,nvar).lower<=0){dk=false;break;}if(dk){Iv bl=f4d<N>(goal,br,nvar);
certify(bl,bl.midpoint(),true);}}bool bt=eqs.empty();if(bt){for(const auto&a0:geq)if(evaluate_interval<N>(a0,box,nvar).lower<0){bt=false;break;}}
if(bt){for(const auto&a0:gtr)if(evaluate_interval<N>(a0,box,nvar).lower<=0){bt=false;break;}}if(bt){Arr<Iv,N>br{};for(int i=0;i<nvar;++i)br[i]=Iv(box[i].midpoint());Iv bl=f4d<N>(goal,br,nvar);
certify(bl,bl.midpoint(),true);}if(bc){if((a6&&b9.objective.lower>=ag)||(!a6&&b9.objective.upper<=ag)){relax(b9.objective);continue;}}int bu=-1;Real ei=0;for(int i=0;i<nvar;++i){Real ac=1+fabs(box[i].midpoint());
Real e5=(box[i].upper-box[i].lower)/ac;if(e5>ei){ei=e5;bu=i;}}if(bu<0||b9.depth>=GS_INTERVAL_OPT_MAX_DEPTH||ei<=GS_INTERVAL_ENUM_MIN_RELATIVE_WIDTH){relax(b9.objective);truncated=true;continue;}Real b1=box[bu].midpoint();
if(!(box[bu].lower<b1&&b1<box[bu].upper)){relax(b9.objective);truncated=true;continue;}auto left=box,right=box;Real gm=max<Real>(64*Lim<Real>::epsilon()*(1+fabs(b1)),GS_INTERVAL_SPLIT_OVERLAP*(box[bu].upper-box[bu].lower));
left[bu].upper=min(box[bu].upper,interval_up(b1+gm));right[bu].lower=max(box[bu].lower,interval_down(b1-gm));f9.push(make_node(left,b9.depth+1));f9.push(make_node(right,b9.depth+1));}
if(!f9.empty()){if(a6)aa=min(aa,f9.top().objective.lower);else aa=max(aa,f9.top().objective.upper);cb=true;}res.exhausted=f9.empty()&&!truncated;if(!bc){if(res.exhausted)res.infeasible_certified=true;return res;}res.value=d6;
if(!cb)aa=ag;if(a6){res.lower_bound=min(aa,ag);res.upper_bound=ag;}else{res.lower_bound=ag;res.upper_bound=max(aa,ag);}Real gap=res.upper_bound-res.lower_bound;
res.optimality_certified=gap<=gapTol(res.lower_bound,res.upper_bound);res.attained=res.optimality_certified&&(gtr.empty()?cj:b2);return res;
#endif
}template<int N>inline bool f1c(const Vec<Qp<N>>&eqs,const Vec<Qp<N>>&geq,const Vec<Qp<N>>&gtr,const Arr<Iv,N>&cf,int nvar){
#if !GS_ENABLE_INTERVAL_BRANCH
(void)eqs;(void)geq;(void)gtr;(void)cf;(void)nvar;return false;
#else
if(nvar<=0||nvar>GS_INTERVAL_BRANCH_MAX_VARIABLES)return false;
struct Node{Arr<Iv,N>box{};int depth{0};};Vec<Node>cw;cw.push_back({cf,0});int jf=0;while(!cw.empty()){if(++jf>GS_INTERVAL_BRANCH_MAX_NODES)return false;Node b9=cw.back();cw.pop_back();bool cc=false;
for(const auto&a8:eqs){Iv value=evaluate_interval<N>(a8,b9.box,nvar);if(value.upper<0||value.lower>0){cc=true;break;}}if(cc)continue;for(const auto&a0:geq){Iv value=evaluate_interval<N>(a0,b9.box,nvar);if(value.upper<0){cc=true;break;}}
if(cc)continue;for(const auto&a0:gtr){Iv value=evaluate_interval<N>(a0,b9.box,nvar);if(value.upper<=0){cc=true;break;}}if(cc)continue;int bu=-1;Real ei=0;for(int i=0;i<nvar;++i){Real ac=1+fabs(b9.box[i].midpoint());
Real e5=(b9.box[i].upper-b9.box[i].lower)/ac;if(e5>ei){ei=e5;bu=i;}}if(bu<0||ei<=GS_INTERVAL_BRANCH_MIN_RELATIVE_WIDTH||b9.depth>=GS_INTERVAL_BRANCH_MAX_DEPTH)return false;Real b1=b9.box[bu].midpoint();
if(!(b9.box[bu].lower<b1&&b1<b9.box[bu].upper))return false;Node left=b9,right=b9;left.depth=right.depth=b9.depth+1;left.box[bu].upper=b1;right.box[bu].lower=b1;cw.push_back(std::move(right));cw.push_back(std::move(left));}return true;
#endif
}
template<int N>struct T4{Vec<Real>residual;Vec<Arr<Real,N>>jacobian;Real objective{0};Real maximum_equality_residual{0};Real maximum_inequality_violation{0};};
template<int N>inline T4<N>f1d(const Vec<Qp<N>>&eqs,const Vec<Qp<N>>&geq,const Vec<Qp<N>>&gtr,const Arr<Real,N>&x,int nvar){T4<N>res;auto append=[&](const Qp<N>&poly,Real hy){Real ac=fe<N>(poly,x,nvar);Real residual=hy/ac;
auto gradient=f10<N>(poly,x,nvar);for(int i=0;i<nvar;++i)gradient[i]/=ac;res.residual.push_back(residual);res.jacobian.push_back(gradient);res.objective+=residual*residual;};for(const auto&a8:eqs){Real ac=fe<N>(a8,x,nvar);
Real value=a8.evaluate(x,nvar);res.maximum_equality_residual=max(res.maximum_equality_residual,fabs(value)/ac);append(a8,value);}for(const auto&a0:geq){Real ac=fe<N>(a0,x,nvar);Real value=a0.evaluate(x,nvar);
if(value<0){res.maximum_inequality_violation=max(res.maximum_inequality_violation,-value/ac);append(a0,value);}}for(const auto&a0:gtr){Real ac=fe<N>(a0,x,nvar);Real value=a0.evaluate(x,nvar);Real he=1e-12L*ac;
if(value<he){res.maximum_inequality_violation=max(res.maximum_inequality_violation,(he-value)/ac);append(a0,value-he);}}return res;}
template<int N>inline Real f1e(const Vec<Qp<N>>&eqs,int nvar){Real er=1;for(const auto&poly:eqs){Real constant=fabs(poly.constant.to_real());for(int i=0;i<nvar;++i){Real linear=fabs(poly.linear[i].to_real());
Real quadratic=fabs(poly.q(i,i).to_real());if(linear>0)er=max(er,constant/linear);if(quadratic>0)er=max(er,std::sqrt(constant/quadratic));}}if(!std::isfinite(er))er=1;return std::clamp(er,1e-4L,1e6L);}
template<int N>inline bool f1f(const Vec<Qp<N>>&eqs,const Vec<Qp<N>>&geq,const Vec<Qp<N>>&gtr,Arr<Real,N>&x,int nvar,Real*ep=nullptr){
#if !GS_ENABLE_LEVENBERG_MARQUARDT
(void)eqs;(void)geq;(void)gtr;(void)x;(void)nvar;(void)ep;return false;
#else
if(nvar<=0||nvar>GS_LM_MAX_FREE_VARIABLES)return false;Real lambda=1e-3L;auto current=f1d<N>(eqs,geq,gtr,x,nvar);
for(int an=0;an<GS_LM_MAX_ITERATIONS;++an){if(current.maximum_equality_residual<=2e-13L&&current.maximum_inequality_violation<=2e-13L)break;if(current.residual.empty())break;Vec<Vec<Real>>normal(nvar,Vec<Real>(nvar));Vec<Real>gradient(nvar);
for(int row=0;row<int(current.residual.size());++row){for(int i=0;i<nvar;++i){gradient[i]+=current.jacobian[row][i]*current.residual[row];for(int j=0;j<nvar;++j)normal[i][j]+=current.jacobian[row][i]*current.jacobian[row][j];}}
for(int i=0;i<nvar;++i)normal[i][i]+=lambda*(1+normal[i][i]);for(Real&value:gradient)value=-value;Vec<Real>j2;if(!f11(normal,gradient,j2,1e-28L)){lambda*=10;if(lambda>1e30L)break;continue;}Real gu=0;Arr<Real,N>fq=x;
for(int i=0;i<nvar;++i){Real jj=10*(1+fabs(x[i]));j2[i]=std::clamp(j2[i],-jj,jj);fq[i]+=j2[i];gu=max(gu,fabs(j2[i])/(1+fabs(x[i])));}auto a3=f1d<N>(eqs,geq,gtr,fq,nvar);if(std::isfinite(a3.objective)&&a3.objective<current.objective){x=fq;
current=std::move(a3);lambda=max<Real>(1e-18L,lambda*0.25L);if(gu<=1e-16L)break;}else{lambda=min<Real>(1e30L,lambda*8);if(lambda>=1e30L)break;}}current=f1d<N>(eqs,geq,gtr,x,nvar);
if(ep)*ep=max(current.maximum_equality_residual,current.maximum_inequality_violation);return current.maximum_equality_residual<=2e-10L&&current.maximum_inequality_violation<=2e-10L;
#endif
}
template<int N>inline Vec<Arr<Real,N>>f20(const Vec<Qp<N>>&eqs,int nvar){Vec<Arr<Real,N>>e9;auto append=[&](const Arr<Real,N>&value){if(int(e9.size())<GS_LM_STARTS)e9.push_back(value);};Arr<Real,N>iy{};append(iy);
Real dg=f1e(eqs,nvar);const Real ie[]{1,dg,3*dg};for(Real ac:ie){for(int i=0;i<nvar&&int(e9.size())<GS_LM_STARTS;++i){auto i7=iy,i8=iy;i7[i]=ac;i8[i]=-ac;append(i7);append(i8);}}
uint64_t hd=0x9e3779b97f4a7c15ULL^uint64_t(nvar*0x10001);auto random_unit=[&](){hd^=hd<<7;hd^=hd>>9;hd^=hd<<8;uint64_t ip=hd>>11;return Real(ip)*(1.0L/Real(uint64_t(1)<<53));};
const Real hq[]{0.25L*dg,dg,4*dg,16*dg};int index=0;while(int(e9.size())<GS_LM_STARTS){Arr<Real,N>value{};Real ac=hq[index++%4];for(int i=0;i<nvar;++i)value[i]=(2*random_unit()-1)*ac;append(value);}return e9;}
enum class ConstraintKind:uint8_t{FixPoint,FixX,FixY,EqualPoint,NotEqualPoint,Collinear,Parallel,Perpendicular,Distance2Equal,SameDistance,Midpoint,DivisionPoint,Centroid,OrthocenterConstraint,OnLine,OnSegment,LeftOf,RightOf,OnCircle,InsideCircle,OutsideCircle,CoordinateXRange,CoordinateYRange,PolynomialEqualZero,PolynomialGreaterEqualZero,PolynomialGreaterZero};using Ck=ConstraintKind;
struct Constraint{Ck kind{Ck::PolynomialEqualZero};Arr<Pid,4>p{};Arr<Rat,2>parameter{};uint16_t polynomial_index{INVALID_ID};bool generated{false};bool active{true};};
enum class ValueExprKind:uint8_t{CoordinateX,CoordinateY,Distance2,Dot,Cross,Area2,RawPolynomial};using Vk=ValueExprKind;
struct QueryTrait{bool translation_invariant{false};bool rotation_invariant{false};bool reflection_invariant{false};int8_t scale_degree{0};bool requires_absolute_frame{false};};
struct ValueExpr{Vk kind{Vk::RawPolynomial};Arr<Pid,4>p{};uint16_t polynomial_index{INVALID_ID};QueryTrait trait{};};using ValExpr=ValueExpr;
enum class ConstructionKind:uint8_t{Midpoint,DivisionPoint,LineLineIntersection,FootOfPerpendicular,ReflectionAcrossLine,LineCircleIntersection,CircleCircleIntersection,Centroid,Circumcenter,Orthocenter};using Kk=ConstructionKind;
struct ConstructionNode{Kk kind{Kk::Midpoint};Arr<Pid,2>output{};Arr<Pid,6>input{};Arr<Rat,2>parameter{};uint8_t output_count{1};uint8_t input_count{0};bool active{true};};
struct PointState{bool x_known{false};bool y_known{false};Rat x{};Rat y{};};
template<int Capacity>struct PointSets{Arr<int,Capacity>gi{};Arr<int,Capacity>size{};void init(int n){for(int i=0;i<n;++i){gi[i]=i;size[i]=1;}}
int find(int x){while(gi[x]!=x){gi[x]=gi[gi[x]];x=gi[x];}return x;}
bool unite(int a,int b){a=find(a);b=find(b);if(a==b)return false;if(size[a]<size[b])std::swap(a,b);gi[b]=a;size[a]+=size[b];return true;}};using UnionFind=PointSets<GS_MAX_POINTS>;
struct RrefResult{bool inconsistent{false};int rank{0};Vec<int>pivot_column;Vec<int>free_column;Vec<Vec<Rat>>rref;};
inline RrefResult rref(Vec<Vec<Rat>>a,int nvar){const int dj=int(a.size());RrefResult out;out.rref=std::move(a);int row=0;for(int col=0;col<nvar&&row<dj;++col){int bn=row;while(bn<dj&&out.rref[bn][col].is_zero())++bn;
if(bn==dj)continue;std::swap(out.rref[bn],out.rref[row]);Rat inv=Rat(1)/out.rref[row][col];for(int j=col;j<=nvar;++j)out.rref[row][j]*=inv;for(int i=0;i<dj;++i){if(i==row||out.rref[i][col].is_zero())continue;Rat ec=out.rref[i][col];
for(int j=col;j<=nvar;++j)out.rref[i][j]-=ec*out.rref[row][j];}out.pivot_column.push_back(col);++row;}out.rank=row;Vec<bool>is_pivot(nvar,false);for(int c:out.pivot_column)is_pivot[c]=true;
for(int c=0;c<nvar;++c)if(!is_pivot[c])out.free_column.push_back(c);for(int i=0;i<dj;++i){bool ig=true;for(int j=0;j<nvar;++j)if(!out.rref[i][j].is_zero()){ig=false;break;}if(ig&&!out.rref[i][nvar].is_zero())out.inconsistent=true;}return out;}
inline bool f21(Vec<Vec<Rat>>mtx){int n=int(mtx.size());for(const auto&row:mtx)if(int(row.size())!=n)return false;Vec<Vec<Rat>>lower(n,Vec<Rat>(n));Vec<Rat>diagonal(n);for(int i=0;i<n;++i){Rat bn=mtx[i][i];for(int k=0;
k<i;++k)bn-=lower[i][k]*lower[i][k]*diagonal[k];if(bn.sign()<=0)return false;diagonal[i]=bn;lower[i][i]=Rat(1);for(int j=i+1;j<n;++j){Rat value=mtx[j][i];for(int k=0;k<i;++k)value-=lower[j][k]*lower[i][k]*diagonal[k];
lower[j][i]=value/diagonal[i];}}return true;}
inline bool f22(Vec<Vec<Rat>>mtx){int n=int(mtx.size());for(const auto&row:mtx)if(int(row.size())!=n)return false;for(int k=0;k<n;++k){int bn=-1;for(int i=k;i<n;++i){if(mtx[i][i].sign()<0)return false;
if(bn<0&&mtx[i][i].sign()>0)bn=i;}if(bn<0){for(int i=k;i<n;++i)for(int j=k;j<n;++j)if(!mtx[i][j].is_zero())return false;return true;}if(bn!=k){std::swap(mtx[bn],mtx[k]);for(int i=0;i<n;++i)std::swap(mtx[i][bn],mtx[i][k]);}Rat diagonal=mtx[k][k];
for(int i=k+1;i<n;++i)for(int j=i;j<n;++j){mtx[i][j]-=mtx[i][k]*mtx[j][k]/diagonal;mtx[j][i]=mtx[i][j];}for(int i=k+1;i<n;++i)mtx[i][k]=mtx[k][i]=Rat(0);}return true;}
enum class Qgs:uint8_t{Unknown,Nonnegative,Nonpositive,Zero};
template<int N>inline Qgs f44(const Qp<N>&p,int nvar){int n=nvar+1;Vec<Vec<Rat>>m(n,Vec<Rat>(n));for(int i=0;i<nvar;++i){m[i][i]=p.q(i,i);for(int j=i+1;j<nvar;++j)m[i][j]=m[j][i]=p.q(i,j)/Rat(2);m[i][nvar]=m[nvar][i]=p.linear[i]/Rat(2);}
m[nvar][nvar]=p.constant;bool pos=f22(m);for(auto&row:m)for(auto&v:row)v=-v;bool neg=f22(m);if(pos&&neg)return Qgs::Zero;if(pos)return Qgs::Nonnegative;if(neg)return Qgs::Nonpositive;return Qgs::Unknown;}
template<int N>inline Vec<Vec<Rat>>f23(const Qp<N>&poly,int nvar){const int dt=nvar+1;Vec<Vec<Rat>>mtx(dt,Vec<Rat>(dt));for(int i=0;i<nvar;++i){mtx[i][i]=poly.q(i,i);for(int j=i+1;j<nvar;++j)mtx[i][j]=mtx[j][i]=poly.q(i,j)/Rat(2);
mtx[i][nvar]=mtx[nvar][i]=poly.linear[i]/Rat(2);}mtx[nvar][nvar]=poly.constant;bool fi=f22(mtx);if(!fi){for(auto&row:mtx)for(auto&value:row)value=-value;fi=f22(mtx);}if(!fi)return{};Vec<Vec<Rat>>dj;for(int i=0;i<dt;++i){bool iv=false;
for(const auto&value:mtx[i])if(!value.is_zero()){iv=true;break;}if(!iv)continue;Vec<Rat>row(nvar+1);for(int j=0;j<nvar;++j)row[j]=mtx[i][j];row[nvar]=-mtx[i][nvar];dj.push_back(std::move(row));}return dj;}
inline Opt<Vec<Rat>>f24(const Vec<Vec<Rat>>&mtx,const Vec<Rat>&rhs){int n=int(mtx.size());if(int(rhs.size())!=n)return nullopt;Vec<Vec<Rat>>augmented(n,Vec<Rat>(n+1));
for(int i=0;i<n;++i){if(int(mtx[i].size())!=n)return nullopt;for(int j=0;j<n;++j)augmented[i][j]=mtx[i][j];augmented[i][n]=rhs[i];}RrefResult d5=rref(std::move(augmented),n);if(d5.inconsistent||d5.rank!=n)return nullopt;
Vec<Rat>sol(n);for(int row=0;row<n;++row)sol[d5.pivot_column[row]]=d5.rref[row][n];return sol;}
struct Lpt{bool feasible{false};bool unbounded{false};Rat value{};Vec<Rat>x;};
inline Lpt f4q(Vec<Vec<Rat>>A,Vec<Rat>b,Vec<Rat>c){Lpt z;int m=int(A.size()),n=int(c.size());if(int(b.size())!=m||m>GS_EXACT_LP_MAX_ROWS||n>GS_EXACT_LP_MAX_COLUMNS)return z;
for(const auto&r:A)if(int(r.size())!=n)return z;int na=0;for(const auto&v:b)if(v.sign()<0)++na;int q=n+m+na;if(q>GS_EXACT_LP_MAX_COLUMNS)return z;Vec<Vec<Rat>>t(m+1,Vec<Rat>(q+1));Vec<int>bs(m),ac;int ai=n+m;
for(int i=0;i<m;++i){if(b[i].sign()>=0){for(int j=0;j<n;++j)t[i][j]=A[i][j];t[i][n+i]=Rat(1);t[i][q]=b[i];bs[i]=n+i;}else{for(int j=0;j<n;++j)t[i][j]=-A[i][j];t[i][n+i]=Rat(-1);t[i][ai]=Rat(1);t[i][q]=-b[i];bs[i]=ai;ac.push_back(ai++);}}
auto pv=[&](int r,int e){Rat w=t[r][e];for(int j=0;j<=q;++j)t[r][j]/=w;for(int i=0;i<=m;++i)if(i!=r&&!t[i][e].is_zero()){Rat h=t[i][e];for(int j=0;j<=q;++j)t[i][j]-=h*t[r][j];}bs[r]=e;};auto sx=[&](int cols){for(;;){int e=-1;for(int j=0;j<cols;
++j)if(t[m][j].sign()<0){e=j;break;}if(e<0)return true;int r=-1;Rat rr;for(int i=0;i<m;++i)if(t[i][e].sign()>0){Rat v=t[i][q]/t[i][e];if(r<0||v<rr||(v==rr&&bs[i]<bs[r])){r=i;rr=v;}}if(r<0)return false;pv(r,e);}};for(int j:ac)t[m][j]=Rat(1);
for(int i=0;i<m;++i){Rat h=t[m][bs[i]];if(!h.is_zero())for(int j=0;j<=q;++j)t[m][j]-=h*t[i][j];}if(!sx(q)||!t[m][q].is_zero())return z;Vec<char>ia(q);for(int j:ac)ia[j]=1;for(int i=0;i<m;++i)if(ia[bs[i]]){int e=-1;
for(int j=0;j<q;++j)if(!ia[j]&&!t[i][j].is_zero()){e=j;break;}if(e>=0)pv(i,e);}Vec<int>rows;for(int i=0;i<m;++i)if(!ia[bs[i]])rows.push_back(i);int m2=int(rows.size()),q2=n+m;Vec<Vec<Rat>>u(m2+1,Vec<Rat>(q2+1));Vec<int>bb(m2);
for(int i=0;i<m2;++i){int r=rows[i];for(int j=0;j<q2;++j)u[i][j]=t[r][j];u[i][q2]=t[r][q];bb[i]=bs[r];}t=std::move(u);bs=std::move(bb);m=m2;q=q2;for(int j=0;j<n;++j)t[m][j]=-c[j];for(int i=0;i<m;++i){Rat h=t[m][bs[i]];
if(!h.is_zero())for(int j=0;j<=q;++j)t[m][j]-=h*t[i][j];}auto pv2=[&](int r,int e){Rat w=t[r][e];for(int j=0;j<=q;++j)t[r][j]/=w;for(int i=0;i<=m;++i)if(i!=r&&!t[i][e].is_zero()){Rat h=t[i][e];for(int j=0;j<=q;++j)t[i][j]-=h*t[r][j];}bs[r]=e;};
for(;;){int e=-1;for(int j=0;j<q;++j)if(t[m][j].sign()<0){e=j;break;}if(e<0)break;int r=-1;Rat rr;for(int i=0;i<m;++i)if(t[i][e].sign()>0){Rat v=t[i][q]/t[i][e];if(r<0||v<rr||(v==rr&&bs[i]<bs[r])){r=i;rr=v;}}if(r<0){z.feasible=true;
z.unbounded=true;return z;}pv2(r,e);}z.feasible=true;z.value=t[m][q];z.x.assign(n,Rat(0));for(int i=0;i<m;++i)if(bs[i]<n)z.x[bs[i]]=t[i][q];return z;}
template<int N>struct Elp{bool applicable{false};bool feasible{false};bool unbounded{false};bool attained{false};Rat value{};Arr<Rat,N>point{};};
template<int N>inline Elp<N>f4r(const Vec<Qp<N>>&ge,const Vec<Qp<N>>&gt,const Opt<Qp<N>>&obj,int nv,bool mn){Elp<N>o;
#if !GS_ENABLE_EXACT_LINEAR_PROGRAM
(void)ge;(void)gt;(void)obj;(void)nv;(void)mn;return o;
#else
size_t extra=obj?3:1;if(nv<0||ge.size()+gt.size()+extra>GS_EXACT_LP_MAX_ROWS||2*nv+1+int(ge.size()+gt.size()+extra)>GS_EXACT_LP_MAX_COLUMNS)return o;for(const auto&p:ge)if(!p.is_linear(nv))return o;
for(const auto&p:gt)if(!p.is_linear(nv))return o;if(obj&&!obj->is_linear(nv))return o;o.applicable=true;auto build=[&](const Vec<Qp<N>>&a,const Vec<Qp<N>>&s,bool margin,const Opt<Qp<N>>&f,bool minimize){int ns=2*nv+(margin?1:0);Vec<Vec<Rat>>A;
Vec<Rat>b;auto add=[&](const Qp<N>&p,bool strict){Vec<Rat>r(ns);for(int i=0;i<nv;++i){r[i]=-p.linear[i];r[nv+i]=p.linear[i];}if(margin&&strict)r[2*nv]=Rat(1);A.push_back(std::move(r));b.push_back(p.constant);};for(const auto&p:a)add(p,false);
for(const auto&p:s)add(p,margin);if(margin){Vec<Rat>r(ns);r[2*nv]=Rat(1);A.push_back(std::move(r));b.push_back(Rat(1));}Vec<Rat>c(ns);if(margin)c[2*nv]=Rat(1);else if(f)for(int i=0;i<nv;++i){Rat v=minimize?-f->linear[i]:f->linear[i];c[i]=v;
c[nv+i]=-v;}
return f4q(std::move(A),std::move(b),std::move(c));};auto strictOK=[&](const Vec<Qp<N>>&a,const Vec<Qp<N>>&s,Arr<Rat,N>*point){auto r=build(a,s,!s.empty(),nullopt,false);if(!r.feasible)return false;
if(!s.empty()&&(r.unbounded||r.value.sign()<=0))return false;if(point&&int(r.x.size())>=2*nv)for(int i=0;i<nv;++i)(*point)[i]=r.x[i]-r.x[nv+i];return true;};if(!strictOK(ge,gt,&o.point))return o;o.feasible=true;
if(!obj){o.attained=true;return o;}auto cl=build(ge,gt,false,obj,mn);if(!cl.feasible){o.feasible=false;return o;}if(cl.unbounded){o.unbounded=true;return o;}o.value=mn?obj->constant-cl.value:obj->constant+cl.value;
if(int(cl.x.size())>=2*nv)for(int i=0;i<nv;++i)o.point[i]=cl.x[i]-cl.x[nv+i];Qp<N>e=*obj-Qp<N>::constant_poly(o.value);Vec<Qp<N>>a=ge;a.push_back(e);a.push_back(e*Rat(-1));Arr<Rat,N>p{};o.attained=strictOK(a,gt,&p);
if(o.attained)o.point=p;return o;
#endif
}
template<int N>struct T5{bool applicable{false};bool closure_feasible{false};bool original_infeasible{false};bool attained{false};Rat value{};Arr<Rat,N>point{};int candidate_count{0};};
template<int N>inline T5<N>f25(const Vec<Qp<N>>&geq,const Vec<Qp<N>>&gtr,const Qp<N>&goal,int nvar,bool a6){T5<N>res;
#if !GS_ENABLE_EXACT_CONVEX_QP
(void)geq;(void)gtr;(void)goal;(void)nvar;(void)a6;return res;
#else
if(nvar<=0)return res;Qp<N>ew=a6?goal:goal*Rat(-1);Vec<Vec<Rat>>hessian(nvar,Vec<Rat>(nvar));for(int i=0;i<nvar;++i){hessian[i][i]=Rat(2)*ew.q(i,i);for(int j=i+1;j<nvar;++j)hessian[i][j]=hessian[j][i]=ew.q(i,j);}
if(!f21(hessian))return res;
struct LinearInequality{Qp<N>poly;bool strict{false};};Vec<LinearInequality>bi;auto append=[&](const Qp<N>&poly,bool strict){if(!poly.is_linear(nvar))return false;
if(poly.is_constant(nvar)){if((!strict&&poly.constant.sign()<0)||(strict&&poly.constant.sign()<=0))res.original_infeasible=true;return true;}bi.push_back({poly,strict});return true;};for(const auto&poly:geq)if(!append(poly,false))return res;
for(const auto&poly:gtr)if(!append(poly,true))return res;res.applicable=true;if(res.original_infeasible)return res;int m=int(bi.size());if(m>GS_EXACT_QP_MAX_INEQUALITIES||m>=63){res.applicable=false;return res;}bool j8=false;Rat iq;
uint64_t jz=uint64_t(1)<<m;int j1=0;for(uint64_t i9=0;i9<jz;++i9){int active=0;for(uint64_t ip=i9;ip;ip>>=1)active+=int(ip&1);if(active>nvar||++j1>GS_EXACT_QP_MAX_ACTIVE_SETS){if(j1>GS_EXACT_QP_MAX_ACTIVE_SETS){res.applicable=false;
return res;}continue;}int dt=nvar+active;Vec<Vec<Rat>>mtx(dt,Vec<Rat>(dt));Vec<Rat>rhs(dt);for(int i=0;i<nvar;++i){rhs[i]=-ew.linear[i];for(int j=0;j<nvar;++j)mtx[i][j]=hessian[i][j];}Vec<int>gr;for(int i=0;i<m;++i)if((i9>>i)&1)gr.push_back(i);
for(int a=0;a<active;++a){const auto&a1=bi[gr[a]].poly;rhs[nvar+a]=-a1.constant;for(int i=0;i<nvar;++i){mtx[i][nvar+a]=-a1.linear[i];mtx[nvar+a][i]=a1.linear[i];}}auto ca=f24(mtx,rhs);if(!ca)continue;bool valid=true;
for(int a=0;a<active;++a)if((*ca)[nvar+a].sign()<0){valid=false;break;}if(!valid)continue;Arr<Rat,N>point{};for(int i=0;i<nvar;++i)point[i]=(*ca)[i];for(const auto&a1:bi)if(a1.poly.evaluate_exact(point,nvar).sign()<0){valid=false;break;}
if(!valid)continue;Rat value=ew.evaluate_exact(point,nvar);++res.candidate_count;if(!j8||value<iq){j8=true;iq=value;res.point=point;}}if(!j8)return res;res.closure_feasible=true;res.value=goal.evaluate_exact(res.point,nvar);
res.attained=true;for(const auto&a1:bi)if(a1.strict&&a1.poly.evaluate_exact(res.point,nvar).sign()<=0){res.attained=false;break;}return res;
#endif
}
template<int N>struct AffineSolution{bool inconsistent{false};int variable_count{0};int free_count{0};Arr<int,N>free_variable{};Arr<Rat,N>constant{};Arr<Arr<Rat,N>,N>coefficient{};};
template<int N>AffineSolution<N>f26(const RrefResult&rr,int nvar){AffineSolution<N>s;s.inconsistent=rr.inconsistent;s.variable_count=nvar;s.free_count=int(rr.free_column.size());
for(int k=0;k<s.free_count;++k){int col=rr.free_column[k];s.free_variable[k]=col;s.coefficient[col][k]=Rat(1);}for(int row=0;row<rr.rank;++row){int jy=rr.pivot_column[row];s.constant[jy]=rr.rref[row][nvar];
for(int k=0;k<s.free_count;++k){int k6=rr.free_column[k];s.coefficient[jy][k]=-rr.rref[row][k6];}}return s;}
template<int N>Qp<N>f27(const Qp<N>&f,const AffineSolution<N>&s){Qp<N>r;r.constant=f.constant;for(int i=0;i<s.variable_count;++i){if(f.linear[i].is_zero())continue;r.constant+=f.linear[i]*s.constant[i];
for(int k=0;k<s.free_count;++k)r.linear[k]+=f.linear[i]*s.coefficient[i][k];}for(int i=0;i<s.variable_count;++i){for(int j=i;j<s.variable_count;++j){Rat q=f.q(i,j);if(q.is_zero())continue;r.constant+=q*s.constant[i]*s.constant[j];for(int k=0;
k<s.free_count;++k){r.linear[k]+=q*(s.constant[i]*s.coefficient[j][k]+s.constant[j]*s.coefficient[i][k]);}for(int k=0;k<s.free_count;++k){for(int l=k;l<s.free_count;++l){Rat term;if(k==l){term=s.coefficient[i][k]*s.coefficient[j][k];}
else{term=s.coefficient[i][k]*s.coefficient[j][l]+s.coefficient[i][l]*s.coefficient[j][k];}r.q(k,l)+=q*term;}}}}return r;}
template<int N>struct T6{bool inconsistent{false};RrefResult rref;AffineSolution<N>solution;Vec<Qp<N>>nonlinear;int derived_linear_rank{0};};
template<int N>inline T6<N>f28(Vec<Vec<Rat>>f7,const Vec<Qp<N>>&h8,int nvar){T6<N>res;int ef=-1;for(int an=0;an<=nvar+1;++an){RrefResult d5=rref(f7,nvar);if(d5.inconsistent){res.inconsistent=true;res.rref=std::move(d5);return res;}
if(ef<0)ef=d5.rank;AffineSolution<N>sol=f26<N>(d5,nvar);Vec<Qp<N>>cs;Vec<Vec<Rat>>ga;for(const auto&poly:h8){auto current=f27(poly,sol);if(current.is_constant(sol.free_count)){if(!current.constant.is_zero()){res.inconsistent=true;
res.rref=std::move(d5);return res;}continue;}if(current.is_linear(sol.free_count)){Vec<Rat>src(nvar+1);for(int k=0;k<sol.free_count;++k)src[sol.free_variable[k]]=current.linear[k];
src[nvar]=-current.constant;ga.push_back(std::move(src));continue;}auto dj=f23<N>(current,sol.free_count);if(dj.empty()){cs.push_back(std::move(current));continue;}for(const auto&ib:dj){Vec<Rat>src(nvar+1);
for(int k=0;k<sol.free_count;++k)src[sol.free_variable[k]]=ib[k];src[nvar]=ib[sol.free_count];ga.push_back(std::move(src));}}
#if GS_ENABLE_QUADRATIC_CANCELLATION
if(cs.size()>1){int tested=0;for(int i=0;i<(int)cs.size()&&tested<GS_QUADRATIC_SEMIDEFINITE_COMBINATION_MAX;++i)for(int j=i+1;j<(int)cs.size()&&tested<GS_QUADRATIC_SEMIDEFINITE_COMBINATION_MAX;++j){Vec<Rat>ratios;for(int a=0;
a<sol.free_count;++a)for(int b=a;b<sol.free_count;++b){if(cs[j].q(a,b).is_zero())continue;Rat ratio=cs[i].q(a,b)/cs[j].q(a,b);bool duplicate=false;for(const auto&old:ratios)if(old==ratio){duplicate=true;break;}
if(!duplicate)ratios.push_back(ratio);}for(const auto&ratio:ratios){if(++tested>GS_QUADRATIC_SEMIDEFINITE_COMBINATION_MAX)break;auto combined=cs[i]-cs[j]*ratio;auto derived=f23<N>(combined,sol.free_count);
for(const auto&row:derived){Vec<Rat>src(nvar+1);for(int k=0;k<sol.free_count;++k)src[sol.free_variable[k]]=row[k];src[nvar]=row[sol.free_count];ga.push_back(std::move(src));}}}}
if(cs.size()>1){int m=int(cs.size());int qt=sol.free_count*(sol.free_count+1)/2;Vec<Vec<Rat>>qm(qt,Vec<Rat>(m+1));int qr=0;
for(int i=0;i<sol.free_count;++i)for(int j=i;j<sol.free_count;++j){for(int k=0;k<m;++k)qm[qr][k]=cs[k].q(i,j);++qr;}RrefResult qrr=rref(std::move(qm),m);for(int free:qrr.free_column){Vec<Rat>alpha(m);alpha[free]=Rat(1);for(int row=0;
row<qrr.rank;++row)alpha[qrr.pivot_column[row]]=-qrr.rref[row][free];Qp<N>combined;for(int k=0;k<m;++k)if(!alpha[k].is_zero())combined=combined+cs[k]*alpha[k];bool linear=true;for(int i=0;i<sol.free_count&&linear;++i)for(int j=i;
j<sol.free_count;++j)if(!combined.q(i,j).is_zero()){linear=false;break;}if(!linear)continue;bool zero=true;for(int k=0;k<sol.free_count;++k)if(!combined.linear[k].is_zero()){zero=false;break;}
if(zero){if(!combined.constant.is_zero()){res.inconsistent=true;res.rref=std::move(d5);return res;}continue;}Vec<Rat>src(nvar+1);for(int k=0;k<sol.free_count;++k)src[sol.free_variable[k]]=combined.linear[k];
src[nvar]=-combined.constant;ga.push_back(std::move(src));}}
#endif
if(cs.size()>1){Vec<Qp<N>>unique;unique.reserve(cs.size());for(const auto&poly:cs)if(!f16<N>(unique,poly,sol.free_count))unique.push_back(poly);cs=std::move(unique);}if(ga.empty()){res.rref=std::move(d5);res.solution=std::move(sol);
res.nonlinear=std::move(cs);res.derived_linear_rank=res.rref.rank-ef;return res;}auto gq=f7;gq.insert(gq.end(),ga.begin(),ga.end());RrefResult h9=rref(gq,nvar);if(h9.inconsistent){res.inconsistent=true;res.rref=std::move(h9);return res;}
if(h9.rank==d5.rank){res.rref=std::move(h9);res.solution=f26<N>(res.rref,nvar);res.nonlinear=std::move(cs);res.derived_linear_rank=res.rref.rank-ef;return res;}f7=std::move(gq);}res.inconsistent=true;return res;}
template<int N>struct T7{Arr<bool,N>has_lower{};Arr<bool,N>has_upper{};Arr<Rat,N>lower{};Arr<Rat,N>upper{};bool infeasible{false};bool complete{false};int tightened_bounds{0};};
template<int N>inline T7<N>f29(const AffineSolution<N>&sol,const Arr<bool,N>&el,const Arr<bool,N>&ek,const Arr<Rat,N>&fu,const Arr<Rat,N>&ft,const Vec<Qp<N>>&ej,const Vec<Qp<N>>&c2,const Vec<Qp<N>>&d4){T7<N>res;
if(sol.free_count<=0){res.complete=true;return res;}
struct LinearConstraint{Qp<N>poly;bool strict{false};};Vec<LinearConstraint>bi;bi.reserve(2*sol.variable_count+c2.size()+d4.size());auto addBound=[&](int dl,bool lower,const Rat&f3){Qp<N>p;
if(lower){p.constant=sol.constant[dl]-f3;for(int k=0;k<sol.free_count;++k)p.linear[k]=sol.coefficient[dl][k];}else{p.constant=f3-sol.constant[dl];for(int k=0;k<sol.free_count;++k)p.linear[k]=-sol.coefficient[dl][k];
}bi.push_back({std::move(p),false});};for(int i=0;i<sol.variable_count;++i){if(el[i])addBound(i,true,fu[i]);if(ek[i])addBound(i,false,ft[i]);}
for(const auto&p:c2)if(p.is_linear(sol.free_count))bi.push_back({p,false});for(const auto&p:d4)if(p.is_linear(sol.free_count))bi.push_back({p,true});for(int k=0;k<sol.free_count;++k){int dl=sol.free_variable[k];
if(el[dl]){res.has_lower[k]=true;res.lower[k]=fu[dl];}if(ek[dl]){res.has_upper[k]=true;res.upper[k]=ft[dl];}}auto update_lower=[&](int a5,const Rat&value){if(!res.has_lower[a5]||res.lower[a5]<value){res.has_lower[a5]=true;res.lower[a5]=value;
++res.tightened_bounds;return true;}return false;};auto update_upper=[&](int a5,const Rat&value){if(!res.has_upper[a5]||value<res.upper[a5]){res.has_upper[a5]=true;res.upper[a5]=value;++res.tightened_bounds;return true;}return false;};
auto check_consistency=[&](){for(int k=0;k<sol.free_count;++k)if(res.has_lower[k]&&res.has_upper[k]&&res.upper[k]<res.lower[k])return false;return true;};Vec<LinearConstraint>b0;b0.reserve(2*ej.size()+c2.size()+d4.size());
for(const auto&p:ej){b0.push_back({p,false});b0.push_back({p*Rat(-1),false});}for(const auto&p:c2)b0.push_back({p,false});for(const auto&p:d4)b0.push_back({p,true});for(const auto&a1:b0){const auto&p=a1.poly;{int n=sol.free_count;
Vec<Vec<Rat>>metric(n,Vec<Rat>(n));for(int i=0;i<n;++i){metric[i][i]=-p.q(i,i);for(int j=i+1;j<n;++j)metric[i][j]=metric[j][i]=-p.q(i,j)/Rat(2);}if(f21(metric)){Vec<Rat>rhs(n);for(int i=0;i<n;++i)rhs[i]=p.linear[i]/Rat(2);
auto center=f24(metric,rhs);if(center){Arr<Rat,N>cx{};for(int i=0;i<n;++i)cx[i]=(*center)[i];Rat rho=p.evaluate_exact(cx,n);if(rho.sign()<0||(a1.strict&&rho.sign()<=0)){res.infeasible=true;return res;}for(int k=0;k<n;++k){Vec<Rat>unit(n);
unit[k]=Rat(1);auto column=f24(metric,unit);if(!column)continue;Rat radius2=rho*(*column)[k];if(radius2.sign()<0)continue;Rat radius;bool got=false;if(auto enclosure=rational_sqrt_enclosure(radius2)){radius=enclosure->second;got=true;}
else{Real rv=radius2.to_real();if(std::isfinite(rv)&&rv>=0){Real rr=std::sqrt(rv);if(rr<=Real(Lim<I64>::max()/4)){radius=Rat(I64(std::ceil(rr))+1);got=true;}}}if(got){update_lower(k,(*center)[k]-radius);
update_upper(k,(*center)[k]+radius);}}}}}bool h0=false;for(int i=0;i<sol.free_count&&!h0;++i)for(int j=i+1;j<sol.free_count;++j)if(!p.q(i,j).is_zero()){h0=true;break;}if(h0)continue;Arr<bool,N>eb{};Arr<Rat,N>hc{};bool f2=true;
Rat gk=p.constant;for(int i=0;i<sol.free_count;++i){Rat q=p.q(i,i),a=p.linear[i];if(q.sign()<0){hc[i]=-(a*a)/(q*Rat(4));eb[i]=true;gk+=hc[i];}
else if(q.is_zero()&&a.is_zero()){eb[i]=true;}else{f2=false;}}if(f2&&(gk.sign()<0||(a1.strict&&gk.sign()<=0))){res.infeasible=true;return res;}for(int k=0;k<sol.free_count;++k){Rat q=p.q(k,k),a=p.linear[k];if(q.sign()>=0)continue;
bool h6=true;Rat f8=p.constant;for(int j=0;j<sol.free_count;++j)if(j!=k){if(!eb[j]){h6=false;break;}f8+=hc[j];}if(!h6)continue;Rat A=-q,B=-a,C=-f8;Rat bg=B*B-Rat(4)*A*C;if(bg.sign()<0){res.infeasible=true;return res;}
if(auto d8=rational_sqrt_enclosure(bg)){Rat cg=Rat(2)*A;Rat il=(-B-d8->second)/cg;Rat ih=(-B+d8->second)/cg;if(!res.has_lower[k])update_lower(k,il);if(!res.has_upper[k])update_upper(k,ih);}
else{Rat hu=Rat(1)+max(rational_abs(B/A),rational_abs(C/A));if(!res.has_lower[k])update_lower(k,-hu);if(!res.has_upper[k])update_upper(k,hu);}}}if(!check_consistency()){res.infeasible=true;return res;}for(int an=0;
an<GS_BOUND_PROPAGATION_ITERATIONS;++an){bool bk=false;for(const auto&a1:bi){const auto&p=a1.poly;bool f6=true;Rat ez=p.constant;for(int j=0;j<sol.free_count;++j){const Rat&a=p.linear[j];if(a.is_zero())continue;
if(a.sign()>0){if(!res.has_upper[j]){f6=false;break;}ez+=a*res.upper[j];}else{if(!res.has_lower[j]){f6=false;break;}ez+=a*res.lower[j];}}if(f6&&(ez.sign()<0||(a1.strict&&ez.sign()<=0))){res.infeasible=true;return res;}for(int k=0;
k<sol.free_count;++k){const Rat&coefficient=p.linear[k];if(coefficient.is_zero())continue;Rat f8=p.constant;bool j7=true;for(int j=0;j<sol.free_count;++j)if(j!=k){const Rat&a=p.linear[j];if(a.is_zero())continue;
if(a.sign()>0){if(!res.has_upper[j]){j7=false;break;}f8+=a*res.upper[j];}else{if(!res.has_lower[j]){j7=false;break;}f8+=a*res.lower[j];}}if(!j7)continue;Rat c6=(-f8)/coefficient;if(coefficient.sign()>0)bk=update_lower(k,c6)||bk;
else bk=update_upper(k,c6)||bk;}}if(!check_consistency()){res.infeasible=true;return res;}if(!bk)break;}res.complete=true;for(int k=0;k<sol.free_count;++k)res.complete=res.complete&&res.has_lower[k]&&res.has_upper[k];return res;}
template<int N>struct T8{Vec<Arr<Iv,N>>primal_boxes;int active_sets_tested{0};int certified_points{0};bool truncated{false};};
template<int N>inline T8<N>f2a(const Vec<Qp<N>>&eqs,const Vec<Qp<N>>&geq,const Vec<Qp<N>>&gtr,const Qp<N>&goal,const T7<N>&i3,int nvar,bool a6){T8<N>res;
#if !GS_ENABLE_KKT_OPTIMIZATION || !GS_ENABLE_LEVENBERG_MARQUARDT || !GS_ENABLE_INTERVAL_CERTIFICATION
(void)eqs;(void)geq;(void)gtr;(void)goal;(void)i3;(void)nvar;(void)a6;return res;
#else
if(nvar<=0||nvar>GS_INTERVAL_BRANCH_MAX_VARIABLES||!i3.complete)return res;Arr<Iv,N>ai{};for(int i=0;i<nvar;++i){ai[i]=Iv(i3.lower[i].to_real(),i3.upper[i].to_real());if(ai[i].upper<ai[i].lower)return res;}Vec<Qp<N>>ed;
for(const auto&a8:eqs){if(a8.is_constant(nvar)){if(!a8.constant.is_zero())return res;continue;}if(!f16<N>(ed,a8,nvar))ed.push_back(a8);}
struct ActiveAtom{int index{-1};Qp<N>poly;};Vec<ActiveAtom>jd;Vec<Qp<N>>ct=ed;int fn=0;for(int i=0;i<int(geq.size())&&fn<GS_KKT_MAX_CLOSED_INEQUALITIES;++i){Iv range=evaluate_interval<N>(geq[i],ai,nvar);
if(range.lower>0||range.upper<0)continue;ActiveAtom active;active.index=i;active.poly=geq[i];jd.push_back(std::move(active));++fn;}if(int(ct.size())>nvar)return res;int gj=nvar-int(ct.size());Vec<Vec<int>>e8;Vec<int>io;
std::function<void(int,int)>choose_exact=[&](int jw,int hs){if(int(e8.size())>=GS_KKT_MAX_ACTIVE_SETS){res.truncated=true;return;}if(hs==0){e8.push_back(io);return;}for(int i=jw;i<int(jd.size());++i){io.push_back(i);
choose_exact(i+1,hs-1);io.pop_back();if(int(e8.size())>=GS_KKT_MAX_ACTIVE_SETS)return;}};for(int count=0;count<=gj&&int(e8.size())<GS_KKT_MAX_ACTIVE_SETS;++count)choose_exact(0,count);
auto affineGrad=[&](const Qp<N>&poly,int a5,Real sign){Aff<N>gradient;gradient.constant=poly.linear[a5]*Rat(sign<0?-1:1);Rat multiplier(sign<0?-1:1);for(int j=0;j<nvar;++j){Rat coefficient=(j==a5?poly.q(a5,a5)*Rat(2):poly.q(a5,j));
gradient.coefficient[j]=coefficient*multiplier;}return gradient;};auto addBox=[&](const Arr<Iv,N>&box){for(const auto&b5:res.primal_boxes){bool gl=true;for(int i=0;i<nvar;++i){Real a=box[i].midpoint(),b=b5[i].midpoint();
if(fabs(a-b)>GS_NUMERIC_CLUSTER_TOL*(1+fabs(a)+fabs(b))){gl=false;break;}}if(gl)return;}res.primal_boxes.push_back(box);++res.certified_points;};for(const auto&hn:e8){if(++res.active_sets_tested>GS_KKT_MAX_ACTIVE_SETS){res.truncated=true;break;
}Vec<Qp<N>>c1=ct;Vec<bool>multiplier_nonnegative(c1.size(),false);Vec<bool>active_closed(geq.size(),false);for(int ir:hn){const auto&k2=jd[ir];c1.push_back(k2.poly);multiplier_nonnegative.push_back(true);active_closed[k2.index]=true;}
int dv=int(c1.size());int be=nvar+dv;if(dv>nvar||be>N||be>GS_LM_MAX_FREE_VARIABLES)continue;Vec<Qp<N>>dn=c1;Vec<Qp<N>>co;Vec<Qp<N>>fz;for(int i=0;i<int(geq.size());++i)if(!active_closed[i])co.push_back(geq[i]);
for(const auto&a1:gtr)fz.push_back(a1);Real hh=a6?1.0L:-1.0L;for(int a5=0;a5<nvar;++a5){Aff<N>em=affineGrad(goal,a5,hh);Qp<N>dh;dh.constant=em.constant;dh.linear=em.coefficient;for(int a1=0;a1<dv;++a1){int ea=nvar+a1;
const auto&h=c1[a1];dh.linear[ea]-=h.linear[a5];for(int j=0;j<nvar;++j){Rat g3=(j==a5?h.q(a5,a5)*Rat(2):h.q(a5,j));dh.q(ea,j)-=g3;}if(multiplier_nonnegative[a1])co.push_back(Qp<N>::variable_poly(ea));}dn.push_back(std::move(dh));}
Vec<Arr<Real,N>>e9;auto addStart=[&](Arr<Real,N>value){if(int(e9.size())>=GS_KKT_STARTS)return;for(const auto&b5:e9){bool gl=true;for(int i=0;i<be;++i)if(fabs(b5[i]-value[i])>1e-14L*(1+fabs(b5[i])+fabs(value[i]))){gl=false;
break;}if(gl)return;}e9.push_back(value);};Arr<Real,N>d0{};for(int i=0;i<nvar;++i)d0[i]=ai[i].midpoint();addStart(d0);for(int i=0;i<nvar;++i){auto h7=d0,h3=d0;h7[i]=ai[i].lower;h3[i]=ai[i].upper;addStart(h7);addStart(h3);}
if(nvar<=4){int i1=1<<nvar;for(int i9=0;i9<i1;++i9){auto ja=d0;for(int i=0;i<nvar;++i)ja[i]=(i9>>i&1)?ai[i].upper:ai[i].lower;addStart(ja);}}auto hm=f20<N>(dn,be);for(auto value:hm)addStart(value);int i4=0;
for(auto a3:e9){if(i4++>=GS_KKT_STARTS)break;for(int i=0;i<nvar;++i){a3[i]=std::clamp(a3[i],ai[i].lower,ai[i].upper);}Real residual=0;if(!f1f<N>(dn,co,fz,a3,be,&residual))continue;bool gf=true;
for(int i=0;i<nvar;++i){Real hr=1e-9L*(1+fabs(a3[i]));if(a3[i]<ai[i].lower-hr||a3[i]>ai[i].upper+hr){gf=false;break;}}if(!gf)continue;auto cl=f17<N>(dn,co,fz,a3,be);if(!cl)continue;Arr<Iv,N>hf{};bool ex=true;
for(int i=0;i<nvar;++i){Real lo=max((*cl)[i].lower,ai[i].lower);Real hi=min((*cl)[i].upper,ai[i].upper);if(lo>hi){ex=false;break;}hf[i]=Iv(lo,hi);}if(ex)addBox(hf);}}return res;
#endif
}
template<int N>inline T8<N>f2j(const Vec<Qp<N>>&eqs,const Vec<Qp<N>>&geq,const Vec<Qp<N>>&gtr,const Qp<N>&goal,const T7<N>&bounds,int nvar,bool minimize){T8<N>res;
#if !GS_ENABLE_FRITZ_JOHN_OPTIMIZATION || !GS_ENABLE_LEVENBERG_MARQUARDT || !GS_ENABLE_INTERVAL_CERTIFICATION
(void)eqs;(void)geq;(void)gtr;(void)goal;(void)bounds;(void)nvar;(void)minimize;return res;
#else
if(nvar<=0||nvar>GS_INTERVAL_BRANCH_MAX_VARIABLES||!bounds.complete)return res;Arr<Iv,N>domain{};for(int i=0;i<nvar;++i){domain[i]=Iv(bounds.lower[i].to_real(),bounds.upper[i].to_real());if(domain[i].upper<domain[i].lower)return res;}
Vec<Qp<N>>base;for(const auto&p:eqs){if(p.is_constant(nvar)){if(!p.constant.is_zero())return res;}
else if(!f16<N>(base,p,nvar))base.push_back(p);}if((int)base.size()>nvar)return res;
struct Atom{int source{-1};Qp<N>p;};Vec<Atom>atoms;for(int i=0;i<(int)geq.size();++i){Iv r=evaluate_interval<N>(geq[i],domain,nvar);if(r.lower<=0&&r.upper>=0)atoms.push_back({i,geq[i]});}for(int i=0;i<nvar;++i){Qp<N>lo=Qp<N>::variable_poly(i);
lo.constant=-bounds.lower[i];Qp<N>hi=Qp<N>::variable_poly(i)*Rat(-1);hi.constant=bounds.upper[i];atoms.push_back({-1,std::move(lo)});atoms.push_back({-1,std::move(hi)});}int max_active=nvar-(int)base.size();Vec<Vec<int>>sets;Vec<int>cur;
std::function<void(int,int)>choose=[&](int at,int left){if((int)sets.size()>=GS_FJ_MAX_ACTIVE_SETS){res.truncated=true;return;}if(!left){sets.push_back(cur);return;}for(int i=at;i<(int)atoms.size();++i){cur.push_back(i);choose(i+1,left-1);
cur.pop_back();if((int)sets.size()>=GS_FJ_MAX_ACTIVE_SETS)return;}};for(int k=0;k<=max_active&&sets.size()<GS_FJ_MAX_ACTIVE_SETS;++k)choose(0,k);auto add_box=[&](const Arr<Iv,N>&box){for(const auto&old:res.primal_boxes){bool same=true;
for(int i=0;i<nvar;++i){Real a=box[i].midpoint(),b=old[i].midpoint();if(fabs(a-b)>GS_NUMERIC_CLUSTER_TOL*(1+fabs(a)+fabs(b))){same=false;break;}}if(same)return;}res.primal_boxes.push_back(box);++res.certified_points;};
Real objective_sign=minimize?1.0L:-1.0L;for(const auto&set:sets){if(++res.active_sets_tested>GS_FJ_MAX_ACTIVE_SETS){res.truncated=true;break;}Vec<Qp<N>>active=base;Vec<bool>nonnegative(active.size(),false);Vec<bool>used_ge(geq.size(),false);
for(int id:set){active.push_back(atoms[id].p);nonnegative.push_back(true);if(atoms[id].source>=0)used_ge[atoms[id].source]=true;}int m=(int)active.size(),lambda0=nvar,total=nvar+1+m;if(total>N||total>GS_LM_MAX_FREE_VARIABLES)continue;
for(int chart=0;chart<=m;++chart){int chart_var=lambda0+chart;Vec<Qp<N>>system=active,ge,gt=gtr;for(int i=0;i<(int)geq.size();++i)if(!used_ge[i])ge.push_back(geq[i]);ge.push_back(Qp<N>::variable_poly(lambda0));
for(int i=0;i<m;++i)if(nonnegative[i])ge.push_back(Qp<N>::variable_poly(lambda0+1+i));for(int x=0;x<nvar;++x){Qp<N>stationary;Rat sg(objective_sign<0?-1:1);stationary.linear[lambda0]+=goal.linear[x]*sg;
for(int j=0;j<nvar;++j){Rat c=(j==x?goal.q(x,x)*Rat(2):goal.q(x,j))*sg;stationary.q(lambda0,j)+=c;}for(int a=0;a<m;++a){int lv=lambda0+1+a;stationary.linear[lv]-=active[a].linear[x];
for(int j=0;j<nvar;++j){Rat c=(j==x?active[a].q(x,x)*Rat(2):active[a].q(x,j));stationary.q(lv,j)-=c;}}system.push_back(std::move(stationary));}Qp<N>normalization=Qp<N>::variable_poly(chart_var);normalization.constant=Rat(-1);
system.push_back(std::move(normalization));Vec<Arr<Real,N>>starts;auto add_start=[&](Arr<Real,N>v){if((int)starts.size()>=GS_FJ_STARTS)return;v[chart_var]=1;for(const auto&w:starts){bool same=true;
for(int i=0;i<total;++i)if(fabs(v[i]-w[i])>1e-14L*(1+fabs(v[i])+fabs(w[i]))){same=false;break;}if(same)return;}starts.push_back(v);};Arr<Real,N>mid{};for(int i=0;i<nvar;++i)mid[i]=domain[i].midpoint();add_start(mid);
for(int i=0;i<nvar;++i){auto a=mid,b=mid;a[i]=domain[i].lower;b[i]=domain[i].upper;add_start(a);add_start(b);}for(auto v:f20<N>(system,total))add_start(v);int tried=0;for(auto start:starts){if(tried++>=GS_FJ_STARTS)break;
for(int i=0;i<nvar;++i)start[i]=std::clamp(start[i],domain[i].lower,domain[i].upper);start[chart_var]=1;Real residual=0;if(!f1f<N>(system,ge,gt,start,total,&residual))continue;auto cert=f17<N>(system,ge,gt,start,total);if(!cert)continue;
Arr<Iv,N>box{};bool ok=true;for(int i=0;i<nvar;++i){Real lo=max((*cert)[i].lower,domain[i].lower),hi=min((*cert)[i].upper,domain[i].upper);if(lo>hi){ok=false;break;}box[i]=Iv(lo,hi);}if(ok)add_box(box);}}}return res;
#endif
}
struct UniPoly{Vec<Rat>coefficient;UniPoly()=default;explicit UniPoly(const Rat&c):coefficient{c}{trim();}UniPoly(std::initializer_list<Rat>c):coefficient(c){trim();}
void trim(){while(!coefficient.empty()&&coefficient.back().is_zero())coefficient.pop_back();}
bool is_zero()const{return coefficient.empty();}
int degree()const{return int(coefficient.size())-1;}
Rat leading()const{return is_zero()?Rat(0):coefficient.back();}
Rat at(int i)const{return i<0||i>=int(coefficient.size())?Rat(0):coefficient[i];}
Rat&at_mut(int i){if(i>=int(coefficient.size()))coefficient.resize(i+1);return coefficient[i];}
Rat evaluate(const Rat&x)const{Rat value;for(int i=degree();i>=0;--i)value=value*x+coefficient[i];return value;}
Real evaluate(Real x)const{Real value=0;for(int i=degree();i>=0;--i)value=value*x+coefficient[i].to_real();return value;}};using Up=UniPoly;
inline Up operator+(const Up&a,const Up&b){Up r;r.coefficient.resize(max(a.coefficient.size(),b.coefficient.size()));for(int i=0;i<int(r.coefficient.size());++i)r.coefficient[i]=a.at(i)+b.at(i);r.trim();return r;}
inline Up operator-(const Up&a,const Up&b){Up r;r.coefficient.resize(max(a.coefficient.size(),b.coefficient.size()));for(int i=0;i<int(r.coefficient.size());++i)r.coefficient[i]=a.at(i)-b.at(i);r.trim();return r;}
inline Up operator-(const Up&a){Up r=a;for(auto&x:r.coefficient)x=-x;return r;}
inline Up operator*(const Up&a,const Up&b){if(a.is_zero()||b.is_zero())return{};Up r;r.coefficient.assign(a.degree()+b.degree()+1,Rat(0));for(int i=0;i<=a.degree();++i)for(int j=0;
j<=b.degree();++j)r.coefficient[i+j]+=a.coefficient[i]*b.coefficient[j];r.trim();return r;}
inline Up operator*(const Up&a,const Rat&k){if(a.is_zero()||k.is_zero())return{};Up r=a;for(auto&x:r.coefficient)x*=k;r.trim();return r;}
inline Up operator/(const Up&a,const Rat&k){if(k.is_zero())throw DomainErr("polynomial division by zero scalar");Up r=a;for(auto&x:r.coefficient)x/=k;r.trim();return r;}
inline Up poly_shift_scale(const Up&p,int i5,const Rat&ac){if(p.is_zero()||ac.is_zero())return{};Up r;r.coefficient.assign(p.coefficient.size()+i5,Rat(0));for(int i=0;i<=p.degree();++i)r.coefficient[i+i5]=p.coefficient[i]*ac;r.trim();return r;}
inline pair<Up,Up>poly_divmod(Up a,const Up&b){if(b.is_zero())throw DomainErr("polynomial division by zero");Up q;if(a.degree()<b.degree())return{q,a};q.coefficient.assign(a.degree()-b.degree()+1,Rat(0));
while(!a.is_zero()&&a.degree()>=b.degree()){int i5=a.degree()-b.degree();Rat ec=a.leading()/b.leading();q.coefficient[i5]=ec;
a.coefficient.pop_back();
for(int j=0;j<b.degree();++j)a.coefficient[i5+j]-=b.coefficient[j]*ec;
a.trim();}q.trim();a.trim();return{q,a};}
inline Up poly_derivative(const Up&p){if(p.degree()<=0)return{};Up r;r.coefficient.resize(p.degree());for(int i=1;i<=p.degree();++i)r.coefficient[i-1]=p.coefficient[i]*Rat(i);r.trim();return r;}
inline Up f2b(Up p){if(p.is_zero())return p;Rat ac=rational_abs(p.leading());return p/ac;}
inline Up poly_monic(Up p){if(p.is_zero())return p;return p/p.leading();}
inline Up poly_gcd(Up a,Up b){while(!b.is_zero()){auto[q,r]=poly_divmod(a,b);(void)q;a=std::move(b);b=std::move(r);}
return poly_monic(std::move(a));}
inline Up f2c(const Up&p){if(p.degree()<=0)return p;Up d=poly_derivative(p);Up g=poly_gcd(p,d);if(g.degree()==0)return p;return poly_divmod(p,g).first;}
inline Up poly_pow(Up dg,int gp){Up res(Rat(1));while(gp>0){if(gp&1)res=res*dg;gp>>=1;if(gp)dg=dg*dg;}return res;}
inline Vec<Up>sturm_sequence(const Up&input){Up p=f2c(input);p=f2b(std::move(p));Vec<Up>am;if(p.is_zero())return am;am.push_back(p);Up d=poly_derivative(p);if(d.is_zero())return am;am.push_back(f2b(std::move(d)));
while(!am.back().is_zero()){auto[q,ht]=poly_divmod(am[am.size()-2],am.back());(void)q;if(ht.is_zero())break;am.push_back(f2b(-ht));}return am;}
// Horner without reduction. The implicit denominator stays positive.
inline int scaled_sign(const Up&p,const Integer&x,const Integer&den){
	Integer n=0,d=1;
	for(int i=p.degree();i>=0;--i){
		const auto&c=p.coefficient[i];
		if(i<p.degree()){n*=x;d*=den;}
		if(c.den!=1)n*=c.den;
		n+=c.num*d;
		if(c.den!=1)d*=c.den;
	}
	return integer_sign(n);
}
inline int poly_sign(const Up&p,const Rat&x){
	try{return scaled_sign(p,x.num,x.den);}
	catch(const IntegerOverflow&){return p.evaluate(x).sign();}
}
inline int sturm_variations(const Vec<Up>&am,const Rat&x){int hg=0;int ix=0;for(const auto&p:am){int current=poly_sign(p,x);if(current==0)continue;if(hg!=0&&current!=hg)++ix;hg=current;}return ix;}
inline int sturm_root_count(const Vec<Up>&am,const Rat&left,const Rat&right){return sturm_variations(am,left)-sturm_variations(am,right);}
struct RootInterval{Rat left{};Rat right{};Real approximation{Lim<Real>::quiet_NaN()};int multiplicity{1};Real midpoint()const{return std::isfinite(approximation)?approximation:((left+right)/Rat(2)).to_real();}};
enum class T9:uint8_t{Infeasible,Unknown,Feasible};
template<int N>inline T9 f30(const Vec<Qp<N>>&geq,const Vec<Qp<N>>&gtr,const RootInterval&d8){
#if !GS_ENABLE_INTERVAL_CERTIFICATION
(void)geq;(void)gtr;(void)d8;return T9::Unknown;
#else
Arr<Iv,N>box{};box[0]=Iv(d8.left.to_real(),d8.right.to_real());bool cl=true;for(const auto&a1:geq){Iv value=evaluate_interval<N>(a1,box,1);if(value.upper<0)return T9::Infeasible;if(value.lower<0)cl=false;}
for(const auto&a1:gtr){Iv value=evaluate_interval<N>(a1,box,1);if(value.upper<=0)return T9::Infeasible;if(value.lower<=0)cl=false;}return cl?T9::Feasible:T9::Unknown;
#endif
}template<int N>inline bool f31(const Vec<Qp<N>>&geq,const Vec<Qp<N>>&gtr,const RootInterval&d8){
#if !GS_ENABLE_INTERVAL_CERTIFICATION
(void)geq;(void)gtr;(void)d8;return false;
#else
return f30<N>(geq,gtr,d8)==T9::Feasible;
#endif
}
inline Rat nonroot_split(const Up&p,const Rat&left,const Rat&right){for(int cg=2;cg<=24;++cg){for(int eg=1;eg<cg;++eg){Rat b1=(left*Rat(cg-eg)+right*Rat(eg))/Rat(cg);if(poly_sign(p,b1))return b1;}}
throw std::runtime_error("failed to choose a non-root interval split");}
inline Integer f2d(const Up&p){if(p.degree()<=0)return Integer(0);Rat k5=rational_abs(p.leading());Integer ez=0;for(int i=0;i<p.degree();++i){Rat iu=rational_abs(p.coefficient[i])/k5;Integer i2=iu.num/iu.den;if(iu.num%iu.den!=0)++i2;
if(i2>ez)ez=i2;}return ez+1;}
inline RootInterval f2e(const Up&p,const Vec<Up>&am,RootInterval ba,int jv=GS_ROOT_REFINE_STEPS){
// Sturm isolation already proved that this interval has just one distinct root.
// The first sequence member is square-free even for repeated roots of p.
if(jv>0&&!am.empty()){
	const auto&q=am.front();
	int side=poly_sign(q,ba.left);
	// Keep one positive denominator for both endpoints until the last bisection.
	try{
		Integer l=ba.left.num*ba.right.den,r=ba.right.num*ba.left.den,d=ba.left.den*ba.right.den;
		int steps=0;
		for(;steps<jv;++steps){
			Integer m=l+r,twice=d*2;
			int s=scaled_sign(q,m,twice);
			if(!s)break;
			if(s==side){l=m;r*=2;}else{r=m;l*=2;}
			d=std::move(twice);
		}
		Rat a(l,d),b(r,d);
		ba.left=std::move(a);ba.right=std::move(b);jv-=steps;
	}catch(const IntegerOverflow&){/* Retry with reduced fractions. */}
	for(int i=0;i<jv;++i){
		Rat m=(ba.left+ba.right)/Rat(2);
		int sign=poly_sign(q,m);
		if(!sign){m=nonroot_split(q,ba.left,ba.right);sign=poly_sign(q,m);}
		(sign==side?ba.left:ba.right)=std::move(m);
	}
}

Real left=ba.left.to_real(),right=ba.right.to_real();Real fl=p.evaluate(left),fr=p.evaluate(right);auto sign=[](Real x){return(x>0)-(x<0);};if(sign(fl)==0)ba.approximation=left;else if(sign(fr)==0)ba.approximation=right;
else if(sign(fl)!=sign(fr)){for(int an=0;an<128;++an){Real b1=(left+right)/2;if(b1==left||b1==right)break;Real fm=p.evaluate(b1);if(sign(fm)==0){left=right=b1;break;}if(sign(fm)==sign(fl)){left=b1;fl=fm;}else{right=b1;fr=fm;}}ba.approximation=(left+right)/2;}
else{Up in=poly_derivative(p);Real x=(left+right)/2;for(int an=0;an<40;++an){Real fx=p.evaluate(x),dx=in.evaluate(x);if(dx==0||!std::isfinite(dx))break;Real h9=x-fx/dx;if(!(left<=h9&&h9<=right)||!std::isfinite(h9))h9=(left+right)/2;
if(fabs(h9-x)<=1e-19L*(1+fabs(x))){x=h9;break;}x=h9;}ba.approximation=x;}return ba;}
inline Vec<RootInterval>f2f(const Up&input){Up p=f2c(input);p.trim();Vec<RootInterval>eo;if(p.degree()<=0)return eo;auto am=sturm_sequence(p);Integer f3=f2d(p);if(f3<1)f3=1;Rat left(-f3,Integer(1));Rat right(f3,Integer(1));
while(p.evaluate(left).is_zero()||p.evaluate(right).is_zero()){++f3;left=Rat(-f3,Integer(1));right=Rat(f3,Integer(1));}
struct Pending{Rat left,right;int count,depth;};Vec<Pending>cw;int h4=sturm_root_count(am,left,right);if(h4==0)return eo;cw.push_back({left,right,h4,0});while(!cw.empty()){Pending current=cw.back();cw.pop_back();
if(current.count==1){eo.push_back(f2e(p,am,{current.left,current.right}));if(int(eo.size())>GS_MAX_ROOT_INTERVALS)throw std::length_error("GS_MAX_ROOT_INTERVALS exceeded");continue;}
if(current.depth>512)throw std::runtime_error("Sturm isolation depth exceeded");Rat b1=nonroot_split(p,current.left,current.right);int en=sturm_root_count(am,current.left,b1);int h5=current.count-en;
if(h5>0)cw.push_back({b1,current.right,h5,current.depth+1});if(en>0)cw.push_back({current.left,b1,en,current.depth+1});}std::sort(eo.begin(),eo.end(),[](const RootInterval&a,const RootInterval&b){return a.left<b.left;});
// Each gcd layer contains the roots whose multiplicity is one higher.
if(p.degree()<input.degree()&&!eo.empty()){
	Up chain=poly_gcd(input,poly_derivative(input));
	while(chain.degree()>0){
		auto seq=sturm_sequence(chain);
		for(auto&root:eo)root.multiplicity+=sturm_root_count(seq,root.left,root.right);
		chain=poly_gcd(chain,poly_derivative(chain));
	}
}
return eo;}
inline Vec<RootInterval>isolate_real_roots(const Up&poly){return f2f(poly);}
template<int N>Arr<Up,3>f32(const Qp<N>&p,int b7,int az){Arr<Up,3>res;res[0].at_mut(0)=p.constant;res[0].at_mut(1)=p.linear[b7];res[0].at_mut(2)=p.q(b7,b7);res[1].at_mut(0)=p.linear[az];res[1].at_mut(1)=p.q(b7,az);res[2].at_mut(0)=p.q(az,az);
for(auto&q:res)q.trim();return res;}
inline Up f33(const Vec<Vec<Up>>&mtx){const int n=int(mtx.size());if(n==0)return Up(Rat(1));Vec<int>permutation(n);for(int i=0;i<n;++i)permutation[i]=i;Up b6;do{int hk=0;
for(int i=0;i<n;++i)for(int j=i+1;j<n;++j)if(permutation[i]>permutation[j])++hk;Up term(Rat(1));for(int row=0;row<n;++row)term=term*mtx[row][permutation[row]];b6=(hk&1)?b6-term:b6+term;}
while(std::next_permutation(permutation.begin(),permutation.end()));b6.trim();return b6;}
template<int N>struct Ta{Rat center_value{};Rat radius_squared{};Up characteristic;Vec<RootInterval>roots;int variables{0};};
template<int N>inline Opt<Ta<N>>f34(const Qp<N>&g0,const Qp<N>&goal,int nvar,bool fo=true){
#if !GS_ENABLE_ELLIPSOID_QUADRATIC_OPTIMIZATION
(void)g0;(void)goal;(void)nvar;(void)fo;return nullopt;
#else
if(nvar<=1||nvar>GS_ELLIPSOID_QUADRATIC_MAX_VARIABLES)return nullopt;Qp<N>a8=g0;Vec<Vec<Rat>>metric(nvar,Vec<Rat>(nvar));auto fill_matrix=[&](const Qp<N>&poly,Vec<Vec<Rat>>&mtx){for(int i=0;i<nvar;++i){mtx[i][i]=poly.q(i,i);for(int j=i+1;j<nvar;
++j)mtx[i][j]=mtx[j][i]=poly.q(i,j)/Rat(2);}};fill_matrix(a8,metric);if(!f21(metric)){if(!fo)return nullopt;a8=a8*Rat(-1);fill_matrix(a8,metric);if(!f21(metric))return nullopt;}Vec<Rat>center_rhs(nvar);
for(int i=0;i<nvar;++i)center_rhs[i]=-a8.linear[i]/Rat(2);auto gd=f24(metric,center_rhs);if(!gd)return nullopt;Arr<Rat,N>as{};for(int i=0;i<nvar;++i)as[i]=(*gd)[i];Rat rad2=-a8.evaluate_exact(as,nvar);
if(rad2.sign()<0)return nullopt;for(int i=0;i<nvar;++i){Rat gradient=goal.linear[i]+Rat(2)*goal.q(i,i)*as[i];for(int j=0;j<nvar;++j)if(j!=i)gradient+=goal.q(i,j)*as[j];if(!gradient.is_zero())return nullopt;}Ta<N>res;
res.center_value=goal.evaluate_exact(as,nvar);res.radius_squared=rad2;res.variables=nvar;if(rad2.is_zero())return res;Vec<Vec<Rat>>objective_matrix(nvar,Vec<Rat>(nvar));fill_matrix(goal,objective_matrix);
Vec<Vec<Up>>pencil(nvar,Vec<Up>(nvar));for(int i=0;i<nvar;++i)for(int j=0;j<nvar;++j){pencil[i][j].at_mut(0)=objective_matrix[i][j];pencil[i][j].at_mut(1)=-metric[i][j];pencil[i][j].trim();}res.characteristic=f33(pencil);
res.characteristic.trim();if(res.characteristic.degree()<=0)return nullopt;res.roots=f2f(res.characteristic);if(res.roots.empty())return nullopt;return res;
#endif
}
struct Tb{bool exact{false};Rat exact_value{};Rat lower{};Rat upper{};};
template<int N>inline Tb f35(const Ta<N>&ak,bool iw){Tb res;Up cr=f2c(ak.characteristic);if(cr.degree()==1){res.exact=true;res.exact_value=-cr.at(0)/cr.at(1);res.lower=res.upper=res.exact_value;return res;}
if(cr.degree()==2){Rat a=cr.at(2),b=cr.at(1),c=cr.at(0);Rat bg=b*b-Rat(4)*a*c;if(auto d8=rational_sqrt_exact(bg)){Rat first=(-b-*d8)/(Rat(2)*a);Rat second=(-b+*d8)/(Rat(2)*a);if(second<first)std::swap(first,second);res.exact=true;
res.exact_value=iw?first:second;res.lower=res.upper=res.exact_value;return res;}}auto am=sturm_sequence(ak.characteristic);RootInterval ci=iw?ak.roots.front():ak.roots.back();ci=f2e(ak.characteristic,am,ci,GS_OPTIMIZATION_ROOT_REFINE_STEPS);
if(ci.left.sign()<0&&ci.right.sign()>0&&ak.characteristic.evaluate(Rat(0)).is_zero()){res.exact=true;res.exact_value=Rat(0);res.lower=res.upper=Rat(0);return res;}res.lower=ci.left;res.upper=ci.right;return res;}
template<int N>inline OptRes f36(const Ta<N>&ak,const Tb&bw,bool attained){OptRes res;if(bw.exact){Rat jg=ak.center_value+ak.radius_squared*bw.exact_value;res.value=res.lower_bound=res.upper_bound=jg.to_real();
res.status=attained?St::ExactRational:St::OptimumNotAttained;}else{Rat lower=ak.center_value+ak.radius_squared*bw.lower;Rat upper=ak.center_value+ak.radius_squared*bw.upper;if(upper<lower)std::swap(lower,upper);res.lower_bound=lower.to_real();
res.upper_bound=upper.to_real();res.value=(res.lower_bound+res.upper_bound)/2;res.error_bound=(res.upper_bound-res.lower_bound)/2;res.status=attained?St::VerifiedNumeric:St::OptimumNotAttained;}
res.candidate_count=uint16_t(ak.roots.size());res.local_dimension=int16_t(ak.variables-1);res.feasibility_certified=res.optimality_certified=true;res.attained=attained;return res;}
inline Iv f3g(const Up&p,const Iv&x){Iv v(0);for(int i=p.degree();i>=0;--i)v=v*x+Iv(p.at(i).to_real());return v;}
inline Opt<Iv>f3h(const Iv&a,const Iv&b){if(b.lower<=0&&0<=b.upper)return nullopt;Iv r(interval_down(1/b.upper),interval_up(1/b.lower));if(r.upper<r.lower)std::swap(r.lower,r.upper);return a*r;}
struct Tc{bool consistent{false};Vec<Rat>particular;Vec<Vec<Rat>>nullspace;};
inline Tc f3i(const Vec<Vec<Rat>>&a,const Vec<Rat>&b){Tc out;int n=int(a.size());if(int(b.size())!=n)return out;Vec<Vec<Rat>>m(n,Vec<Rat>(n+1));for(int i=0;i<n;++i){if(int(a[i].size())!=n)return out;
for(int j=0;j<n;++j)m[i][j]=a[i][j];m[i][n]=b[i];}auto rr=rref(std::move(m),n);if(rr.inconsistent)return out;out.consistent=true;out.particular.assign(n,Rat(0));
for(int row=0;row<rr.rank;++row)out.particular[rr.pivot_column[row]]=rr.rref[row][n];for(int free_col:rr.free_column){Vec<Rat>v(n);v[free_col]=Rat(1);for(int row=0;row<rr.rank;++row)v[rr.pivot_column[row]]=-rr.rref[row][free_col];
out.nullspace.push_back(std::move(v));}return out;}
struct Td{bool consistent{false};Vec<Real>particular;Vec<Vec<Real>>nullspace;};
inline Td f3j(Vec<Vec<Real>>a,Vec<Real>b,Real rel=1e-11L){Td out;int n=int(a.size());if(int(b.size())!=n)return out;Vec<Vec<Real>>m(n,Vec<Real>(n+1));Real scale=1;
for(int i=0;i<n;++i){if(int(a[i].size())!=n)return out;for(int j=0;j<n;++j){m[i][j]=a[i][j];scale=max(scale,fabs(a[i][j]));}m[i][n]=b[i];scale=max(scale,fabs(b[i]));}Real tol=rel*scale;Vec<int>pivot;int row=0;
for(int col=0;col<n&&row<n;++col){int q=row;for(int i=row+1;i<n;++i)if(fabs(m[i][col])>fabs(m[q][col]))q=i;if(fabs(m[q][col])<=tol)continue;std::swap(m[q],m[row]);Real inv=1/m[row][col];for(int j=col;j<=n;++j)m[row][j]*=inv;
for(int i=0;i<n;++i)if(i!=row){Real t=m[i][col];if(fabs(t)<=tol)continue;for(int j=col;j<=n;++j)m[i][j]-=t*m[row][j];}pivot.push_back(col);++row;}for(int i=row;i<n;++i){Real s=0;for(int j=0;j<n;++j)s=max(s,fabs(m[i][j]));
if(s<=tol&&fabs(m[i][n])>tol)return out;}Vec<bool>is_pivot(n,false);for(int c:pivot)is_pivot[c]=true;out.consistent=true;out.particular.assign(n,0);for(int i=0;i<row;++i)out.particular[pivot[i]]=m[i][n];
for(int f=0;f<n;++f)if(!is_pivot[f]){Vec<Real>v(n);v[f]=1;for(int i=0;i<row;++i)v[pivot[i]]=-m[i][f];out.nullspace.push_back(std::move(v));}return out;}
template<class T>inline T f3k(const Vec<Vec<T>>&a,const Vec<T>&x,const Vec<T>&y){T s{};int n=int(a.size());for(int i=0;i<n;++i)for(int j=0;j<n;++j)s+=x[i]*a[i][j]*y[j];return s;}
template<int N>struct Te{int variables{0};Rat radius_squared{};Rat center_value{};Arr<Rat,N>center{};Vec<Vec<Rat>>metric,objective_matrix;Vec<Rat>gradient,rhs;Up determinant,secular,regular,singular;Vec<Up>numerator;};
template<int N>inline Opt<Te<N>>f3l(const Qp<N>&g0,const Qp<N>&goal,int nvar,bool allow_flip=true){
#if !GS_ENABLE_GENERAL_ELLIPSOID_QUADRATIC_OPTIMIZATION
(void)g0;(void)goal;(void)nvar;(void)allow_flip;return nullopt;
#else
if(nvar<=1||nvar>GS_GENERAL_ELLIPSOID_MAX_VARIABLES)return nullopt;Qp<N>g=g0;Te<N>out;out.variables=nvar;auto fill=[&](const Qp<N>&p,Vec<Vec<Rat>>&m){m.assign(nvar,Vec<Rat>(nvar));for(int i=0;i<nvar;++i){m[i][i]=p.q(i,i);for(int j=i+1;j<nvar;
++j)m[i][j]=m[j][i]=p.q(i,j)/Rat(2);}};fill(g,out.metric);if(!f21(out.metric)){if(!allow_flip)return nullopt;g=g*Rat(-1);fill(g,out.metric);if(!f21(out.metric))return nullopt;}Vec<Rat>cr(nvar);for(int i=0;i<nvar;++i)cr[i]=-g.linear[i]/Rat(2);
auto c=f24(out.metric,cr);if(!c)return nullopt;for(int i=0;i<nvar;++i)out.center[i]=(*c)[i];out.radius_squared=-g.evaluate_exact(out.center,nvar);if(out.radius_squared.sign()<0)return out;fill(goal,out.objective_matrix);
out.center_value=goal.evaluate_exact(out.center,nvar);out.gradient.assign(nvar,Rat(0));out.rhs.assign(nvar,Rat(0));bool nonzero=false;for(int i=0;i<nvar;++i){Rat d=goal.linear[i];
for(int j=0;j<nvar;++j)d+=Rat(2)*out.objective_matrix[i][j]*out.center[j];out.gradient[i]=d;out.rhs[i]=-d/Rat(2);nonzero=nonzero||!d.is_zero();}if(!nonzero)return nullopt;Vec<Vec<Up>>m(nvar,Vec<Up>(nvar));for(int i=0;i<nvar;++i)for(int j=0;
j<nvar;++j){m[i][j].at_mut(0)=out.objective_matrix[i][j];m[i][j].at_mut(1)=-out.metric[i][j];m[i][j].trim();}out.determinant=f33(m);out.determinant.trim();if(out.determinant.is_zero())return nullopt;out.numerator.resize(nvar);for(int col=0;
col<nvar;++col){auto mi=m;for(int row=0;row<nvar;++row)mi[row][col]=Up(out.rhs[row]);out.numerator[col]=f33(mi);}out.secular=-(out.determinant*out.determinant)*out.radius_squared;
for(int i=0;i<nvar;++i)for(int j=0;j<nvar;++j)if(!out.metric[i][j].is_zero())out.secular=out.secular+(out.numerator[i]*out.numerator[j])*out.metric[i][j];out.secular.trim();if(out.secular.is_zero())return nullopt;
Up ss=f2c(out.secular),sd=f2c(out.determinant);out.singular=poly_gcd(ss,sd);out.regular=poly_divmod(ss,out.singular).first;out.regular.trim();out.singular.trim();return out;
#endif
}
struct Tf{Real value{0};Iv range{};bool certified{false};bool attained{true};};
template<int N>inline Rat f3m(const Te<N>&a,const Vec<Rat>&y,const Rat&lambda){Rat s=a.center_value+lambda*a.radius_squared;for(int i=0;i<a.variables;++i)s+=a.gradient[i]*y[i]/Rat(2);return s;}
template<int N>inline Real f3n(const Te<N>&a,const Vec<Real>&y){Real s=a.center_value.to_real();for(int i=0;i<a.variables;++i)s+=a.gradient[i].to_real()*y[i];
for(int i=0;i<a.variables;++i)for(int j=0;j<a.variables;++j)s+=y[i]*a.objective_matrix[i][j].to_real()*y[j];return s;}
inline Opt<Vec<Rat>>f3o(const Up&p){Up q=f2c(p);q.trim();Vec<Rat>r;if(q.degree()==0)return r;if(q.degree()==1){r.push_back(-q.at(0)/q.at(1));return r;}if(q.degree()==2){Rat d=q.at(1)*q.at(1)-Rat(4)*q.at(2)*q.at(0);if(d.sign()<0)return r;
auto s=rational_sqrt_exact(d);if(!s)return nullopt;r.push_back((-q.at(1)-*s)/(Rat(2)*q.at(2)));Rat b=(-q.at(1)+*s)/(Rat(2)*q.at(2));if(b!=r.front())r.push_back(b);std::sort(r.begin(),r.end());return r;}return nullopt;}
template<int N>inline bool f3p(const Te<N>&a,const Rat&lambda,Tf&candidate){int n=a.variables;Vec<Vec<Rat>>m(n,Vec<Rat>(n));for(int i=0;i<n;++i)for(int j=0;j<n;++j)m[i][j]=a.objective_matrix[i][j]-lambda*a.metric[i][j];auto af=f3i(m,a.rhs);
if(!af.consistent)return false;Vec<Rat>base=af.particular;if(!af.nullspace.empty()){int k=int(af.nullspace.size());Vec<Vec<Rat>>c(k,Vec<Rat>(k));Vec<Rat>b(k);for(int i=0;i<k;++i){b[i]=-f3k(a.metric,af.nullspace[i],base);for(int j=0;
j<k;++j)c[i][j]=f3k(a.metric,af.nullspace[i],af.nullspace[j]);}auto t=f24(c,b);if(!t)return false;for(int j=0;j<k;++j)for(int i=0;i<n;++i)base[i]+=af.nullspace[j][i]*(*t)[j];}Rat mn=f3k(a.metric,base,base);
if(a.radius_squared<mn||af.nullspace.empty()&&mn!=a.radius_squared)return false;Rat v=f3m(a,base,lambda);candidate.value=v.to_real();candidate.range=Iv(candidate.value);candidate.certified=true;return true;}
template<int N>inline bool f3q(const Te<N>&a,Real lambda,Tf&candidate){int n=a.variables;Vec<Vec<Real>>m(n,Vec<Real>(n));Vec<Real>h(n);for(int i=0;i<n;++i){h[i]=a.rhs[i].to_real();
for(int j=0;j<n;++j)m[i][j]=a.objective_matrix[i][j].to_real()-lambda*a.metric[i][j].to_real();}auto af=f3j(m,h);if(!af.consistent)return false;Vec<Real>base=af.particular;if(!af.nullspace.empty()){int k=int(af.nullspace.size());
Vec<Vec<Real>>c(k,Vec<Real>(k));Vec<Real>b(k),t;Vec<Vec<Real>>am(n,Vec<Real>(n));for(int i=0;i<n;++i)for(int j=0;j<n;++j)am[i][j]=a.metric[i][j].to_real();for(int i=0;i<k;++i){b[i]=-f3k(am,af.nullspace[i],base);
for(int j=0;j<k;++j)c[i][j]=f3k(am,af.nullspace[i],af.nullspace[j]);}if(!f11(c,b,t))return false;for(int j=0;j<k;++j)for(int i=0;i<n;++i)base[i]+=af.nullspace[j][i]*t[j];
Real mn=f3k(am,base,base),rho=a.radius_squared.to_real(),e=1e-8L*(1+fabs(rho));if(mn>rho+e)return false;Real rem=max<Real>(0,rho-mn);if(rem>e){Real den=f3k(am,af.nullspace[0],af.nullspace[0]);if(den<=0)return false;
Real t0=std::sqrt(rem/den);for(int i=0;i<n;++i)base[i]+=af.nullspace[0][i]*t0;}}Vec<Vec<Real>>am(n,Vec<Real>(n));for(int i=0;i<n;++i)for(int j=0;j<n;++j)am[i][j]=a.metric[i][j].to_real();
Real norm=f3k(am,base,base),rho=a.radius_squared.to_real();if(fabs(norm-rho)>2e-7L*(1+fabs(rho)))return false;Real v=f3n(a,base),e=2e-8L*(1+fabs(v));candidate.value=v;candidate.range=Iv(v-e,v+e);candidate.certified=false;return true;}
template<int N>inline Opt<Vec<Tf>>f3r(const Te<N>&a,bool&certified){Vec<Tf>out;certified=true;if(a.radius_squared.is_zero()){Tf c;c.value=c.range.lower=c.range.upper=a.center_value.to_real();c.certified=true;out.push_back(c);return out;}
if(a.regular.degree()>0){auto roots=f2f(a.regular);auto st=sturm_sequence(a.regular);for(auto root:roots){root=f2e(a.regular,st,root,GS_GENERAL_ELLIPSOID_ROOT_REFINE_STEPS);Iv li(root.left.to_real(),root.right.to_real());
Iv di=f3g(a.determinant,li);for(int z=0;z<3&&di.lower<=0&&0<=di.upper;++z){root=f2e(a.regular,st,root,8);li=Iv(root.left.to_real(),root.right.to_real());di=f3g(a.determinant,li);}if(di.lower<=0&&0<=di.upper)return nullopt;
Vec<Vec<Real>>m(a.variables,Vec<Real>(a.variables));Vec<Real>h(a.variables),y;Real lambda=root.approximation;for(int i=0;i<a.variables;++i){h[i]=a.rhs[i].to_real();
for(int j=0;j<a.variables;++j)m[i][j]=a.objective_matrix[i][j].to_real()-lambda*a.metric[i][j].to_real();}if(!f11(m,h,y))return nullopt;Vec<Vec<Real>>am(a.variables,Vec<Real>(a.variables));for(int i=0;i<a.variables;++i)for(int j=0;j<a.variables;
++j)am[i][j]=a.metric[i][j].to_real();Real norm=f3k(am,y,y),rho=a.radius_squared.to_real();if(fabs(norm-rho)>2e-7L*(1+fabs(rho)))return nullopt;Iv qi(a.center_value.to_real());qi=qi+li*rho;
for(int i=0;i<a.variables;++i){auto term=f3h(f3g(a.numerator[i],li)*(.5L*a.gradient[i].to_real()),di);if(!term)return nullopt;qi=qi+*term;}Tf c;c.value=f3n(a,y);c.range.lower=min(qi.lower,c.value);c.range.upper=max(qi.upper,c.value);
c.certified=true;out.push_back(c);}}if(a.singular.degree()>0){if(auto exact=f3o(a.singular)){for(const auto&lambda:*exact){Tf c;if(f3p(a,lambda,c))out.push_back(c);}}else{auto roots=f2f(a.singular);auto st=sturm_sequence(a.singular);
certified=false;for(auto root:roots){root=f2e(a.singular,st,root,GS_GENERAL_ELLIPSOID_ROOT_REFINE_STEPS);Tf c;if(!f3q(a,root.approximation,c))return nullopt;out.push_back(c);}}}if(out.empty())return nullopt;return out;}
inline OptRes f3s(const Vec<Tf>&c,bool minimize,int dimension,bool feasibility,bool optimality){OptRes r;int best=0;for(int i=1;
i<int(c.size());++i)if((minimize&&c[i].value<c[best].value)||(!minimize&&c[i].value>c[best].value))best=i;Real lo=c[0].range.lower,hi=c[0].range.upper;for(const auto&x:c)if(minimize){lo=min(lo,x.range.lower);
hi=min(hi,x.range.upper);}else{lo=max(lo,x.range.lower);hi=max(hi,x.range.upper);}r.status=St::VerifiedNumeric;r.value=c[best].value;r.lower_bound=min(lo,hi);r.upper_bound=max(lo,hi);
r.error_bound=max(fabs(r.value-r.lower_bound),fabs(r.upper_bound-r.value));r.candidate_count=uint16_t(c.size());r.local_dimension=int16_t(dimension);r.feasibility_certified=feasibility;
r.optimality_certified=optimality;r.attained=true;return r;}
template<int N>inline Opt<OptRes>f3t(const Qp<N>&g,const Vec<Qp<N>>&ge,const Vec<Qp<N>>&gt,const Qp<N>&goal,int nvar,bool minimize){
#if !GS_ENABLE_GENERAL_ELLIPSOID_QUADRATIC_OPTIMIZATION
(void)g;(void)ge;(void)gt;(void)goal;(void)nvar;(void)minimize;return nullopt;
#else
for(const auto&p:ge){if(!p.is_constant(nvar))return nullopt;if(p.constant.sign()<0){OptRes r;r.status=St::Infeasible;r.feasibility_certified=r.optimality_certified=true;return r;}}for(const auto&p:gt){if(!p.is_constant(nvar))return nullopt;
if(p.constant.sign()<=0){OptRes r;r.status=St::Infeasible;r.feasibility_certified=r.optimality_certified=true;return r;}}auto a=f3l<N>(g,goal,nvar);if(!a)return nullopt;if(a->radius_squared.sign()<0){OptRes r;r.status=St::Infeasible;
r.feasibility_certified=r.optimality_certified=true;return r;}bool cert=true;auto c=f3r(*a,cert);if(!c)return nullopt;return f3s(*c,minimize,nvar-1,true,cert);
#endif
}template<int N>inline Opt<OptRes>f3u(const Qp<N>&inside,bool strict,const Vec<Qp<N>>&ge,const Vec<Qp<N>>&gt,const Qp<N>&goal,int nvar,bool minimize){
#if !GS_ENABLE_GENERAL_ELLIPSOID_QUADRATIC_OPTIMIZATION
(void)inside;(void)strict;(void)ge;(void)gt;(void)goal;(void)nvar;(void)minimize;return nullopt;
#else
for(const auto&p:ge){if(!p.is_constant(nvar))return nullopt;if(p.constant.sign()<0){OptRes r;r.status=St::Infeasible;r.feasibility_certified=r.optimality_certified=true;return r;}}for(const auto&p:gt){if(!p.is_constant(nvar))return nullopt;
if(p.constant.sign()<=0){OptRes r;r.status=St::Infeasible;r.feasibility_certified=r.optimality_certified=true;return r;}}auto a=f3l<N>(inside*Rat(-1),goal,nvar,false);if(!a)return nullopt;
if(a->radius_squared.sign()<0||(strict&&a->radius_squared.is_zero())){OptRes r;r.status=St::Infeasible;r.feasibility_certified=r.optimality_certified=true;return r;}bool cert=true;auto boundary=f3r(*a,cert);if(!boundary)return nullopt;
for(auto&x:*boundary)x.attained=!strict;Vec<Tf>all=*boundary;auto af=f3i(a->objective_matrix,a->rhs);if(af.consistent){Vec<Rat>base=af.particular;if(!af.nullspace.empty()){int k=int(af.nullspace.size());
Vec<Vec<Rat>>c(k,Vec<Rat>(k));Vec<Rat>b(k);for(int i=0;i<k;++i){b[i]=-f3k(a->metric,af.nullspace[i],base);for(int j=0;j<k;++j)c[i][j]=f3k(a->metric,af.nullspace[i],af.nullspace[j]);}auto t=f24(c,b);if(!t)return nullopt;
for(int j=0;j<k;++j)for(int i=0;i<nvar;++i)base[i]+=af.nullspace[j][i]*(*t)[j];}Rat norm=f3k(a->metric,base,base);bool feasible=strict?norm<a->radius_squared:norm<=a->radius_squared;if(feasible){Tf x;Rat v=f3m(*a,base,Rat(0));
x.value=v.to_real();x.range=Iv(x.value);x.certified=true;x.attained=true;all.push_back(x);}}auto r=f3s(all,minimize,nvar,true,cert);Real tol=1e-10L*(1+fabs(r.value));bool attained=false;
for(const auto&x:all)if(x.attained&&fabs(x.value-r.value)<=tol){attained=true;break;}r.attained=attained;if(!attained)r.status=St::OptimumNotAttained;return r;
#endif
}template<int N>inline Opt<OptRes>f37(const Qp<N>&a8,const Vec<Qp<N>>&geq,const Vec<Qp<N>>&gtr,const Qp<N>&goal,int nvar,bool a6){
#if !GS_ENABLE_ELLIPSOID_QUADRATIC_OPTIMIZATION
(void)a8;(void)geq;(void)gtr;(void)goal;(void)nvar;(void)a6;return nullopt;
#else
auto infeasible_result=[](){OptRes res;res.status=St::Infeasible;res.feasibility_certified=res.optimality_certified=true;return res;};for(const auto&a0:geq){if(!a0.is_constant(nvar))return nullopt;
if(a0.constant.sign()<0)return infeasible_result();}for(const auto&a0:gtr){if(!a0.is_constant(nvar))return nullopt;if(a0.constant.sign()<=0)return infeasible_result();}auto ak=f34<N>(a8,goal,nvar);
if(!ak)return f3t<N>(a8,geq,gtr,goal,nvar,a6);if(ak->radius_squared.is_zero()){OptRes res;res.status=St::ExactRational;res.value=res.lower_bound=res.upper_bound=ak->center_value.to_real();res.candidate_count=1;res.local_dimension=0;
res.feasibility_certified=res.optimality_certified=true;res.attained=true;return res;}
return f36(*ak,f35(*ak,a6),true);
#endif
}template<int N>inline Opt<OptRes>f38(const Vec<Qp<N>>&geq,const Vec<Qp<N>>&gtr,const Qp<N>&goal,int nvar,bool a6){
#if !GS_ENABLE_ELLIPSOID_QUADRATIC_OPTIMIZATION
(void)geq;(void)gtr;(void)goal;(void)nvar;(void)a6;return nullopt;
#else
const Qp<N>*i0=nullptr;bool strict=false;auto inspect=[&](const Qp<N>&a0,bool hv){if(a0.is_constant(nvar)){return hv?a0.constant.sign()>0:a0.constant.sign()>=0;}if(i0)return false;i0=&a0;strict=hv;return true;};
for(const auto&a0:geq)if(!inspect(a0,false))return nullopt;for(const auto&a0:gtr)if(!inspect(a0,true))return nullopt;if(!i0)return nullopt;auto ak=f34<N>((*i0)*Rat(-1),goal,nvar,false);if(!ak){Vec<Qp<N>>cge,cgt;
for(const auto&p:geq)if(&p!=i0)cge.push_back(p);for(const auto&p:gtr)if(&p!=i0)cgt.push_back(p);return f3u<N>(*i0,strict,cge,cgt,goal,nvar,a6);}if(ak->radius_squared.is_zero()){OptRes res;if(strict){res.status=St::Infeasible;
res.feasibility_certified=res.optimality_certified=true;return res;}res.status=St::ExactRational;res.value=res.lower_bound=res.upper_bound=ak->center_value.to_real();res.candidate_count=1;res.local_dimension=0;
res.feasibility_certified=res.optimality_certified=true;res.attained=true;return res;}auto bw=f35(*ak,a6);int sign=bw.exact?bw.exact_value.sign():(bw.lower.sign()>=0?1:(bw.upper.sign()<=0?-1:0));if(sign==0&&!bw.exact)return nullopt;
bool ha=a6?sign<0:sign>0;if(!ha){OptRes res;res.status=St::ExactRational;res.value=res.lower_bound=res.upper_bound=ak->center_value.to_real();res.candidate_count=1;res.local_dimension=int16_t(nvar);
res.feasibility_certified=res.optimality_certified=true;res.attained=true;return res;}auto res=f36(*ak,bw,!strict);res.local_dimension=int16_t(nvar);return res;
#endif
}
template<int N>Up f39(const Qp<N>&f,const Qp<N>&g,int b7,int az){auto fc=f32(f,b7,az);auto gc=f32(g,b7,az);int m=2,n=2;while(m>=0&&fc[m].is_zero())--m;while(n>=0&&gc[n].is_zero())--n;if(m<0||n<0)return{};if(m==0&&n==0)return{};
if(m==0)return poly_pow(fc[0],n);if(n==0)return poly_pow(gc[0],m);const int size=m+n;Vec<Vec<Up>>sylvester(size,Vec<Up>(size));for(int row=0;row<n;++row)for(int k=0;k<=m;++k)sylvester[row][row+k]=fc[m-k];for(int row=0;row<m;++row)for(int k=0;
k<=n;++k)sylvester[n+row][row+k]=gc[n-k];return f33(sylvester);}
template<int MAX_P=GS_MAX_POINTS,int MAX_C=GS_MAX_CONSTRAINTS,int MAX_V=GS_MAX_VARIABLES,int MAX_K=GS_MAX_CONSTRUCTIONS>class GeoSolver{
static constexpr St noSol=St::Infeasible,exactQ=St::ExactRational,verified=St::VerifiedNumeric,unsure=St::NumericallyUncertain;
static constexpr St deduced=St::DerivedValue,freeVal=St::Underdetermined,frameDep=St::FrameDependent,multi=St::MultipleValues,risk=St::OverflowRisk,sameVal=St::MultipleSolutionsSameValue;
using Proof=SolveResult<bool>;
using Answer=SolveResult<Real>;
using Values=Arr<Real,MAX_V>;
using ExactRow=Arr<Rat,MAX_V>;
using Poly=Qp<MAX_V>;
static_assert(MAX_V>=2*MAX_P,"MAX_V must allow two coordinates per point");
struct Context{Arr<PointState,MAX_P>point{};Arr<int,MAX_P>representative{};Arr<int,MAX_P>x_var{};Arr<int,MAX_P>y_var{};int nv{0};bool inconsistent{false};bool frame_normalized{false};bool frame_positive_x{false};Pid frame_origin{};
Pid frame_axis{};};
struct Lowered{Vec<Poly>eqs;Vec<Poly>geq;Vec<Poly>gtr;Arr<bool,MAX_V>has_lower{};Arr<bool,MAX_V>has_upper{};ExactRow lower_bound{};ExactRow upper_bound{};};
public:static constexpr int RAW_COORDINATES=2*MAX_P;using RawAffine=Aff<RAW_COORDINATES>;using RawPolynomial=Qp<RAW_COORDINATES>;private:using Raw=RawPolynomial;public:Pid point(){if(ap>=MAX_P)throw std::length_error("GS_MAX_POINTS exceeded");return Pid{uint16_t(ap++)};}
Pid point(const Rat&x,const Rat&y){Pid p=point();fix(p,x,y);return p;}
Pid point(I64 x,I64 y){return point(Rat(x),Rat(y));}
void fix(Pid p,const Rat&x,const Rat&y){chkPt(p);auto&s=hb[p.value];if((s.x_known&&s.x!=x)||(s.y_known&&s.y!=y))c9=true;s.x_known=s.y_known=true;s.x=x;s.y=y;addC({Ck::FixPoint,{p},{x,y}});}
void fix(Pid p,I64 x,I64 y){fix(p,Rat(x),Rat(y));}
void fix_x(Pid p,const Rat&x){chkPt(p);auto&s=hb[p.value];if(s.x_known&&s.x!=x)c9=true;s.x_known=true;s.x=x;addC({Ck::FixX,{p},{x}});}
void fix_y(Pid p,const Rat&y){chkPt(p);auto&s=hb[p.value];if(s.y_known&&s.y!=y)c9=true;s.y_known=true;s.y=y;addC({Ck::FixY,{p},{y}});}
Cid add_equal_point(Pid a,Pid b){return addC({Ck::EqualPoint,{a,b}});}
Cid add_not_equal_point(Pid a,Pid b){return addC({Ck::NotEqualPoint,{a,b}});}
Cid add_collinear(Pid a,Pid b,Pid c0){return addC({Ck::Collinear,{a,b,c0}});}
Cid add_parallel(Pid a,Pid b,Pid c0,Pid d){return addC({Ck::Parallel,{a,b,c0,d}});}
Cid add_perpendicular(Pid a,Pid b,Pid c0,Pid d){return addC({Ck::Perpendicular,{a,b,c0,d}});}
Cid add_distance2(Pid a,Pid b,const Rat&d2){return addC({Ck::Distance2Equal,{a,b},{d2}});}
Cid add_distance2(Pid a,Pid b,I64 d2){return add_distance2(a,b,Rat(d2));}
Cid add_same_distance(Pid a,Pid b,Pid c0,Pid d){return addC({Ck::SameDistance,{a,b,c0,d}});}
Cid add_midpoint(Pid m,Pid a,Pid b){Cid id=addC({Ck::Midpoint,{m,a,b}});add_construction({Kk::Midpoint,{m},{a,b},{},1,2});
return id;}
Cid add_division_point(Pid p,Pid a,Pid b,const Rat&wa,const Rat&wb){if((wa+wb).is_zero())throw DomainErr("Division point has zero total weight");Cid id=addC({Ck::DivisionPoint,{p,a,b},{wa,wb}});add_construction({Kk::DivisionPoint,{p},{a,b},{wa,wb},1,2});return id;}
Cid add_centroid(Pid g,Pid a,Pid b,Pid c0){Cid id=addC({Ck::Centroid,{g,a,b,c0}});add_construction({Kk::Centroid,{g},{a,b,c0},{},1,3});return id;}Arr<Cid,2>add_barycentric_point(Pid p,Pid a,Pid b,Pid c,const Rat&wa,const Rat&wb,const Rat&wc){Rat total=wa+wb+wc;if(total.is_zero())throw DomainErr("barycentric weights sum to zero");
auto ex=raw_x(p)*total-raw_x(a)*wa-raw_x(b)*wb-raw_x(c)*wc;auto ey=raw_y(p)*total-raw_y(a)*wa-raw_y(b)*wb-raw_y(c)*wc;return linear_pair(ex,ey);}
Cid add_on_line(Pid p,Pid a,Pid b){return addC({Ck::OnLine,{p,a,b}});}
Cid add_on_segment(Pid p,Pid a,Pid b){return addC({Ck::OnSegment,{p,a,b}});}Arr<Cid,2>add_on_ray(Pid p,Pid origin,Pid through){auto collinear_id=add_collinear(origin,through,p);
auto direction=raw_dot(origin,p,origin,through);auto range_id=add_polynomial_greater_equal_zero(direction);return{collinear_id,range_id};}
Cid add_dot(Pid a,Pid b,Pid c,Pid d,const Rat&v){return add_polynomial_equal_zero(raw_dot(a,b,c,d)-Raw::constant_poly(v));}
Cid add_area2(Pid a,Pid b,Pid c,const Rat&v){return add_polynomial_equal_zero(raw_cross(a,b,a,c)-Raw::constant_poly(v));}
void add_tangent_point(Pid t,Pid p,Pid o,const Rat&r2){
	if(r2.sign()<=0)throw BadArg("radius");
	add_on_circle(t,o,r2);add_dot(o,t,o,p,r2);
}
void add_square_ccw(Pid a,Pid b,Pid c,Pid d){
	add_not_equal_point(a,b);add_rotated_scaled_point(d,b,a,a,0,1);add_parallelogram(a,b,c,d);
}
Cid add_acute_angle(Pid a,Pid vertex,Pid c){return add_polynomial_greater_zero(raw_dot(vertex,a,vertex,c));}
Cid add_obtuse_angle(Pid a,Pid vertex,Pid c){return add_polynomial_greater_zero(raw_dot(vertex,a,vertex,c)*Rat(-1));}
Arr<Cid,2>add_same_direction(Pid a,Pid b,Pid c,Pid d){return{add_parallel(a,b,c,d),add_polynomial_greater_zero(raw_dot(a,b,c,d))};}
Arr<Cid,2>add_opposite_direction(Pid a,Pid b,Pid c,Pid d){return{add_parallel(a,b,c,d),add_polynomial_greater_zero(raw_dot(a,b,c,d)*Rat(-1))};}
Cid add_left_of(Pid p,Pid a,Pid b){return addC({Ck::LeftOf,{p,a,b}});}
Cid add_right_of(Pid p,Pid a,Pid b){return addC({Ck::RightOf,{p,a,b}});}
Cid add_left_or_on(Pid p,Pid a,Pid b){return add_polynomial_greater_equal_zero(raw_cross(a,b,a,p));}
Cid add_right_or_on(Pid p,Pid a,Pid b){return add_polynomial_greater_equal_zero(raw_cross(a,b,a,p)*Rat(-1));}
Cid add_on_circle(Pid p,Pid o,const Rat&r2){return addC({Ck::OnCircle,{p,o},{r2}});}
Cid add_inside_circle(Pid p,Pid o,const Rat&r2){return addC({Ck::InsideCircle,{p,o},{r2}});}
Cid add_outside_circle(Pid p,Pid o,const Rat&r2){return addC({Ck::OutsideCircle,{p,o},{r2}});}
void add_distance2_range(Pid a,Pid b,const Rat&lo,const Rat&hi){
	if(lo==hi)add_distance2(a,b,lo);
	else{add_outside_circle(a,b,lo);add_inside_circle(a,b,hi);}
}
Cid add_x_range(Pid p,const Rat&lower,const Rat&upper){if(upper<lower)throw BadArg("x range has lower > upper");return addC({Ck::CoordinateXRange,{p},{lower,upper}});}
Cid add_y_range(Pid p,const Rat&lower,const Rat&upper){if(upper<lower)throw BadArg("y range has lower > upper");
return addC({Ck::CoordinateYRange,{p},{lower,upper}});}
Cid add_x_range(Pid p,I64 lower,I64 upper){return add_x_range(p,Rat(lower),Rat(upper));}
Cid add_y_range(Pid p,I64 lower,I64 upper){return add_y_range(p,Rat(lower),Rat(upper));}
void add_manhattan_distance_le(Pid a,Pid b,const Rat&r){
	auto x=raw_x(a)-raw_x(b),y=raw_y(a)-raw_y(b);
	bound_pair(x+y,x-y,r);
}
void add_chebyshev_distance_le(Pid a,Pid b,const Rat&r){
	bound_pair(raw_x(a)-raw_x(b),raw_y(a)-raw_y(b),r);
}
void add_inside_ccw_triangle(Pid p,Pid a,Pid b,Pid c){add_left_of(p,a,b);add_left_of(p,b,c);add_left_of(p,c,a);}
void add_inside_or_boundary_ccw_triangle(Pid p,Pid a,Pid b,Pid c){add_left_or_on(p,a,b);add_left_or_on(p,b,c);add_left_or_on(p,c,a);}
void add_inside_convex_polygon_ccw(Pid p,const Vec<Pid>&polygon){if(polygon.size()<3)throw BadArg("convex polygon needs at least three vertices");for(size_t i=0;
i<polygon.size();++i)add_left_of(p,polygon[i],polygon[(i+1)%polygon.size()]);}
void add_inside_or_boundary_convex_polygon_ccw(Pid p,const Vec<Pid>&polygon){if(polygon.size()<3)throw BadArg("convex polygon needs at least three vertices");for(size_t i=0;
i<polygon.size();++i)add_left_or_on(p,polygon[i],polygon[(i+1)%polygon.size()]);}
void add_line_circle_tangent_at(Pid t,Pid a,Pid b,Pid o,const Rat&g8){add_on_line(t,a,b);add_on_circle(t,o,g8);add_perpendicular(o,t,a,b);add_not_equal_point(a,b);}
void add_circle_circle_tangent_at(Pid t,Pid cu,const Rat&e3,Pid ck,const Rat&di){add_on_circle(t,cu,e3);add_on_circle(t,ck,di);add_collinear(cu,t,ck);add_not_equal_point(cu,ck);}
void add_internal_angle_bisector_ccw(Pid i,Pid ic,Pid jr,Pid a,Pid b,Pid c){add_on_line(ic,a,b);add_perpendicular(i,ic,a,b);add_on_line(jr,a,c);add_perpendicular(i,jr,a,c);add_same_distance(i,ic,i,jr);add_left_of(i,a,b);add_right_of(i,a,c);}
void add_incenter_ccw(Pid i,Pid ic,Pid jq,Pid jp,Pid a,Pid b,Pid c){add_on_line(ic,a,b);add_perpendicular(i,ic,a,b);add_on_line(jq,b,c);add_perpendicular(i,jq,b,c);add_on_line(jp,c,a);add_perpendicular(i,jp,c,a);add_same_distance(i,ic,i,jq);
add_same_distance(i,ic,i,jp);add_inside_ccw_triangle(i,a,b,c);}
Cid add_distance_ratio(Pid a,Pid b,Pid c,Pid d,const Rat&numerator,const Rat&denominator){if(denominator.is_zero())throw DomainErr("distance ratio denominator is zero");
return add_polynomial_equal_zero(raw_dist2(a,b)*(denominator*denominator)-raw_dist2(c,d)*(numerator*numerator));}
Cid add_signed_area_ratio(Pid a,Pid b,Pid c,Pid d,Pid e,Pid f,const Rat&numerator,const Rat&denominator){if(denominator.is_zero())throw DomainErr("area ratio denominator is zero");
return add_polynomial_equal_zero(raw_cross(a,b,a,c)*denominator-raw_cross(d,e,d,f)*numerator);}Arr<Cid,2>add_equal_vectors(Pid a,Pid b,Pid c,Pid d){auto x=(raw_x(b)-raw_x(a))-(raw_x(d)-raw_x(c));auto y=(raw_y(b)-raw_y(a))-(raw_y(d)-raw_y(c));
return linear_pair(x,y);}Arr<Cid,2>add_parallelogram(Pid a,Pid b,Pid c,Pid d){return add_equal_vectors(b,a,c,d);}
Arr<Cid,2>add_rotated_scaled_point(Pid out,Pid input,Pid out_center,Pid input_center,const Rat&real_part,const Rat&imaginary_part){auto ux=raw_x(input)-raw_x(input_center),uy=raw_y(input)-raw_y(input_center);
auto vx=raw_x(out)-raw_x(out_center),vy=raw_y(out)-raw_y(out_center);auto ex=vx-ux*real_part+uy*imaginary_part;auto ey=vy-ux*imaginary_part-uy*real_part;return linear_pair(ex,ey);
}Arr<Cid,4>add_oriented_similarity(Pid a,Pid b,Pid c,Pid d,Pid e,Pid f,const Rat&real_part,const Rat&imaginary_part){auto first=add_rotated_scaled_point(e,b,d,a,real_part,imaginary_part);
auto second=add_rotated_scaled_point(f,c,d,a,real_part,imaginary_part);return{first[0],first[1],second[0],second[1]};}
RawAffine raw_x(Pid p)const{chkPt(p);return RawAffine::variable_expr(2*p.value);}
RawAffine raw_y(Pid p)const{chkPt(p);return RawAffine::variable_expr(2*p.value+1);}
static Raw raw_linear(const RawAffine&da){Raw res;res.constant=da.constant;res.linear=da.coefficient;return res;}
static Raw raw_product(const RawAffine&a,const RawAffine&b){return affine_product(a,b);}
Raw raw_dist2(Pid a,Pid b)const{auto dx=raw_x(a)-raw_x(b),dy=raw_y(a)-raw_y(b);return raw_product(dx,dx)+raw_product(dy,dy);}
Raw raw_dot(Pid a,Pid b,Pid c,Pid d)const{auto ux=raw_x(b)-raw_x(a),uy=raw_y(b)-raw_y(a);auto vx=raw_x(d)-raw_x(c),vy=raw_y(d)-raw_y(c);return raw_product(ux,vx)+raw_product(uy,vy);}
Raw raw_cross(Pid a,Pid b,Pid c,Pid d)const{auto ux=raw_x(b)-raw_x(a),uy=raw_y(b)-raw_y(a);auto vx=raw_x(d)-raw_x(c),vy=raw_y(d)-raw_y(c);return raw_product(ux,vy)-raw_product(uy,vx);}
private:
void fill_area(Raw&res,const Vec<Pid>&polygon)const{
	if(polygon.size()<3)throw BadArg("polygon needs at least three vertices");
	for(auto a:polygon)chkPt(a);
	auto a=polygon.back();
	for(auto b:polygon){
		res.q(2*a.value,2*b.value+1)+=1;
		res.q(2*a.value+1,2*b.value)-=1;
		a=b;
	}
}
public:
Raw raw_polygon_area2(const Vec<Pid>&polygon)const{Raw r;fill_area(r,polygon);return r;}
ValExpr polygon_area2_expr(const Vec<Pid>&polygon){
	if(bf.size()>=GS_MAX_RAW_POLYNOMIALS)throw std::length_error("GS_MAX_RAW_POLYNOMIALS exceeded");
	bf.emplace_back();
	try{fill_area(bf.back(),polygon);}catch(...){bf.pop_back();throw;}
	return{Vk::RawPolynomial,{},uint16_t(bf.size()-1),{true,true,false,2,false}};
}
Cid add_polynomial_equal_zero(const Raw&poly){return addC({Ck::PolynomialEqualZero,{},{},store_raw_polynomial(poly)});}
Cid add_polynomial_greater_equal_zero(const Raw&poly){return addC({Ck::PolynomialGreaterEqualZero,{},{},store_raw_polynomial(poly)});}
Cid add_polynomial_greater_zero(const Raw&poly){return addC({Ck::PolynomialGreaterZero,{},{},store_raw_polynomial(poly)});}
ValExpr raw_value_expr(const Raw&poly,QueryTrait trait=QueryTrait{false,false,false,0,true}){return{Vk::RawPolynomial,{},store_raw_polynomial(poly),trait};}
Kid construct_line_intersection(Pid out,Pid a,Pid b,Pid c,Pid d){add_on_line(out,a,b);add_on_line(out,c,d);
return add_construction({Kk::LineLineIntersection,{out},{a,b,c,d},{},1,4});}
Kid construct_foot(Pid out,Pid p,Pid a,Pid b){add_on_line(out,a,b);add_perpendicular(p,out,a,b);return add_construction({Kk::FootOfPerpendicular,{out},{p,a,b},{},1,3});}
Kid construct_reflection(Pid out,Pid p,Pid a,Pid b){auto dx=raw_x(b)-raw_x(a),dy=raw_y(b)-raw_y(a);
auto mx=raw_x(out)+raw_x(p)-raw_x(a)*Rat(2),my=raw_y(out)+raw_y(p)-raw_y(a)*Rat(2);auto rx=raw_x(out)-raw_x(p),ry=raw_y(out)-raw_y(p);add_polynomial_equal_zero(raw_product(mx,dy)-raw_product(my,dx));
add_polynomial_equal_zero(raw_product(rx,dx)+raw_product(ry,dy));add_not_equal_point(a,b);return add_construction({Kk::ReflectionAcrossLine,{out},{p,a,b},{},1,3});}
Kid construct_line_circle_point(Pid out,Pid a,Pid b,Pid as,const Rat&g8){add_on_line(out,a,b);add_on_circle(out,as,g8);return add_construction({Kk::LineCircleIntersection,{out},{a,b,as},{g8},1,3});}
Kid construct_circle_circle_point(Pid out,Pid cu,const Rat&e3,Pid ck,const Rat&di){
add_on_circle(out,cu,e3);add_on_circle(out,ck,di);return add_construction({Kk::CircleCircleIntersection,{out},{cu,ck},{e3,di},1,2});}
Kid construct_circumcenter(Pid out,Pid a,Pid b,Pid c0){add_same_distance(out,a,out,b);add_same_distance(out,a,out,c0);
return add_construction({Kk::Circumcenter,{out},{a,b,c0},{},1,3});}
Kid construct_orthocenter(Pid out,Pid a,Pid b,Pid c0){addC({Ck::OrthocenterConstraint,{out,a,b,c0}});return add_construction({Kk::Orthocenter,{out},{a,b,c0},{},1,3});}
ValExpr x_expr(Pid p)const{return make_value_expr(Vk::CoordinateX,{p,{},{},{}},{false,false,false,1,true});}
ValExpr y_expr(Pid p)const{return make_value_expr(Vk::CoordinateY,{p,{},{},{}},{false,false,false,1,true});}
ValExpr dist2_expr(Pid a,Pid b)const{return make_value_expr(Vk::Distance2,{a,b,{},{}},{true,true,true,2,false});}
ValExpr dot_expr(Pid a,Pid b,Pid c,Pid d)const{return make_value_expr(Vk::Dot,{a,b,c,d},{true,true,true,2,false});}
ValExpr cross_expr(Pid a,Pid b,Pid c,Pid d)const{return make_value_expr(Vk::Cross,{a,b,c,d},{true,true,false,2,false});}
ValExpr area2_expr(Pid a,Pid b,Pid c)const{return make_value_expr(Vk::Area2,{a,b,c,{}},{true,true,false,2,false});}Answer query_value(const ValExpr&fp)const{try{Context ctx=build_context();
if(ctx.inconsistent)return reply(noSol);bool a4=coordinate_free(ctx);if(a4&&fp.trait.requires_absolute_frame)return reply(frameDep);
if(a4&&fp.trait.scale_degree!=0&&!has_metric_scale())return reply(freeVal);if(a4)normalize_frame(ctx,&fp.trait);f3b(ctx);assign_variables(ctx);Lowered low=lower_constraints(ctx);Poly q=lower_value_expr(ctx,fp);
if(!ctx.nv){
	if(!constants_ok(low,0))return reply(noSol);
	auto r=reply(exactQ,q.constant.to_real());
	r.feasibility_certified=r.solution_set_complete=true;
	r.solution_count=1;
	r.local_dimension=0;
	return r;
}
if(q.is_constant(ctx.nv)){auto sat=f3d(low,ctx.nv,nullopt);if(sat.status==noSol)return reply(noSol);auto r=reply(sat.feasibility_certified?exactQ:deduced,q.constant.to_real());
r.feasibility_certified=sat.feasibility_certified;r.solution_count=sat.solution_count;r.local_dimension=sat.local_dimension;return r;}if(auto ga=f3f(low.eqs,q,ctx.nv)){bool cz=false;auto sat=f3d(low,ctx.nv,nullopt);
if(sat.status==noSol)return reply(noSol);cz=sat.feasibility_certified;auto r=reply(cz?exactQ:deduced,ga->to_real());r.feasibility_certified=cz;r.solution_count=sat.solution_count;
r.local_dimension=sat.local_dimension;return r;}
return f3d(low,ctx.nv,q);}catch(const IntegerOverflow&){return reply(risk);}}SolutionSetResult<Real>query_value_candidates(const ValExpr&fp)const{try{SolutionSetResult<Real>out;Context ctx=build_context();
if(ctx.inconsistent){out.status=noSol;out.feasibility_certified=true;out.solution_set_complete=true;return out;}bool a4=coordinate_free(ctx);if(a4&&fp.trait.requires_absolute_frame){out.status=frameDep;return out;}
if(a4&&fp.trait.scale_degree!=0&&!has_metric_scale()){out.status=freeVal;return out;}if(a4)normalize_frame(ctx,&fp.trait);f3b(ctx);assign_variables(ctx);Lowered low=lower_constraints(ctx);Poly dd=lower_value_expr(ctx,fp);
if(dd.is_constant(ctx.nv)){auto sat=f3d(low,ctx.nv,nullopt);out.status=sat.status==noSol?noSol:(sat.feasibility_certified?exactQ:deduced);
if(sat.status!=noSol)out.values.push_back(dd.constant.to_real());out.feasibility_certified=sat.feasibility_certified;out.solution_set_complete=sat.solution_set_complete;out.local_dimension=sat.local_dimension;return out;}
Vec<Values>a2;auto ca=f3d(low,ctx.nv,dd,&a2,nullptr,&out.values);out.status=ca.status;out.feasibility_certified=ca.feasibility_certified;out.solution_set_complete=ca.solution_set_complete;out.local_dimension=ca.local_dimension;
out.error_bound=ca.error_bound;
if(!out.values.empty())return out;
if(ca.status==noSol||a2.empty())return out;for(const auto&e2:a2){Real value=dd.evaluate(e2,ctx.nv);bool ce=false;for(Real b5:out.values){Real ac=1+fabs(b5)+fabs(value);if(fabs(b5-value)<=GS_NUMERIC_CLUSTER_TOL*ac){ce=true;break;}}
if(!ce)out.values.push_back(value);}std::sort(out.values.begin(),out.values.end());if(out.local_dimension>0)out.status=freeVal;else if(out.values.size()>1)out.status=multi;
else if(a2.size()>1)out.status=sameVal;else out.status=verified;return out;}catch(const IntegerOverflow&){SolutionSetResult<Real>r;r.status=risk;return r;}}
OptRes minimize_value(const ValExpr&fp)const{return f3e(fp,true);}
OptRes maximize_value(const ValExpr&fp)const{return f3e(fp,false);}SolveResult<PointValue>query_point(Pid p)const{try{chkPt(p);Context ctx=build_context();SolveResult<PointValue>out;if(ctx.inconsistent){out.status=noSol;
return out;}if(coordinate_free(ctx)){out.status=frameDep;return out;}f3b(ctx);assign_variables(ctx);Lowered low=lower_constraints(ctx);Poly qx=coordQ(ctx,p,true);Poly qy=coordQ(ctx,p,false);
if(qx.is_constant(ctx.nv)&&qy.is_constant(ctx.nv)){auto sat=f3d(low,ctx.nv,nullopt);if(sat.status==noSol){out.status=noSol;return out;}out.status=sat.feasibility_certified?exactQ:deduced;
out.value.exact=true;out.value.x_exact=qx.constant;out.value.y_exact=qy.constant;out.value.x=qx.constant.to_real();out.value.y=qy.constant.to_real();out.solution_count=sat.solution_count;out.local_dimension=sat.local_dimension;
out.feasibility_certified=sat.feasibility_certified;out.solution_set_complete=sat.solution_set_complete;return out;}
Vec<ExactRow>exact;
auto rx=f3d(low,ctx.nv,qx,nullptr,&exact);
if(!exact.empty()){
	auto u=qx.evaluate_exact(exact.front(),ctx.nv),v=qy.evaluate_exact(exact.front(),ctx.nv);
	if(exact.size()>1&&(u!=qx.evaluate_exact(exact.back(),ctx.nv)||v!=qy.evaluate_exact(exact.back(),ctx.nv))){
		out.status=freeVal;
		return out;
	}
	out.value={u.to_real(),v.to_real(),true,u,v};
	out.status=exactQ;
	out.feasibility_certified=out.solution_set_complete=true;
	out.local_dimension=0;
	out.solution_count=rx.solution_count;
	return out;
}
auto ry=f3d(low,ctx.nv,qy);
if(rx.status==noSol||ry.status==noSol){out.status=noSol;return out;}
if(is_value_status(rx.status)&&is_value_status(ry.status)){out.status=(rx.status==exactQ&&ry.status==exactQ)?exactQ:verified;out.value.x=rx.value;out.value.y=ry.value;out.value.exact=false;
out.solution_count=max(rx.solution_count,ry.solution_count);out.local_dimension=max(rx.local_dimension,ry.local_dimension);out.feasibility_certified=rx.feasibility_certified&&ry.feasibility_certified;return out;}
out.status=(rx.status==frameDep||ry.status==frameDep)?frameDep:freeVal;return out;}catch(const IntegerOverflow&){SolveResult<PointValue>r;r.status=risk;return r;}}
SolutionSetResult<PointValue>query_point_candidates(Pid p)const{try{chkPt(p);SolutionSetResult<PointValue>out;Context ctx=build_context();if(ctx.inconsistent){out.status=noSol;return out;}
if(coordinate_free(ctx)){out.status=frameDep;
return out;}f3b(ctx);assign_variables(ctx);Lowered low=lower_constraints(ctx);Poly qx=coordQ(ctx,p,true);Poly qy=coordQ(ctx,p,false);if(qx.is_constant(ctx.nv)&&qy.is_constant(ctx.nv)){auto sat=f3d(low,ctx.nv,nullopt);
if(sat.status==noSol){out.status=noSol;return out;}PointValue value;value.x=qx.constant.to_real();value.y=qy.constant.to_real();value.exact=true;value.x_exact=qx.constant;value.y_exact=qy.constant;out.values.push_back(value);
out.status=sat.feasibility_certified?exactQ:deduced;out.feasibility_certified=sat.feasibility_certified;out.solution_set_complete=sat.solution_set_complete;out.local_dimension=sat.local_dimension;return out;}
Vec<ExactRow>exact;
Vec<Values>a2;auto ca=f3d(low,ctx.nv,nullopt,&a2,&exact);out.status=ca.status;out.feasibility_certified=ca.feasibility_certified;out.solution_set_complete=ca.solution_set_complete;out.local_dimension=ca.local_dimension;
if(ca.status==noSol||a2.empty())return out;
// Two exact solutions can be closer than the numerical clustering tolerance.
if(!exact.empty()){
	for(const auto&x:exact){
		auto u=qx.evaluate_exact(x,ctx.nv),v=qy.evaluate_exact(x,ctx.nv);
		if(std::none_of(out.values.begin(),out.values.end(),[&](const PointValue&t){
			return t.x_exact==u&&t.y_exact==v;
		}))out.values.push_back({u.to_real(),v.to_real(),true,u,v});
	}
	out.status=out.values.size()>1?multi:exactQ;
	return out;
}
for(const auto&e2:a2){PointValue value;value.x=ctx.point[p.value].x_known?ctx.point[p.value].x.to_real():e2[ctx.x_var[p.value]];
value.y=ctx.point[p.value].y_known?ctx.point[p.value].y.to_real():e2[ctx.y_var[p.value]];bool ce=false;
for(const auto&b5:out.values){if(fabs(b5.x-value.x)<=GS_NUMERIC_CLUSTER_TOL*(1+fabs(b5.x)+fabs(value.x))&&fabs(b5.y-value.y)<=GS_NUMERIC_CLUSTER_TOL*(1+fabs(b5.y)+fabs(value.y))){ce=true;break;}}if(!ce)out.values.push_back(value);}
if(ca.local_dimension>0)out.status=freeVal;else out.status=out.values.size()>1?multi:verified;return out;}catch(const IntegerOverflow&){SolutionSetResult<PointValue>r;r.status=risk;return r;}}
Proof satisfiable()const{try{
#if GS_ENABLE_SMALL_LINEAR_FAST_PATH
if(auto fast=f5c())return*fast;
#endif
Context ctx=build_context();Proof out;if(ctx.inconsistent){out.status=noSol;out.value=false;out.feasibility_certified=true;return out;}if(coordinate_free(ctx))normalize_frame(ctx,nullptr);f3b(ctx);assign_variables(ctx);
Lowered low=lower_constraints(ctx);auto rr=f3d(low,ctx.nv,nullopt);if(rr.status==noSol){out.status=noSol;out.value=false;out.feasibility_certified=true;}
else if(rr.feasibility_certified){out.status=rr.status;out.value=true;out.feasibility_certified=true;out.solution_count=rr.solution_count;out.local_dimension=rr.local_dimension;}
else if(rr.status==verified||rr.status==sameVal||rr.status==multi){out.status=rr.status;out.value=true;out.feasibility_certified=false;out.solution_count=rr.solution_count;
out.local_dimension=rr.local_dimension;}else{out.status=rr.status;out.value=false;out.feasibility_certified=false;out.local_dimension=rr.local_dimension;}return out;}catch(const IntegerOverflow&){Proof r;r.status=risk;
return r;}}Proof prove_equal(const ValExpr&expr,const Rat&value=Rat(0))const{return f43(f41(expr)-Raw::constant_poly(value),0);}
Proof prove_equal(const ValExpr&expr,I64 value)const{return prove_equal(expr,Rat(value));}
Proof prove_greater_equal(const ValExpr&expr,const Rat&value=Rat(0))const{return f43(f41(expr)-Raw::constant_poly(value),1);}
Proof prove_greater_equal(const ValExpr&expr,I64 value)const{return prove_greater_equal(expr,Rat(value));}
Proof prove_greater(const ValExpr&expr,const Rat&value=Rat(0))const{return f43(f41(expr)-Raw::constant_poly(value),2);}Proof prove_greater(const ValExpr&expr,I64 value)const{return prove_greater(expr,Rat(value));
}Proof prove_less_equal(const ValExpr&expr,const Rat&value=Rat(0))const{return f43(Raw::constant_poly(value)-f41(expr),1);}
Proof prove_less_equal(const ValExpr&expr,I64 value)const{return prove_less_equal(expr,Rat(value));}
Proof prove_less(const ValExpr&expr,const Rat&value=Rat(0))const{return f43(Raw::constant_poly(value)-f41(expr),2);}Proof prove_less(const ValExpr&expr,I64 value)const{return prove_less(expr,Rat(value));}
Proof prove_equal_point(Pid a,Pid b)const{return prove_equal(dist2_expr(a,b),0);}Proof prove_not_equal_point(Pid a,Pid b)const{return prove_greater(dist2_expr(a,b),0);}
Proof prove_same_distance(Pid a,Pid b,Pid c,Pid d)const{return f43(raw_dist2(a,b)-raw_dist2(c,d),0);}Proof prove_collinear(Pid a,Pid b,Pid c)const{return prove_equal(cross_expr(a,b,a,c),0);}
Proof prove_parallel(Pid a,Pid b,Pid c,Pid d)const{return prove_equal(cross_expr(a,b,c,d),0);}Proof prove_perpendicular(Pid a,Pid b,Pid c,Pid d)const{return prove_equal(dot_expr(a,b,c,d),0);}
Proof prove_on_circle(Pid p,Pid center,const Rat&rad2)const{return prove_equal(dist2_expr(p,center),rad2);}Proof prove_left_of(Pid p,Pid a,Pid b)const{return prove_greater(cross_expr(a,b,a,p),0);}
Proof prove_right_of(Pid p,Pid a,Pid b)const{return prove_less(cross_expr(a,b,a,p),0);}Proof prove_left_or_on(Pid p,Pid a,Pid b)const{return prove_greater_equal(cross_expr(a,b,a,p),0);}
Proof prove_right_or_on(Pid p,Pid a,Pid b)const{return prove_less_equal(cross_expr(a,b,a,p),0);}Proof prove_on_segment(Pid p,Pid a,Pid b)const{auto lineProof=prove_collinear(p,a,b);
if(!lineProof.value||!lineProof.feasibility_certified)return lineProof;auto rangeProof=prove_less_equal(dot_expr(a,p,b,p),0);if(!rangeProof.value)return rangeProof;Proof res;
res.status=(lineProof.status==exactQ&&rangeProof.status==exactQ)?exactQ:deduced;res.value=true;
res.feasibility_certified=lineProof.feasibility_certified&&rangeProof.feasibility_certified;return res;}Proof prove_on_ray(Pid p,Pid origin,Pid through)const{auto lineProof=prove_collinear(origin,through,p);
if(!lineProof.value||!lineProof.feasibility_certified)return lineProof;auto dirProof=f43(raw_dot(origin,p,origin,through),1);if(!dirProof.value)return dirProof;Proof res;
res.status=(lineProof.status==exactQ&&dirProof.status==exactQ)?exactQ:deduced;res.value=true;
res.feasibility_certified=lineProof.feasibility_certified&&dirProof.feasibility_certified;return res;}Proof prove_acute_angle(Pid a,Pid vertex,Pid c)const{return f43(raw_dot(vertex,a,vertex,c),2);}
Proof prove_obtuse_angle(Pid a,Pid vertex,Pid c)const{return f43(raw_dot(vertex,a,vertex,c)*Rat(-1),2);}Proof prove_same_direction(Pid a,Pid b,Pid c,Pid d)const{auto parallel_result=prove_parallel(a,b,c,d);
if(!parallel_result.value||!parallel_result.feasibility_certified)return parallel_result;auto dot_result=f43(raw_dot(a,b,c,d),2);if(!dot_result.value)return dot_result;Proof res;res.status=exactQ;res.value=true;
res.feasibility_certified=parallel_result.feasibility_certified&&dot_result.feasibility_certified;return res;}Proof prove_opposite_direction(Pid a,Pid b,Pid c,Pid d)const{auto parallel_result=prove_parallel(a,b,c,d);
if(!parallel_result.value||!parallel_result.feasibility_certified)return parallel_result;auto dot_result=f43(raw_dot(a,b,c,d)*Rat(-1),2);if(!dot_result.value)return dot_result;Proof res;res.status=exactQ;res.value=true;
res.feasibility_certified=parallel_result.feasibility_certified&&dot_result.feasibility_certified;return res;}
Proof prove_inside_circle(Pid p,Pid center,const Rat&rad2)const{return f43(Raw::constant_poly(rad2)-raw_dist2(p,center),1);}
Proof prove_outside_circle(Pid p,Pid center,const Rat&rad2)const{return f43(raw_dist2(p,center)-Raw::constant_poly(rad2),1);}
int point_count()const noexcept{return ap;}
int constraint_count()const noexcept{return af;}
int construction_count()const noexcept{return bo;}
int raw_polynomial_count()const noexcept{return int(bf.size());}
bool has_inconsistency()const noexcept{return c9;}
static constexpr int point_capacity()noexcept{return MAX_P;}
static constexpr int constraint_capacity()noexcept{return MAX_C;}
static constexpr int variable_capacity()noexcept{return MAX_V;}
static constexpr int construction_capacity()noexcept{return MAX_K;}
void clear(){*this=GeoSolver{};}
Raw raw_circle_power(Pid p,Pid center,const Rat&rad2)const{return raw_dist2(p,center)-Raw::constant_poly(rad2);}
ValExpr circle_power_expr(Pid p,Pid center,const Rat&rad2){return raw_value_expr(raw_circle_power(p,center,rad2),QueryTrait{true,true,true,2,false});}
ValExpr circle_power_expr(Pid p,Pid center,I64 rad2){return circle_power_expr(p,center,Rat(rad2));}
Cid add_power_equal(Pid p,Pid center,const Rat&rad2,const Rat&power){return add_polynomial_equal_zero(raw_circle_power(p,center,rad2)-Raw::constant_poly(power));}
Cid add_power_equal(Pid p,Pid center,I64 rad2,I64 power){return add_power_equal(p,center,Rat(rad2),Rat(power));}
Cid add_equal_power(Pid p,Pid center_a,const Rat&radius_squared_a,Pid center_b,const Rat&radius_squared_b){return add_polynomial_equal_zero(raw_circle_power(p,center_a,radius_squared_a)-raw_circle_power(p,center_b,radius_squared_b));}
Cid add_equal_power(Pid p,Pid center_a,I64 radius_squared_a,Pid center_b,I64 radius_squared_b){return add_equal_power(p,center_a,Rat(radius_squared_a),center_b,Rat(radius_squared_b));}
Cid add_on_radical_axis(Pid p,Pid center_a,const Rat&radius_squared_a,Pid center_b,const Rat&radius_squared_b){return add_equal_power(p,center_a,radius_squared_a,center_b,radius_squared_b);}
Cid add_on_perpendicular_bisector(Pid p,Pid a,Pid b){return add_same_distance(p,a,p,b);}Arr<Cid,2>add_on_diameter_circle(Pid p,Pid a,Pid b){return{add_perpendicular(p,a,p,b),add_not_equal_point(a,b)};}
Proof prove_power_equal(Pid p,Pid center,const Rat&rad2,const Rat&power)const{return f43(raw_circle_power(p,center,rad2)-Raw::constant_poly(power),0);}
Proof prove_equal_power(Pid p,Pid center_a,const Rat&radius_squared_a,Pid center_b,const Rat&radius_squared_b)const{return f43(raw_circle_power(p,center_a,radius_squared_a)-raw_circle_power(p,center_b,radius_squared_b),0);}
Proof prove_on_radical_axis(Pid p,Pid center_a,const Rat&radius_squared_a,Pid center_b,const Rat&radius_squared_b)const{return prove_equal_power(p,center_a,radius_squared_a,center_b,radius_squared_b);}
Proof prove_on_perpendicular_bisector(Pid p,Pid a,Pid b)const{return prove_same_distance(p,a,p,b);}Proof prove_on_diameter_circle(Pid p,Pid a,Pid b)const{return prove_perpendicular(p,a,p,b);}
Proof prove_midpoint(Pid m,Pid a,Pid b)const{auto px=raw_linear(raw_x(m)*Rat(2)-raw_x(a)-raw_x(b));auto py=raw_linear(raw_y(m)*Rat(2)-raw_y(a)-raw_y(b));return f42({{px,true},{px*Rat(-1),true},{py,true},{py*Rat(-1),true}});}
Proof prove_centroid(Pid g,Pid a,Pid b,Pid c)const{auto px=raw_linear(raw_x(g)*Rat(3)-raw_x(a)-raw_x(b)-raw_x(c));auto py=raw_linear(raw_y(g)*Rat(3)-raw_y(a)-raw_y(b)-raw_y(c));
return f42({{px,true},{px*Rat(-1),true},{py,true},{py*Rat(-1),true}});}Proof prove_inside_ccw_triangle(Pid p,Pid a,Pid b,Pid c)const{auto x=prove_left_of(p,a,b);if(!x.value||!x.feasibility_certified)return x;
auto y=prove_left_of(p,b,c);if(!y.value||!y.feasibility_certified)return y;auto z=prove_left_of(p,c,a);if(!z.value)return z;z.feasibility_certified=x.feasibility_certified&&y.feasibility_certified&&z.feasibility_certified;return z;}
Proof prove_inside_or_boundary_ccw_triangle(Pid p,Pid a,Pid b,Pid c)const{auto x=prove_left_or_on(p,a,b);if(!x.value||!x.feasibility_certified)return x;auto y=prove_left_or_on(p,b,c);if(!y.value||!y.feasibility_certified)return y;
auto z=prove_left_or_on(p,c,a);if(!z.value)return z;z.feasibility_certified=x.feasibility_certified&&y.feasibility_certified&&z.feasibility_certified;return z;}
Proof prove_inside_convex_polygon_ccw(Pid p,const Vec<Pid>&polygon)const{if(polygon.size()<3)throw BadArg("polygon");Proof out;out.status=exactQ;out.value=true;out.feasibility_certified=true;
for(size_t i=0;i<polygon.size();++i){auto r=prove_left_of(p,polygon[i],polygon[(i+1)%polygon.size()]);if(!r.value||!r.feasibility_certified)return r;if(r.status!=exactQ)out.status=deduced;}return out;}
Proof prove_inside_or_boundary_convex_polygon_ccw(Pid p,const Vec<Pid>&polygon)const{if(polygon.size()<3)throw BadArg("polygon");Proof out;out.status=exactQ;out.value=true;
out.feasibility_certified=true;for(size_t i=0;i<polygon.size();++i){auto r=prove_left_or_on(p,polygon[i],polygon[(i+1)%polygon.size()]);if(!r.value||!r.feasibility_certified)return r;if(r.status!=exactQ)out.status=deduced;}
return out;}
private:Opt<Proof>f5c()const{
#if !GS_ENABLE_SMALL_LINEAR_FAST_PATH
return nullopt;
#else
if(bo||!bf.empty())return nullopt;
auto impossible=[](){
	Proof r;r.status=noSol;r.value=false;r.feasibility_certified=r.solution_set_complete=true;return r;
};
Proof out;if(c9)return impossible();auto parent=representatives();Arr<bool,MAX_P>xk{},yk{};Arr<Integer,MAX_P>xv{},yv{};for(int i=0;i<ap;++i){int r=parent[i];
if(hb[i].x_known){if(hb[i].x.den!=1)return nullopt;if(xk[r]&&xv[r]!=hb[i].x.num)return impossible();xk[r]=true;xv[r]=hb[i].x.num;}
if(hb[i].y_known){if(hb[i].y.den!=1)return nullopt;if(yk[r]&&yv[r]!=hb[i].y.num)return impossible();yk[r]=true;yv[r]=hb[i].y.num;}}
struct L{int rank{0};Integer a{},b{},c{},d{},e{},f{};bool bad{false};};Arr<L,MAX_P>ls{};auto add_line=[&](int r,Integer A,Integer B,Integer C){auto&z=ls[r];if(A==0&&B==0){if(C!=0)z.bad=true;return;}if(z.rank==0){z.a=A;z.b=B;z.c=C;z.rank=1;
return;}if(z.rank==1){Integer det=z.a*B-A*z.b;if(det==0){if(z.a*C!=A*z.c||z.b*C!=B*z.c)z.bad=true;return;}z.d=A;z.e=B;z.f=C;z.rank=2;return;}Integer det=z.a*z.e-z.d*z.b;Integer xn=z.c*z.e-z.f*z.b,yn=z.a*z.f-z.d*z.c;
if(A*xn+B*yn!=C*det)z.bad=true;};for(int i=0;i<ap;++i)if(parent[i]==i){if(xk[i])add_line(i,Integer(1),Integer(0),xv[i]);if(yk[i])add_line(i,Integer(0),Integer(1),yv[i]);}for(int i=0;i<af;++i){const auto&c=bq[i];if(!c.active)continue;
if(c.kind==Ck::FixPoint||c.kind==Ck::FixX||c.kind==Ck::FixY||c.kind==Ck::EqualPoint)continue;if(c.kind!=Ck::SameDistance)return nullopt;
int a=parent[c.p[0].value],b=parent[c.p[1].value],cc=parent[c.p[2].value],d=parent[c.p[3].value],t=-1,u=-1,v=-1;if(a==cc){t=a;u=b;v=d;}
else if(a==d){t=a;u=b;v=cc;}
else if(b==cc){t=b;u=a;v=d;}
else if(b==d){t=b;u=a;v=cc;}else return nullopt;if(u==v)continue;if(t==u||t==v||!xk[u]||!yk[u]||!xk[v]||!yk[v])return nullopt;Integer A=Integer(2)*(xv[v]-xv[u]),B=Integer(2)*(yv[v]-yv[u]);
Integer C=xv[v]*xv[v]+yv[v]*yv[v]-xv[u]*xv[u]-yv[u]*yv[u];add_line(t,A,B,C);}int dim=0;for(int i=0;i<ap;++i)if(parent[i]==i){if(ls[i].bad)return impossible();dim+=2-ls[i].rank;}out.status=dim?freeVal:exactQ;out.value=true;out.feasibility_certified=true;out.solution_set_complete=true;out.local_dimension=int16_t(dim);out.solution_count=dim?0:1;return out;
#endif
}int ap{0};int af{0};int bo{0};bool c9{false};Arr<PointState,MAX_P>hb{};Arr<Constraint,MAX_C>bq{};Arr<ConstructionNode,MAX_K>g6{};Vec<Raw>bf{};
static bool is_value_status(St s){return s==exactQ||s==deduced||s==verified||s==St::CertifiedAlgebraic||s==sameVal;}
static Answer no_solution(){auto r=reply(noSol);r.feasibility_certified=r.solution_set_complete=true;return r;}
static Answer reply(St status,Real value=0){Answer r;r.status=status;r.value=value;return r;}
bool coordinate_free(const Context&ctx)const{for(int i=0;i<ap;++i)if(ctx.point[i].x_known||ctx.point[i].y_known)return false;for(int i=0;i<af;++i){const auto&a1=bq[i];if(!a1.active)continue;
if(a1.kind==Ck::CoordinateXRange||a1.kind==Ck::CoordinateYRange||a1.kind==Ck::PolynomialEqualZero||a1.kind==Ck::PolynomialGreaterEqualZero||a1.kind==Ck::PolynomialGreaterZero)return false;}return true;}
bool has_metric_scale()const{for(int i=0;i<af;++i){const auto&c=bq[i];if(!c.active)continue;if((c.kind==Ck::Distance2Equal||c.kind==Ck::OnCircle||c.kind==Ck::InsideCircle||c.kind==Ck::OutsideCircle)&&!c.parameter[0].is_zero())return true;}
return false;}Opt<Rat>f40(Pid a,Pid b)const{for(int i=0;i<af;++i){const auto&c=bq[i];if(!c.active)continue;bool iz=(c.p[0].value==a.value&&c.p[1].value==b.value)||(c.p[0].value==b.value&&c.p[1].value==a.value);
if(iz&&(c.kind==Ck::Distance2Equal||c.kind==Ck::OnCircle))return c.parameter[0];}return nullopt;}
void set_x_exact(Context&ctx,Pid p,const Rat&x)const{int representative=ctx.representative[p.value];for(int i=0;i<ap;++i)if(ctx.representative[i]==representative){if(ctx.point[i].x_known&&ctx.point[i].x!=x)ctx.inconsistent=true;
ctx.point[i].x_known=true;ctx.point[i].x=x;}}
void set_y_exact(Context&ctx,Pid p,const Rat&y)const{int representative=ctx.representative[p.value];for(int i=0;i<ap;++i)if(ctx.representative[i]==representative){if(ctx.point[i].y_known&&ctx.point[i].y!=y)ctx.inconsistent=true;
ctx.point[i].y_known=true;ctx.point[i].y=y;}}Opt<pair<Pid,Pid>>choose_frame_pair(const Context&ctx)const{auto usable=[&](Pid a,Pid b){return valid(a)&&valid(b)&&ctx.representative[a.value]!=ctx.representative[b.value];};for(int i=0;i<af;
++i){const auto&c=bq[i];if(!c.active)continue;if((c.kind==Ck::Distance2Equal||c.kind==Ck::OnCircle)&&c.parameter[0].sign()>0&&usable(c.p[0],c.p[1]))return pair{c.p[0],c.p[1]};}for(int i=0;i<af;++i){const auto&c=bq[i];if(!c.active)continue;
if(c.kind==Ck::NotEqualPoint&&usable(c.p[0],c.p[1]))return pair{c.p[0],c.p[1]};if((c.kind==Ck::Parallel||c.kind==Ck::Perpendicular)&&usable(c.p[0],c.p[1]))return pair{c.p[0],c.p[1]};}return nullopt;}
void normalize_frame(Context&ctx,const QueryTrait*trait)const{if(!coordinate_free(ctx))return;auto pair=choose_frame_pair(ctx);if(!pair)return;Pid a=pair->first,b=pair->second;set_x_exact(ctx,a,Rat(0));set_y_exact(ctx,a,Rat(0));
set_y_exact(ctx,b,Rat(0));ctx.frame_normalized=true;ctx.frame_origin=a;ctx.frame_axis=b;if(auto d2=f40(a,b)){if(auto j6=rational_sqrt_exact(*d2)){if(j6->sign()>0)set_x_exact(ctx,b,*j6);else ctx.inconsistent=true;}else{ctx.frame_positive_x=true;
}}
else if(!has_metric_scale()&&(!trait||trait->scale_degree==0)){set_x_exact(ctx,b,Rat(1));}else{ctx.frame_positive_x=true;}}
Raw f41(const ValExpr&expr)const{switch(expr.kind){case Vk::CoordinateX:return raw_linear(raw_x(expr.p[0]));case Vk::CoordinateY:return raw_linear(raw_y(expr.p[0]));case Vk::Distance2:return raw_dist2(expr.p[0],expr.p[1]);
case Vk::Dot:return raw_dot(expr.p[0],expr.p[1],expr.p[2],expr.p[3]);case Vk::Cross:return raw_cross(expr.p[0],expr.p[1],expr.p[2],expr.p[3]);case Vk::Area2:return raw_cross(expr.p[0],expr.p[1],expr.p[0],expr.p[2]);
case Vk::RawPolynomial:if(expr.polynomial_index>=bf.size())throw std::out_of_range("raw polynomial id");return bf[expr.polynomial_index];}return{};}
Proof f42(std::initializer_list<pair<Raw,bool>>negations)const{auto base=satisfiable();if(base.status==noSol){Proof res;res.status=noSol;res.value=false;res.feasibility_certified=true;
return res;}bool uncertain=false;for(const auto&item:negations){GeoSolver trial=*this;if(item.second)trial.add_polynomial_greater_zero(item.first);else trial.add_polynomial_greater_equal_zero(item.first);auto counterexample=trial.satisfiable();
if(counterexample.value){Proof res;res.status=counterexample.feasibility_certified?deduced:verified;res.value=false;res.feasibility_certified=counterexample.feasibility_certified;
res.solution_count=counterexample.solution_count;res.local_dimension=counterexample.local_dimension;return res;}if(counterexample.status!=noSol||!counterexample.feasibility_certified)uncertain=true;}Proof res;
if(uncertain){res.status=unsure;res.value=false;res.feasibility_certified=false;}else{res.status=exactQ;res.value=true;res.feasibility_certified=true;}return res;}
Proof f43(const Raw&poly,int relation)const{try{if(relation==0)return f42({{poly,true},{poly*Rat(-1),true}});if(relation==1)return f42({{poly*Rat(-1),true}});return f42({{poly*Rat(-1),false}});}
catch(const IntegerOverflow&){Proof res;res.status=risk;return res;}catch(const std::length_error&){Proof res;res.status=St::Unsupported;return res;}}
Arr<Cid,2>linear_pair(const RawAffine&x,const RawAffine&y){
	return{add_polynomial_equal_zero(raw_linear(x)),add_polynomial_equal_zero(raw_linear(y))};
}
void bound_pair(const RawAffine&x,const RawAffine&y,const Rat&r){
	auto c=RawAffine::constant_expr(r);
	for(auto v:{&x,&y}){
		add_polynomial_greater_equal_zero(raw_linear(c+*v));
		add_polynomial_greater_equal_zero(raw_linear(c-*v));
	}
}
void chkPt(Pid p)const{if(!valid(p)||p.value>=ap)throw std::out_of_range("Invalid PointId");}
Cid addC(const Constraint&c){for(Pid p:c.p)if(valid(p))chkPt(p);if(af>=MAX_C)throw std::length_error("GS_MAX_CONSTRAINTS exceeded");bq[af]=c;return Cid{uint16_t(af++)};}
Kid add_construction(const ConstructionNode&n){if(bo>=MAX_K)throw std::length_error("GS_MAX_CONSTRUCTIONS exceeded");g6[bo]=n;return Kid{uint16_t(bo++)};}
uint16_t store_raw_polynomial(const Raw&poly){if(bf.size()>=GS_MAX_RAW_POLYNOMIALS)throw std::length_error("GS_MAX_RAW_POLYNOMIALS exceeded");bf.push_back(poly);return uint16_t(bf.size()-1);}
static ValExpr make_value_expr(Vk kind,Arr<Pid,4>p,QueryTrait trait){return{kind,p,INVALID_ID,trait};}
Arr<int,MAX_P>representatives()const{
	PointSets<MAX_P>uf;
	uf.init(ap);
	for(int i=0;i<af;++i){
		const auto&c=bq[i];
		if(c.active&&c.kind==Ck::EqualPoint)uf.unite(c.p[0].value,c.p[1].value);
	}
	for(int i=0;i<ap;++i)uf.gi[i]=uf.find(i);
	return uf.gi;
}
Context build_context()const{
	Context ctx;
	ctx.inconsistent=c9;
	auto&r=ctx.representative;
	r=representatives();
	// Merge coordinates at each representative before copying to its aliases.
	for(int i=0;i<ap;++i){
		auto&v=ctx.point[r[i]];
		const auto&p=hb[i];
		if(p.x_known){if(v.x_known&&v.x!=p.x)ctx.inconsistent=true;v.x_known=true;v.x=p.x;}
		if(p.y_known){if(v.y_known&&v.y!=p.y)ctx.inconsistent=true;v.y_known=true;v.y=p.y;}
	}
	for(int i=0;i<ap;++i)if(i!=r[i])ctx.point[i]=ctx.point[r[i]];
	for(int i=0;i<af;++i){
		const auto&c=bq[i];
		if(c.active&&c.kind==Ck::NotEqualPoint&&r[c.p[0].value]==r[c.p[1].value])ctx.inconsistent=true;
	}
	return ctx;
}
void set_point_exact(Context&ctx,Pid p,const Rat&x,const Rat&y)const{int r=ctx.representative[p.value];
for(int i=0;i<ap;++i)if(ctx.representative[i]==r){if((ctx.point[i].x_known&&ctx.point[i].x!=x)||(ctx.point[i].y_known&&ctx.point[i].y!=y))ctx.inconsistent=true;ctx.point[i].x_known=ctx.point[i].y_known=true;ctx.point[i].x=x;ctx.point[i].y=y;}}
bool point_known(const Context&ctx,Pid p)const{return ctx.point[p.value].x_known&&ctx.point[p.value].y_known;}
void f3b(Context&ctx)const{bool bk=true;int jo=0;while(bk&&!ctx.inconsistent&&jo++<=bo+ap){bk=false;for(int i=0;i<bo;++i){const auto&n=g6[i];if(!n.active||!valid(n.output[0])||point_known(ctx,n.output[0]))continue;bool ji=true;for(int k=0;
k<n.input_count;++k)if(!point_known(ctx,n.input[k])){ji=false;break;}if(!ji)continue;auto get=[&](Pid p){return Vec2<Rat>{ctx.point[p.value].x,ctx.point[p.value].y};};if(n.kind==Kk::Midpoint){auto a=get(n.input[0]),b=get(n.input[1]);
set_point_exact(ctx,n.output[0],(a.x+b.x)/Rat(2),(a.y+b.y)/Rat(2));bk=true;}
else if(n.kind==Kk::DivisionPoint){auto a=get(n.input[0]),b=get(n.input[1]);Rat h4=n.parameter[0]+n.parameter[1];set_point_exact(ctx,n.output[0],(a.x*n.parameter[0]+b.x*n.parameter[1])/h4,(a.y*n.parameter[0]+b.y*n.parameter[1])/h4);bk=true;}
else if(n.kind==Kk::Centroid){auto a=get(n.input[0]),b=get(n.input[1]),c=get(n.input[2]);set_point_exact(ctx,n.output[0],(a.x+b.x+c.x)/Rat(3),(a.y+b.y+c.y)/Rat(3));bk=true;}
else if(n.kind==Kk::LineLineIntersection){auto a=get(n.input[0]),b=get(n.input[1]),c=get(n.input[2]),d=get(n.input[3]);auto u=b-a,v=d-c;Rat det=cross(u,v);if(det.is_zero())continue;Rat t=cross(c-a,v)/det;auto p=a+u*t;
set_point_exact(ctx,n.output[0],p.x,p.y);bk=true;}
else if(n.kind==Kk::FootOfPerpendicular||n.kind==Kk::ReflectionAcrossLine){auto p=get(n.input[0]),a=get(n.input[1]),b=get(n.input[2]);auto d=b-a;Rat den=norm2(d);if(den.is_zero()){ctx.inconsistent=true;continue;}Rat t=dot(p-a,d)/den;
auto jh=a+d*t;if(n.kind==Kk::FootOfPerpendicular)set_point_exact(ctx,n.output[0],jh.x,jh.y);else set_point_exact(ctx,n.output[0],jh.x*Rat(2)-p.x,jh.y*Rat(2)-p.y);bk=true;}
else if(n.kind==Kk::Circumcenter||n.kind==Kk::Orthocenter){auto a=get(n.input[0]),b=get(n.input[1]),c=get(n.input[2]);Rat a11,a12,a21,a22,r1,r2;if(n.kind==Kk::Circumcenter){a11=(b.x-a.x)*Rat(2);a12=(b.y-a.y)*Rat(2);a21=(c.x-a.x)*Rat(2);
a22=(c.y-a.y)*Rat(2);r1=norm2(b)-norm2(a);r2=norm2(c)-norm2(a);}else{auto u=b-c,v=a-c;a11=u.x;a12=u.y;a21=v.x;a22=v.y;r1=dot(a,u);r2=dot(b,v);}Rat b6=a11*a22-a12*a21;if(b6.is_zero())continue;Rat x=(r1*a22-a12*r2)/b6;Rat y=(a11*r2-r1*a21)/b6;
set_point_exact(ctx,n.output[0],x,y);bk=true;}
else if(n.kind==Kk::LineCircleIntersection){auto a=get(n.input[0]),b=get(n.input[1]),o=get(n.input[2]);auto d=b-a,f=a-o;Rat qa=norm2(d),qb=dot(f,d)*Rat(2),qc=norm2(f)-n.parameter[0];if(qa.is_zero()){ctx.inconsistent=true;continue;}
Rat bg=qb*qb-qa*qc*Rat(4);auto d8=rational_sqrt_exact(bg);if(!d8||!d8->is_zero())continue;Rat t=(-qb)/(qa*Rat(2));auto res=a+d*t;set_point_exact(ctx,n.output[0],res.x,res.y);bk=true;}
else if(n.kind==Kk::CircleCircleIntersection){auto o1=get(n.input[0]),o2=get(n.input[1]);auto d=o2-o1;Rat d2=norm2(d);if(d2.is_zero())continue;Rat eg=n.parameter[0]-n.parameter[1]+d2;Rat t=eg/(d2*Rat(2));auto dg=o1+d*t;
Rat h2=n.parameter[0]-norm2(dg-o1);auto h=rational_sqrt_exact(h2);if(!h||!h->is_zero())continue;set_point_exact(ctx,n.output[0],dg.x,dg.y);bk=true;}}}}
void assign_variables(Context&ctx)const{ctx.nv=0;ctx.x_var.fill(INVALID_VAR);ctx.y_var.fill(INVALID_VAR);Arr<int,MAX_P>it{},is{};it.fill(INVALID_VAR);is.fill(INVALID_VAR);for(int i=0;i<ap;++i){int r=ctx.representative[i];
if(!ctx.point[i].x_known&&it[r]==INVALID_VAR)it[r]=ctx.nv++;if(!ctx.point[i].y_known&&is[r]==INVALID_VAR)is[r]=ctx.nv++;ctx.x_var[i]=ctx.point[i].x_known?INVALID_VAR:it[r];ctx.y_var[i]=ctx.point[i].y_known?INVALID_VAR:is[r];}
if(ctx.nv>MAX_V)throw std::length_error("GS_MAX_VARIABLES exceeded");}Aff<MAX_V>coord(const Context&ctx,Pid p,bool x)const{const auto&s=ctx.point[p.value];
if(x)return s.x_known?Aff<MAX_V>::constant_expr(s.x):Aff<MAX_V>::variable_expr(ctx.x_var[p.value]);return s.y_known?Aff<MAX_V>::constant_expr(s.y):Aff<MAX_V>::variable_expr(ctx.y_var[p.value]);}
Poly coordQ(const Context&ctx,Pid p,bool x)const{auto a=coord(ctx,p,x);Poly q;q.constant=a.constant;q.linear=a.coefficient;return q;}
// Substitute fixed coordinates and fold shared variables directly into each monomial.
Poly lower_raw(const Context&ctx,const Raw&raw)const{
	Poly r;
	r.constant=raw.constant;
	auto id=[&](int i){return i%2?ctx.y_var[i/2]:ctx.x_var[i/2];};
	auto v=[&](int i)->const Rat&{auto&p=ctx.point[i/2];return i%2?p.y:p.x;};
	for(int i=0;i<2*ap;++i)if(!raw.linear[i].is_zero()){
		int a=id(i);
		if(a<0)r.constant+=v(i)*raw.linear[i];
		else r.linear[a]+=raw.linear[i];
	}
	for(int i=0;i<2*ap;++i)for(int j=i;j<2*ap;++j){
		const auto&q=raw.quadratic[raw.qindex(i,j)];
		if(q.is_zero())continue;
		int a=id(i),b=id(j);
		if(a<0&&b<0)r.constant+=v(i)*v(j)*q;
		else if(a<0)r.linear[b]+=v(i)*q;
		else if(b<0)r.linear[a]+=v(j)*q;
		else r.q(a,b)+=q;
	}
	return r;
}
Poly sqDist(const Context&ctx,Pid a,Pid b)const{auto dx=coord(ctx,a,true)-coord(ctx,b,true);auto dy=coord(ctx,a,false)-coord(ctx,b,false);return affine_product(dx,dx)+affine_product(dy,dy);}
Poly dot_poly(const Context&ctx,Pid a,Pid b,Pid c,Pid d)const{auto ux=coord(ctx,b,true)-coord(ctx,a,true);auto uy=coord(ctx,b,false)-coord(ctx,a,false);auto vx=coord(ctx,d,true)-coord(ctx,c,true);
auto vy=coord(ctx,d,false)-coord(ctx,c,false);return affine_product(ux,vx)+affine_product(uy,vy);}Poly cross_poly(const Context&ctx,Pid a,Pid b,Pid c,Pid d)const{auto ux=coord(ctx,b,true)-coord(ctx,a,true);
auto uy=coord(ctx,b,false)-coord(ctx,a,false);auto vx=coord(ctx,d,true)-coord(ctx,c,true);auto vy=coord(ctx,d,false)-coord(ctx,c,false);return affine_product(ux,vy)-affine_product(uy,vx);}
Poly lower_value_expr(const Context&ctx,const ValExpr&e)const{switch(e.kind){case Vk::CoordinateX:return coordQ(ctx,e.p[0],true);case Vk::CoordinateY:return coordQ(ctx,e.p[0],false);
case Vk::Distance2:return sqDist(ctx,e.p[0],e.p[1]);case Vk::Dot:return dot_poly(ctx,e.p[0],e.p[1],e.p[2],e.p[3]);case Vk::Cross:return cross_poly(ctx,e.p[0],e.p[1],e.p[2],e.p[3]);
case Vk::Area2:return cross_poly(ctx,e.p[0],e.p[1],e.p[0],e.p[2]);case Vk::RawPolynomial:if(e.polynomial_index>=bf.size())throw std::out_of_range("Invalid raw polynomial index");return lower_raw(ctx,bf[e.polynomial_index]);}return{};}
Lowered lower_constraints(const Context&ctx)const{Lowered low;
// A construction may have contradicted a fixed coordinate. Encode 0 > 0.
if(ctx.inconsistent){low.gtr.emplace_back();return low;}
auto zero_eq=[&](Poly p){low.eqs.push_back(std::move(p));
};auto ge=[&](Poly p){low.geq.push_back(std::move(p));};auto gt=[&](Poly p){low.gtr.push_back(std::move(p));};for(int i=0;i<af;++i){const Constraint&c=bq[i];if(!c.active)continue;
switch(c.kind){case Ck::FixPoint:case Ck::FixX:case Ck::FixY:case Ck::EqualPoint:break;case Ck::NotEqualPoint:gt(sqDist(ctx,c.p[0],c.p[1]));break;case Ck::Collinear:case Ck::OnLine:zero_eq(cross_poly(ctx,c.p[1],c.p[2],c.p[1],c.p[0]));break;
case Ck::Parallel:zero_eq(cross_poly(ctx,c.p[0],c.p[1],c.p[2],c.p[3]));gt(sqDist(ctx,c.p[0],c.p[1]));gt(sqDist(ctx,c.p[2],c.p[3]));break;case Ck::Perpendicular:zero_eq(dot_poly(ctx,c.p[0],c.p[1],c.p[2],c.p[3]));
gt(sqDist(ctx,c.p[0],c.p[1]));gt(sqDist(ctx,c.p[2],c.p[3]));break;case Ck::Distance2Equal:zero_eq(sqDist(ctx,c.p[0],c.p[1])-Poly::constant_poly(c.parameter[0]));break;
case Ck::SameDistance:zero_eq(sqDist(ctx,c.p[0],c.p[1])-sqDist(ctx,c.p[2],c.p[3]));break;case Ck::Midpoint:{auto mx=coord(ctx,c.p[0],true),my=coord(ctx,c.p[0],false);auto ax=coord(ctx,c.p[1],true),ay=coord(ctx,c.p[1],false);
auto bx=coord(ctx,c.p[2],true),by=coord(ctx,c.p[2],false);zero_eq(affine_to_poly(mx*Rat(2)-ax-bx));zero_eq(affine_to_poly(my*Rat(2)-ay-by));break;}case Ck::DivisionPoint:{Rat wa=c.parameter[0],wb=c.parameter[1],h4=wa+wb;
auto px=coord(ctx,c.p[0],true),py=coord(ctx,c.p[0],false);auto ax=coord(ctx,c.p[1],true),ay=coord(ctx,c.p[1],false);auto bx=coord(ctx,c.p[2],true),by=coord(ctx,c.p[2],false);zero_eq(affine_to_poly(px*h4-ax*wa-bx*wb));
zero_eq(affine_to_poly(py*h4-ay*wa-by*wb));break;}case Ck::Centroid:{auto gx=coord(ctx,c.p[0],true),gy=coord(ctx,c.p[0],false);auto ax=coord(ctx,c.p[1],true),ay=coord(ctx,c.p[1],false);auto bx=coord(ctx,c.p[2],true),by=coord(ctx,c.p[2],false);
auto cx=coord(ctx,c.p[3],true),cy=coord(ctx,c.p[3],false);zero_eq(affine_to_poly(gx*Rat(3)-ax-bx-cx));zero_eq(affine_to_poly(gy*Rat(3)-ay-by-cy));break;}case Ck::OrthocenterConstraint:zero_eq(dot_poly(ctx,c.p[1],c.p[0],c.p[2],c.p[3]));
zero_eq(dot_poly(ctx,c.p[2],c.p[0],c.p[1],c.p[3]));break;case Ck::OnSegment:{zero_eq(cross_poly(ctx,c.p[1],c.p[2],c.p[1],c.p[0]));auto d=dot_poly(ctx,c.p[1],c.p[0],c.p[2],c.p[0]);ge(d*Rat(-1));break;}
case Ck::LeftOf:gt(cross_poly(ctx,c.p[1],c.p[2],c.p[1],c.p[0]));break;case Ck::RightOf:gt(cross_poly(ctx,c.p[1],c.p[0],c.p[1],c.p[2]));break;case Ck::OnCircle:zero_eq(sqDist(ctx,c.p[0],c.p[1])-Poly::constant_poly(c.parameter[0]));break;
case Ck::InsideCircle:ge(Poly::constant_poly(c.parameter[0])-sqDist(ctx,c.p[0],c.p[1]));break;case Ck::OutsideCircle:ge(sqDist(ctx,c.p[0],c.p[1])-Poly::constant_poly(c.parameter[0]));break;
case Ck::CoordinateXRange:{auto bz=coordQ(ctx,c.p[0],true);ge(bz-Poly::constant_poly(c.parameter[0]));ge(Poly::constant_poly(c.parameter[1])-bz);int a5=ctx.x_var[c.p[0].value];
if(a5!=INVALID_VAR){if(!low.has_lower[a5]||low.lower_bound[a5]<c.parameter[0]){low.has_lower[a5]=true;low.lower_bound[a5]=c.parameter[0];}if(!low.has_upper[a5]||c.parameter[1]<low.upper_bound[a5]){low.has_upper[a5]=true;
low.upper_bound[a5]=c.parameter[1];}}break;}case Ck::CoordinateYRange:{auto bz=coordQ(ctx,c.p[0],false);ge(bz-Poly::constant_poly(c.parameter[0]));ge(Poly::constant_poly(c.parameter[1])-bz);int a5=ctx.y_var[c.p[0].value];
if(a5!=INVALID_VAR){if(!low.has_lower[a5]||low.lower_bound[a5]<c.parameter[0]){low.has_lower[a5]=true;low.lower_bound[a5]=c.parameter[0];}if(!low.has_upper[a5]||c.parameter[1]<low.upper_bound[a5]){low.has_upper[a5]=true;
low.upper_bound[a5]=c.parameter[1];}}break;}case Ck::PolynomialEqualZero:case Ck::PolynomialGreaterEqualZero:case Ck::PolynomialGreaterZero:{if(c.polynomial_index>=bf.size())throw std::out_of_range("Invalid raw polynomial index");
auto poly=lower_raw(ctx,bf[c.polynomial_index]);if(c.kind==Ck::PolynomialEqualZero)zero_eq(std::move(poly));else if(c.kind==Ck::PolynomialGreaterEqualZero)ge(std::move(poly));else gt(std::move(poly));break;}}}
if(ctx.frame_normalized&&ctx.frame_positive_x){gt(affine_to_poly(coord(ctx,ctx.frame_axis,true)-coord(ctx,ctx.frame_origin,true)));}return low;}
static Poly affine_to_poly(const Aff<MAX_V>&a){Poly q;q.constant=a.constant;q.linear=a.coefficient;return q;}
bool constants_ok(const Lowered&low,int nvar)const{for(const auto&p:low.eqs)if(p.is_constant(nvar)&&!p.constant.is_zero())return false;for(const auto&p:low.geq)if(p.is_constant(nvar)&&p.constant.sign()<0)return false;
for(const auto&p:low.gtr)if(p.is_constant(nvar)&&p.constant.sign()<=0)return false;return true;}
Opt<Rat>f3f(const Vec<Poly>&eq,const Poly&q,int nvar)const{
	int e4=eq.size();
	if(!e4)return nullopt;
	// Write nonconstant coefficients directly into the augmented matrix.
	Vec<Vec<Rat>>mat(nvar*(nvar+3)/2,Vec<Rat>(e4+1));
	for(int c=0;c<=e4;++c){
		const auto&p=c==e4?q:eq[c];
		int r=0;
		for(int i=0;i<nvar;++i)mat[r++][c]=p.linear[i];
		for(int i=0;i<nvar;++i)for(int j=i;j<nvar;++j)mat[r++][c]=p.q(i,j);
	}
RrefResult rr=rref(std::move(mat),e4);
if(rr.inconsistent)return nullopt;Vec<Rat>lambda(e4);for(int row=0;row<rr.rank;++row)lambda[rr.pivot_column[row]]=rr.rref[row][e4];Rat res=q.constant;for(int i=0;i<e4;++i)res-=lambda[i]*eq[i].constant;return res;}
// Round outwards for the numerator, denominator and division.
static Iv real_bounds(const Rat&v){
	Real n=integer_to_real(v.num),d=integer_to_real(v.den);
	if(v.den==1&&fabs(n)<std::ldexp(Real(1),Lim<Real>::digits))return Iv(n);
	if(!std::isfinite(n)||!std::isfinite(d))return Iv(-Lim<Real>::infinity(),Lim<Real>::infinity());
	Real lo=interval_down(interval_down(fabs(n))/interval_up(d));
	Real hi=interval_up(interval_up(fabs(n))/interval_down(d));
	return n<0?Iv(-hi,-lo):Iv(lo,hi);
}
// Borrow inequalities from low until substitution, avoiding dense polynomial copies.
struct System{
	Vec<Vec<Rat>>mtx;
	Vec<Poly>nonlinear;
	Vec<const Poly*>ge,gt;
	bool split(const Lowered&low,int n){
		for(const auto&p:low.eqs){
			if(!p.is_linear(n)){nonlinear.push_back(p);continue;}
			mtx.emplace_back(n+1);
			std::copy_n(p.linear.begin(),n,mtx.back().begin());
			mtx.back()[n]=-p.constant;
		}
		for(const auto&p:low.geq){
			auto sign=f44(p,n);
			if(sign==Qgs::Nonpositive)nonlinear.push_back(p);
			else if(sign==Qgs::Unknown)ge.push_back(&p);
		}
		for(const auto&p:low.gtr){
			auto sign=f44(p,n);
			if(sign==Qgs::Nonpositive||sign==Qgs::Zero)return false;
			gt.push_back(&p);
		}
		return true;
	}
};
OptRes f3e(const ValExpr&fp,bool a6)const{try{OptRes out;Context ctx=build_context();if(ctx.inconsistent){out.status=noSol;out.feasibility_certified=true;return out;}bool a4=coordinate_free(ctx);
if(a4&&fp.trait.requires_absolute_frame){out.status=frameDep;return out;}if(a4&&fp.trait.scale_degree!=0&&!has_metric_scale()){out.status=freeVal;return out;}if(a4)normalize_frame(ctx,&fp.trait);f3b(ctx);
assign_variables(ctx);Lowered low=lower_constraints(ctx);Poly dd=lower_value_expr(ctx,fp);
System sys;
if(!sys.split(low,ctx.nv)){out.status=noSol;out.feasibility_certified=out.optimality_certified=true;return out;}
auto aq=f28<MAX_V>(std::move(sys.mtx),sys.nonlinear,ctx.nv);
if(aq.inconsistent){out.status=noSol;out.feasibility_certified=true;
return out;}auto&sol=aq.solution;auto&cd=aq.nonlinear;Vec<Poly>geq,gtr;for(auto p:sys.ge)geq.push_back(f27(*p,sol));
for(auto p:sys.gt)gtr.push_back(f27(*p,sol));Poly a9=f27(dd,sol);auto lift=[&](const Values&a7){Values eu{};for(int i=0;i<ctx.nv;++i){eu[i]=sol.constant[i].to_real();for(int k=0;
k<sol.free_count;++k)eu[i]+=sol.coefficient[i][k].to_real()*a7[k];}return eu;};if(sol.free_count>0&&cd.empty()&&a9.is_linear(sol.free_count)){bool lpok=true;for(const auto&p:geq)lpok=lpok&&p.is_linear(sol.free_count);
for(const auto&p:gtr)lpok=lpok&&p.is_linear(sol.free_count);if(lpok){auto lp=f4r<MAX_V>(geq,gtr,a9,sol.free_count,a6);if(lp.applicable){if(!lp.feasible){out.status=noSol;out.feasibility_certified=out.optimality_certified=true;
return out;}if(lp.unbounded){out.status=St::Unbounded;out.feasibility_certified=out.optimality_certified=true;out.attained=false;out.local_dimension=int16_t(sol.free_count);return out;}
out.status=lp.attained?exactQ:St::OptimumNotAttained;out.value=out.lower_bound=out.upper_bound=lp.value.to_real();out.error_bound=0;out.candidate_count=1;out.local_dimension=int16_t(sol.free_count);
out.feasibility_certified=out.optimality_certified=true;out.attained=lp.attained;return out;}}}
// Optimize a linear form on a translated ellipsoid before general bound propagation.
auto linearOpt=[&]()->Opt<OptRes>{
	int n=sol.free_count;
	if(n<=1||cd.size()!=1||!a9.is_linear(n))return nullopt;
	for(const auto&p:geq)if(!p.is_constant(n)||p.constant.sign()<0)return nullopt;
	for(const auto&p:gtr)if(!p.is_constant(n)||p.constant.sign()<=0)return nullopt;
	const auto&p=cd.front();
	Vec<Vec<Rat>>metric(n,Vec<Rat>(n));
	Rat sign=p.q(0,0).sign()<0?-1:1;
	Vec<Rat>rhs(n),dir(n);
	for(int i=0;i<n;++i){
		metric[i][i]=sign*p.q(i,i);
		for(int j=i+1;j<n;++j)metric[i][j]=metric[j][i]=sign*p.q(i,j)/Rat(2);
		rhs[i]=-sign*p.linear[i]/Rat(2);
		dir[i]=a9.linear[i];
	}
	if(!f21(metric))return nullopt;
	auto center=f24(metric,rhs),dual=f24(metric,dir);
	if(!center||!dual)return nullopt;
	Rat rho=-sign*p.constant,base=a9.constant,norm;
	for(int i=0;i<n;++i){
		rho+=(*center)[i]*rhs[i];
		base+=dir[i]*(*center)[i];
		norm+=dir[i]*(*dual)[i];
	}
	if(rho.sign()<0||norm.sign()<0)return nullopt;
	auto radius=rational_sqrt_enclosure(rho*norm);
	if(!radius)return nullopt;
	Rat lo=a6?base-radius->second:base+radius->first;
	Rat hi=a6?base-radius->first:base+radius->second;
	OptRes r;
	r.status=lo==hi?exactQ:verified;
	r.lower_bound=real_bounds(lo).lower;
	r.upper_bound=real_bounds(hi).upper;
	if(!std::isfinite(r.lower_bound)||!std::isfinite(r.upper_bound))return nullopt;
	r.value=r.lower_bound/2+r.upper_bound/2;
	r.error_bound=max(r.value-r.lower_bound,r.upper_bound-r.value);
	r.candidate_count=1;
	r.local_dimension=rho.is_zero()?0:n-1;
	r.feasibility_certified=r.optimality_certified=r.attained=true;
	return r;
};
try{if(auto r=linearOpt())return*r;}catch(const IntegerOverflow&){/* Try general solver. */}
auto ao=f29<MAX_V>(sol,low.has_lower,low.has_upper,low.lower_bound,low.upper_bound,cd,geq,gtr);if(ao.infeasible){out.status=noSol;
out.feasibility_certified=true;out.optimality_certified=true;return out;
}[[maybe_unused]]auto freeBox=[&](Arr<Iv,MAX_V>&box){if(sol.free_count<=0||sol.free_count>GS_INTERVAL_BRANCH_MAX_VARIABLES||!ao.complete)return false;
for(int k=0;k<sol.free_count;++k){Real lower=ao.lower[k].to_real();Real upper=ao.upper[k].to_real();if(upper<lower)return false;box[k]=Iv(lower,upper);}return true;};if(sol.free_count==0){ExactRow exact{};
for(int i=0;i<ctx.nv;++i)exact[i]=sol.constant[i];if(!verify_exact(low,exact,ctx.nv)){out.status=noSol;out.feasibility_certified=true;return out;}Rat value=dd.evaluate_exact(exact,ctx.nv);out.status=exactQ;
out.value=out.lower_bound=out.upper_bound=value.to_real();out.candidate_count=1;out.local_dimension=0;out.feasibility_certified=out.optimality_certified=true;out.attained=true;return out;}Opt<T5<MAX_V>>c4;
auto f45=[&]()->Opt<OptRes>{if(!cd.empty())return nullopt;for(const auto&p:geq){if(!p.is_constant(sol.free_count))return nullopt;if(p.constant.sign()<0){OptRes r;r.status=noSol;r.feasibility_certified=r.optimality_certified=true;
return r;}}for(const auto&p:gtr){if(!p.is_constant(sol.free_count))return nullopt;if(p.constant.sign()<=0){OptRes r;r.status=noSol;r.feasibility_certified=r.optimality_certified=true;return r;}}int n=sol.free_count;
Poly target=a6?a9:a9*Rat(-1);Vec<Vec<Rat>>m(n,Vec<Rat>(n));for(int i=0;i<n;++i){m[i][i]=target.q(i,i);for(int j=i+1;j<n;++j)m[i][j]=m[j][i]=target.q(i,j)/Rat(2);}if(!f22(m)){OptRes r;r.status=St::Unbounded;
r.feasibility_certified=r.optimality_certified=true;r.attained=false;return r;}Vec<Vec<Rat>>aug(n,Vec<Rat>(n+1));for(int i=0;i<n;++i){for(int j=0;j<n;++j)aug[i][j]=Rat(2)*m[i][j];aug[i][n]=-target.linear[i];}auto rr0=rref(std::move(aug),n);
if(rr0.inconsistent){OptRes r;r.status=St::Unbounded;r.feasibility_certified=r.optimality_certified=true;r.attained=false;return r;}ExactRow x{};for(int row=0;row<rr0.rank;++row)x[rr0.pivot_column[row]]=rr0.rref[row][n];
Rat v=a9.evaluate_exact(x,n);OptRes r;r.status=exactQ;r.value=r.lower_bound=r.upper_bound=v.to_real();r.candidate_count=1;r.local_dimension=int16_t(n-rr0.rank);r.feasibility_certified=r.optimality_certified=true;
r.attained=true;return r;};if(auto uq=f45())return*uq;if(sol.free_count>1&&cd.empty()){auto e6=f25<MAX_V>(geq,gtr,a9,sol.free_count,a6);if(e6.applicable){if(e6.original_infeasible){out.status=noSol;
out.feasibility_certified=out.optimality_certified=true;return out;}if(e6.closure_feasible&&e6.attained){out.status=exactQ;out.value=out.lower_bound=out.upper_bound=e6.value.to_real();
out.candidate_count=uint16_t(e6.candidate_count);out.local_dimension=int16_t(sol.free_count);out.feasibility_certified=out.optimality_certified=true;out.attained=true;return out;}
if(e6.closure_feasible)c4=std::move(e6);}}if(sol.free_count>1&&cd.size()==1){if(auto gb=f37<MAX_V>(cd.front(),geq,gtr,a9,sol.free_count,a6))return*gb;}
if(sol.free_count>1&&cd.empty()){if(auto h1=f38<MAX_V>(geq,gtr,a9,sol.free_count,a6))return*h1;}if(sol.free_count!=1){Vec<Values>a2;auto ca=f3d(low,ctx.nv,dd,&a2);out.status=ca.status;
out.feasibility_certified=ca.feasibility_certified;out.local_dimension=ca.local_dimension;out.candidate_count=uint16_t(a2.size());
#if GS_ENABLE_INTERVAL_BRANCH
Arr<Iv,MAX_V>e7{};if(freeBox(e7)){auto g9=f2a<MAX_V>(cd,geq,gtr,a9,ao,sol.free_count,a6);auto fj=f2j<MAX_V>(cd,geq,gtr,a9,ao,sol.free_count,a6);g9.active_sets_tested+=fj.active_sets_tested;
g9.certified_points+=fj.certified_points;g9.truncated=g9.truncated||fj.truncated;for(const auto&box:fj.primal_boxes){bool duplicate=false;for(const auto&old:g9.primal_boxes){bool same=true;
for(int i=0;i<sol.free_count;++i){Real x=box[i].midpoint(),y=old[i].midpoint();if(fabs(x-y)>GS_NUMERIC_CLUSTER_TOL*(1+fabs(x)+fabs(y))){same=false;break;}}if(same){duplicate=true;break;}}if(!duplicate)g9.primal_boxes.push_back(box);}
if(!g9.primal_boxes.empty()){out.candidate_count=uint16_t(max<int>(out.candidate_count,int(g9.primal_boxes.size())));if(out.local_dimension<0){Values as{};
for(int i=0;i<sol.free_count;++i)as[i]=g9.primal_boxes.front()[i].midpoint();out.local_dimension=int16_t(sol.free_count-f14<MAX_V>(cd,as,sol.free_count));}}
auto al=f1b<MAX_V>(cd,geq,gtr,a9,e7,sol.free_count,a6,&g9.primal_boxes);if(al.infeasible_certified){out.status=noSol;out.feasibility_certified=true;out.optimality_certified=true;return out;}
if(al.has_certified_feasible){if(c4&&!c4->attained){out.status=St::OptimumNotAttained;out.value=out.lower_bound=out.upper_bound=c4->value.to_real();out.error_bound=0;
out.candidate_count=uint16_t(max<int>(out.candidate_count,max(al.candidate_count,c4->candidate_count)));out.local_dimension=int16_t(sol.free_count);out.feasibility_certified=true;
out.optimality_certified=true;out.attained=false;return out;}out.status=al.optimality_certified&&!al.attained&&!gtr.empty()?unsure:verified;if(out.status==unsure)al.optimality_certified=false;
out.value=al.value;out.lower_bound=al.lower_bound;out.upper_bound=al.upper_bound;out.error_bound=max(fabs(out.value-out.lower_bound),fabs(out.upper_bound-out.value));
out.candidate_count=uint16_t(max<int>(out.candidate_count,al.candidate_count));out.feasibility_certified=true;out.optimality_certified=al.optimality_certified;out.attained=al.attained;return out;}}
#endif
if(a2.empty())return out;Real iq=dd.evaluate(a2.front(),ctx.nv);for(const auto&e2:a2){Real value=dd.evaluate(e2,ctx.nv);if((a6&&value<iq)||(!a6&&value>iq))iq=value;}out.value=out.lower_bound=out.upper_bound=iq;out.status=verified;
out.optimality_certified=false;out.attained=false;return out;}for(const auto&poly:geq)if(poly.is_constant(1)&&poly.constant.sign()<0){out.status=noSol;out.feasibility_certified=true;return out;}
for(const auto&poly:gtr)if(poly.is_constant(1)&&poly.constant.sign()<=0){out.status=noSol;out.feasibility_certified=true;return out;}if(a9.is_constant(1)){auto cz=f3d(low,ctx.nv,nullopt);
out.status=cz.status==noSol?noSol:(cz.feasibility_certified?exactQ:deduced);out.value=out.lower_bound=out.upper_bound=a9.constant.to_real();out.feasibility_certified=cz.feasibility_certified;
out.optimality_certified=cz.feasibility_certified;out.local_dimension=cz.local_dimension;out.attained=cz.status!=noSol;return out;}Up b4;for(const auto&poly:cd){Up current({poly.constant,poly.linear[0],poly.q(0,0)});current.trim();
if(current.is_zero())continue;b4=b4.is_zero()?poly_monic(current):poly_gcd(b4,current);}
struct CandidateInterval{Real value{0};Iv objective{};bool b3{false};};Vec<CandidateInterval>dc;if(!b4.is_zero()){if(b4.degree()==0){out.status=noSol;out.feasibility_certified=true;return out;}auto roots=f2f(b4);
auto am=sturm_sequence(b4);bool ah=true;bool bj=false;for(auto d8:roots){d8=f2e(b4,am,d8,GS_OPTIMIZATION_ROOT_REFINE_STEPS);Arr<Iv,MAX_V>ee{};ee[0]=Iv(d8.left.to_real(),d8.right.to_real());bool infeasible_certified=false;bool b3=true;
for(const auto&a0:geq){Iv value=evaluate_interval<MAX_V>(a0,ee,1);if(value.upper<0){infeasible_certified=true;break;}if(value.lower<0)b3=false;}if(!infeasible_certified)for(const auto&a0:gtr){Iv value=evaluate_interval<MAX_V>(a0,ee,1);
if(value.upper<=0){infeasible_certified=true;break;}if(value.lower<=0)b3=false;}if(infeasible_certified)continue;Values a7{};a7[0]=d8.midpoint();auto eu=lift(a7);bool fw=verify_numeric(low,eu,ctx.nv);if(!b3&&!fw){ah=false;
continue;}Iv goal=evaluate_interval<MAX_V>(a9,ee,1);dc.push_back({a9.evaluate(a7,1),goal,b3});bj=bj||b3;if(!b3)ah=false;}if(dc.empty()){out.status=ah?noSol:unsure;out.feasibility_certified=ah;return out;}
Real bm=dc.front().value;Real eh=dc.front().objective.lower;Real dz=dc.front().objective.upper;for(const auto&a3:dc){if((a6&&a3.value<bm)||(!a6&&a3.value>bm))bm=a3.value;if(a6){eh=min(eh,a3.objective.lower);
dz=min(dz,a3.objective.upper);}else{eh=max(eh,a3.objective.lower);dz=max(dz,a3.objective.upper);}}out.status=verified;out.value=bm;out.lower_bound=min(eh,dz);out.upper_bound=max(eh,dz);
out.error_bound=max(fabs(out.value-out.lower_bound),fabs(out.upper_bound-out.value));out.candidate_count=uint16_t(dc.size());out.local_dimension=0;out.feasibility_certified=bj;out.optimality_certified=ah&&bj;out.attained=true;
return out;}Vec<RootInterval>au;auto append_roots=[&](const Poly&poly){Up p({poly.constant,poly.linear[0],poly.q(0,0)});p.trim();if(p.degree()<=0)return;
// Exact, representable endpoints need no bisection.
try{
	auto z=f3o(p);
	if(z&&z->size()<=GS_MAX_ROOT_INTERVALS&&std::all_of(z->begin(),z->end(),[](const Rat&v){
		auto b=real_bounds(v);return b.lower==b.upper;
	})){
		for(auto&v:*z)au.push_back({v,v,v.to_real()});
		return;
	}
}catch(const IntegerOverflow&){}
auto roots=f2f(p);auto ju=sturm_sequence(p);
for(auto d8:roots)au.push_back(f2e(p,ju,d8,GS_OPTIMIZATION_BOUNDARY_REFINE_STEPS));};for(const auto&a0:geq)append_roots(a0);for(const auto&a0:gtr)append_roots(a0);
std::sort(au.begin(),au.end(),[](const RootInterval&a,const RootInterval&b){return a.midpoint()<b.midpoint();});Vec<RootInterval>cn;
for(const auto&c6:au){if(cn.empty()||fabs(cn.back().midpoint()-c6.midpoint())>GS_NUMERIC_CLUSTER_TOL*(1+fabs(c6.midpoint())))cn.push_back(c6);}au=std::move(cn);auto exact_feasible=[&](const Rat&z){ExactRow value{};value[0]=z;
for(const auto&a0:geq)if(a0.evaluate_exact(value,1).sign()<0)return false;for(const auto&a0:gtr)if(a0.evaluate_exact(value,1).sign()<=0)return false;return true;};Vec<Real>ik;bool cm=false;auto add_real=[&](Real z){Values a7{};a7[0]=z;
auto eu=lift(a7);if(!verify_numeric(low,eu,ctx.nv))return;for(Real b5:ik)if(fabs(b5-z)<=GS_NUMERIC_CLUSTER_TOL*(1+fabs(b5)+fabs(z)))return;ik.push_back(z);};for(const auto&c6:au)add_real(c6.midpoint());Rat qa=a9.q(0,0),qb=a9.linear[0];
Opt<Rat>f5;if(!qa.is_zero())f5=(-qb)/(qa*Rat(2));int jb=int(au.size())+1;Vec<bool>feasible_cells(jb,false);for(int g7=0;g7<jb;++g7){Rat gw;bool dm=g7==0;bool d3=g7==int(au.size());if(dm&&d3)gw=Rat(0);
else if(dm)gw=au.front().left-Rat(1);else if(d3)gw=au.back().right+Rat(1);else gw=(au[g7-1].right+au[g7].left)/Rat(2);if(!exact_feasible(gw))continue;feasible_cells[g7]=true;cm=true;add_real(gw.to_real());
if(f5){bool hz=(dm||au[g7-1].right<*f5)&&(d3||*f5<au[g7].left);if(hz&&exact_feasible(*f5))add_real(f5->to_real());}bool aw=false;int leading=qa.sign(),linear=qb.sign();if(d3){if(a6)aw=(leading<0)||(leading==0&&linear<0);
else aw=(leading>0)||(leading==0&&linear>0);}if(dm){if(a6)aw=aw||(leading<0)||(leading==0&&linear>0);else aw=aw||(leading>0)||(leading==0&&linear<0);}if(aw){out.status=St::Unbounded;out.feasibility_certified=true;out.local_dimension=1;
return out;}}
struct OneDimensionalOptimumCandidate{Real value{0};Iv range{};bool attained{false};};Vec<OneDimensionalOptimumCandidate>aj;for(Real point:ik){Arr<Iv,MAX_V>br{};br[0]=Iv(point);Iv range=evaluate_interval<MAX_V>(a9,br,1);
aj.push_back({range.midpoint(),range,true});}
auto boundary=[&](const RootInterval&b){
	Arr<Iv,MAX_V>box{};
	box[0]=Iv(b.left.to_real(),b.right.to_real());
	Iv v=evaluate_interval<MAX_V>(a9,box,1);
	aj.push_back({v.midpoint(),v,false});
};
for(int i=0;i<jb;++i)if(feasible_cells[i]){
	if(i)boundary(au[i-1]);
	if(i+1<jb)boundary(au[i]);
}
if(aj.empty()){out.status=unsure;out.feasibility_certified=false;return out;}Real bm=aj.front().value;Real e1=aj.front().range.lower;Real e0=aj.front().range.upper;
for(const auto&a3:aj){if(a6){bm=min(bm,a3.value);e1=min(e1,a3.range.lower);e0=min(e0,a3.range.upper);}else{bm=max(bm,a3.value);e1=max(e1,a3.range.lower);e0=max(e0,a3.range.upper);}}bool attained=false;
Real ho=GS_INTERVAL_OPT_ABS_GAP+GS_INTERVAL_OPT_REL_GAP*max<Real>(1,fabs(bm));for(const auto&a3:aj)if(a3.attained){if(fabs(a3.value-bm)<=ho){attained=true;break;}}out.status=attained?verified:St::OptimumNotAttained;out.value=bm;
out.lower_bound=min(e1,e0);out.upper_bound=max(e1,e0);out.error_bound=max(fabs(out.value-out.lower_bound),fabs(out.upper_bound-out.value));out.candidate_count=uint16_t(aj.size());out.local_dimension=1;
out.feasibility_certified=cm;out.optimality_certified=cm;out.attained=attained;return out;}catch(const IntegerOverflow&){OptRes r;r.status=risk;return r;}}
Answer f3d(const Lowered&low,int nvar,Opt<Poly>dd,Vec<Values>*d7=nullptr,Vec<ExactRow>*exact=nullptr,Vec<Real>*projected=nullptr)const{
if(!nvar){bool ok=constants_ok(low,0);auto r=reply(ok?exactQ:noSol,ok&&dd?dd->constant.to_real():0);r.feasibility_certified=r.solution_set_complete=true;if(ok){r.solution_count=1;r.local_dimension=0;
if(d7)d7->emplace_back();}return r;}
System sys;
if(!sys.split(low,nvar))return no_solution();
auto&nonlinear=sys.nonlinear;
#if GS_ENABLE_QUADRATIC_CANCELLATION
// Two circle equations share their quadratic terms. Subtract before substitution.
if(nonlinear.size()==2&&nonlinear[0].quadratic==nonlinear[1].quadratic)try{
	const auto&a=nonlinear[0];
	const auto&b=nonlinear[1];
	Vec<Rat>row(nvar+1);
	for(int i=0;i<nvar;++i)row[i]=a.linear[i]-b.linear[i];
	row[nvar]=b.constant-a.constant;
	sys.mtx.push_back(std::move(row));
	nonlinear.pop_back();
}catch(const IntegerOverflow&){/* Leave both equations intact. */}
#endif
auto aq=f28<MAX_V>(std::move(sys.mtx),nonlinear,nvar);if(aq.inconsistent){return no_solution();}auto&sol=aq.solution;auto&ae=aq.nonlinear;
if(!sol.free_count){
	const auto&x=sol.constant;
	if(!verify_exact(low,x,nvar))return no_solution();
	auto r=reply(exactQ,dd?dd->evaluate_exact(x,nvar).to_real():0);
	if(exact)exact->push_back(x);
	if(projected)projected->push_back(r.value);
	else if(d7){
		d7->emplace_back();
		for(int i=0;i<nvar;++i)d7->back()[i]=x[i].to_real();
	}
	r.feasibility_certified=r.solution_set_complete=true;
	r.solution_count=1;r.local_dimension=0;
	return r;
}
// Every solution must be a root of the first remaining quadratic. When it splits
// over the rationals, check each assignment against ALL original constraints.
if(sol.free_count==1&&!ae.empty()&&!ae.front().q(0,0).is_zero())try{
	const auto&p=ae.front();
	auto roots=f3o(Up({p.constant,p.linear[0],p.q(0,0)}));
	if(roots&&roots->size()<=GS_MAX_ROOT_INTERVALS){
		Vec<Values>points;
		Vec<ExactRow>assignments;
		Vec<Rat>values;
		auto r=reply(noSol);
		for(const auto&t:*roots){
			ExactRow x{};
			for(int i=0;i<nvar;++i)x[i]=sol.constant[i]+sol.coefficient[i][0]*t;
			if(!verify_exact(low,x,nvar))continue;
			if(dd){
				Rat v=dd->evaluate_exact(x,nvar);
				if(std::find(values.begin(),values.end(),v)==values.end())values.push_back(std::move(v));
			}
			if(d7&&!projected){
				Values y{};
				for(int i=0;i<nvar;++i){
					y[i]=x[i].to_real();
					if(!std::isfinite(y[i]))return reply(unsure);
				}
				points.push_back(y);
			}
			if(exact)assignments.push_back(std::move(x));
			++r.solution_count;
		}
		Vec<Real>converted;
		for(const auto&v:values){
			Real y=v.to_real();
			Iv b=real_bounds(v);
			if(!std::isfinite(b.lower)||!std::isfinite(b.upper))return reply(unsure);
			converted.push_back(y);
			r.error_bound=max({r.error_bound,y-b.lower,b.upper-y});
		}
		if(r.solution_count){
			r.local_dimension=0;
			r.status=verified;
			if(dd){
				r.value=converted.front();
				r.status=values.size()>1?multi:
					r.solution_count>1?sameVal:exactQ;
			}
		}
		if(projected){
			if(converted.size()==2&&converted[0]==converted[1])
				return reply(unsure);
			std::sort(converted.begin(),converted.end());
			*projected=std::move(converted);
		}
		if(d7)*d7=std::move(points);
		if(exact)*exact=std::move(assignments);
		r.feasibility_certified=r.solution_set_complete=true;
		return r;
	}
}catch(const IntegerOverflow&){/* Retry with the general elimination and Sturm path. */}
Vec<Poly>c8,c7;for(auto p:sys.ge)c8.push_back(f27(*p,sol));
for(auto p:sys.gt)c7.push_back(f27(*p,sol));Opt<Poly>a9;if(dd)a9=f27(*dd,sol);if(ae.empty()){bool lpok=true;for(const auto&p:c8)lpok=lpok&&p.is_linear(sol.free_count);for(const auto&p:c7)lpok=lpok&&p.is_linear(sol.free_count);
lpok=lpok&&(!dd||a9->is_linear(sol.free_count));if(lpok){auto maplp=[&](const ExactRow&a7){Values eu{};for(int i=0;i<nvar;++i){eu[i]=sol.constant[i].to_real();
for(int k=0;k<sol.free_count;++k)eu[i]+=sol.coefficient[i][k].to_real()*a7[k].to_real();}return eu;};if(!dd){auto lp=f4r<MAX_V>(c8,c7,nullopt,sol.free_count,true);if(lp.applicable){if(!lp.feasible){return no_solution();}if(d7)d7->push_back(maplp(lp.point));auto r=reply(exactQ,0);r.feasibility_certified=true;r.solution_count=1;r.local_dimension=int16_t(sol.free_count);
r.solution_set_complete=sol.free_count==0;return r;}}else{auto lo=f4r<MAX_V>(c8,c7,a9,sol.free_count,true),hi=f4r<MAX_V>(c8,c7,a9,sol.free_count,false);
if(lo.applicable&&hi.applicable){if(!lo.feasible||!hi.feasible){return no_solution();}auto addp=[&](const Elp<MAX_V>&lp){if(!d7)return;auto x=maplp(lp.point);
for(const auto&y:*d7){bool same=true;for(int i=0;i<nvar;++i)if(fabs(x[i]-y[i])>GS_NUMERIC_CLUSTER_TOL*(1+fabs(x[i])+fabs(y[i]))){same=false;break;}if(same)return;}d7->push_back(x);};addp(lo);addp(hi);
if(lo.unbounded||hi.unbounded||lo.value!=hi.value){auto r=reply(multi);r.feasibility_certified=true;r.solution_count=lo.value==hi.value?1:2;r.local_dimension=int16_t(sol.free_count);return r;}
auto r=reply(exactQ,lo.value.to_real());r.feasibility_certified=true;r.solution_count=1;r.local_dimension=int16_t(sol.free_count);return r;}}}}
auto ao=f29<MAX_V>(sol,low.has_lower,low.has_upper,low.lower_bound,low.upper_bound,ae,c8,c7);if(ao.infeasible){return no_solution();
}[[maybe_unused]]auto freeBox=[&](Arr<Iv,MAX_V>&box){if(sol.free_count<=0||sol.free_count>GS_INTERVAL_BRANCH_MAX_VARIABLES||!ao.complete)return false;for(int k=0;k<sol.free_count;++k){Real lower=ao.lower[k].to_real();
Real upper=ao.upper[k].to_real();if(upper<lower)return false;box[k]=Iv(lower,upper);}return true;};auto proveEmpty=[&](){
#if !GS_ENABLE_INTERVAL_BRANCH
return false;
#else
Arr<Iv,MAX_V>box{};if(!freeBox(box))return false;return f1c<MAX_V>(ae,c8,c7,box,sol.free_count);
#endif
};
bool b8=true;for(const auto&p:c8)if(!p.is_constant(sol.free_count))b8=false;else if(p.constant.sign()<0)return reply(noSol);
for(const auto&p:c7)if(!p.is_constant(sol.free_count))b8=false;else if(p.constant.sign()<=0)return reply(noSol);if(ae.empty()){if(dd&&a9->is_constant(sol.free_count)){auto r=reply(exactQ,a9->constant.to_real());
r.feasibility_certified=b8;r.local_dimension=int16_t(sol.free_count);return r;}if(!dd&&b8){auto r=reply(exactQ,0);r.feasibility_certified=true;r.local_dimension=int16_t(sol.free_count);return r;}
if(proveEmpty()){auto r=reply(noSol);r.feasibility_certified=true;return r;}auto r=reply(freeVal);r.local_dimension=int16_t(sol.free_count);return r;}
auto lift=[&](const Values&a7){Values eu{};for(int i=0;i<nvar;++i){eu[i]=sol.constant[i].to_real();for(int k=0;k<sol.free_count;++k)eu[i]+=sol.coefficient[i][k].to_real()*a7[k];}return eu;};
auto addUnique=[&](Vec<Values>&values,const Values&a3,int im){for(const auto&b5:values){bool gl=true;for(int i=0;i<im;++i){Real ac=1+fabs(b5[i])+fabs(a3[i]);if(fabs(b5[i]-a3[i])>GS_NUMERIC_CLUSTER_TOL*ac){gl=false;break;}}
if(gl)return;}values.push_back(a3);};auto finish=[&](const Vec<Values>&a2,bool cl,int local_dimension=0,bool complete=false){if(a2.empty())return reply(unsure);if(d7)*d7=a2;
if(!dd){auto r=reply(verified,0);r.feasibility_certified=cl;r.solution_count=uint16_t(a2.size());r.local_dimension=int16_t(local_dimension);r.solution_set_complete=complete;return r;}Vec<Real>values;
for(const auto&x:a2)values.push_back(dd->evaluate(x,nvar));Real dg=values.front();bool gl=true;for(Real value:values){Real ac=1+fabs(value)+fabs(dg);if(fabs(value-dg)>GS_NUMERIC_CLUSTER_TOL*ac){gl=false;break;}}St status;
if(!gl)status=multi;else status=a2.size()==1?verified:sameVal;auto r=reply(status,dg);r.feasibility_certified=cl;r.solution_count=uint16_t(a2.size());
r.local_dimension=int16_t(local_dimension);r.solution_set_complete=complete;return r;};auto enumerateBox=[&]()->Opt<Answer>{
#if !GS_ENABLE_INTERVAL_BRANCH
return nullopt;
#else
if(sol.free_count<2||sol.free_count>GS_INTERVAL_BRANCH_MAX_VARIABLES)return nullopt;Arr<Iv,MAX_V>e7{};if(!freeBox(e7))return nullopt;auto g4=f1a<MAX_V>(ae,c8,c7,e7,sol.free_count);if(!g4.complete)return nullopt;
if(g4.root_boxes.empty()){return no_solution();}Vec<Values>a2;for(const auto&j3:g4.root_boxes){Values a7{};
for(int k=0;k<sol.free_count;++k)a7[k]=j3[k].midpoint();
#if GS_ENABLE_LEVENBERG_MARQUARDT
Real residual=0;(void)f1f<MAX_V>(ae,c8,c7,a7,sol.free_count,&residual);
#endif
auto eu=lift(a7);addUnique(a2,eu,nvar);}return finish(a2,true,0,true);
#endif
};if(sol.free_count>=2){if(auto res=enumerateBox())return*res;}if(sol.free_count==1){Up b4;for(const auto&p:ae){Up current({p.constant,p.linear[0],p.q(0,0)});current.trim();if(current.is_zero())continue;
b4=b4.is_zero()?poly_monic(current):poly_gcd(b4,current);}if(b4.is_zero())return reply(freeVal);if(b4.degree()==0)return reply(noSol);
auto fa=f2f(b4);if(fa.empty())return reply(noSol);auto am=sturm_sequence(b4);Vec<Values>a2;Vec<RootInterval>accepted_intervals;bool av=false;bool ah=true;for(auto ba:fa){ba=f2e(b4,am,ba,28);
auto classification=f30<MAX_V>(c8,c7,ba);if(classification==T9::Infeasible)continue;Values a7{};a7[0]=ba.midpoint();auto eu=lift(a7);if(classification==T9::Unknown){ah=false;if(!verify_numeric(low,eu,nvar))continue;}
av=av||classification==T9::Feasible;size_t before=a2.size();addUnique(a2,eu,nvar);if(a2.size()!=before)accepted_intervals.push_back(ba);}if(a2.empty()){if(ah){return no_solution();}
return reply(unsure);}auto res=finish(a2,av,0,ah);if(ah&&dd&&a9){Real error=0;for(const auto&interval:accepted_intervals){Arr<Iv,MAX_V>box{};box[0]=Iv(interval.left.to_real(),interval.right.to_real());
auto range=evaluate_interval<MAX_V>(*a9,box,1);Real midpoint=a9->evaluate(Values{interval.midpoint()},1);error=max(error,max(fabs(midpoint-range.lower),fabs(range.upper-midpoint)));}res.error_bound=error;
if(res.status==verified&&a2.size()==1)res.status=St::CertifiedAlgebraic;}return res;}if(sol.free_count==2){int first=-1,second=-1;int cs=0,db=1;Up ds;for(int i=0;i<int(ae.size())&&ds.is_zero();++i){for(int j=i+1;
j<int(ae.size())&&ds.is_zero();++j){Up a3=f39(ae[i],ae[j],0,1);a3.trim();if(!a3.is_zero()){first=i;second=j;cs=0;db=1;ds=std::move(a3);break;}a3=f39(ae[i],ae[j],1,0);a3.trim();if(!a3.is_zero()){first=i;second=j;cs=1;db=0;
ds=std::move(a3);break;}}}if(ds.is_zero()){if(proveEmpty()){auto r=reply(noSol);r.feasibility_certified=true;return r;}
return reply(St::Unsupported);}if(ds.degree()==0)return reply(noSol);auto fa=f2f(ds);if(fa.empty())return reply(noSol);auto elimRoots=[&](const Poly&p,Real bh){Vec<Real>roots;Real a=p.q(db,db).to_real();
Real b=p.linear[db].to_real()+p.q(cs,db).to_real()*bh;Real c=p.constant.to_real()+p.linear[cs].to_real()*bh+p.q(cs,cs).to_real()*bh*bh;Real ac=1+fabs(a)+fabs(b)+fabs(c);if(fabs(a)<=1e-18L*ac){if(fabs(b)>1e-18L*ac)roots.push_back(-c/b);
return roots;}Real bg=b*b-4*a*c;Real j9=1+b*b+fabs(4*a*c);if(bg<-1e-17L*j9)return roots;if(fabs(bg)<=1e-17L*j9){roots.push_back(-b/(2*a));}else{Real d8=std::sqrt(max<Real>(0,bg));Real q=-0.5L*(b+(b>=0?d8:-d8));
if(q==0){roots.push_back((-b-d8)/(2*a));roots.push_back((-b+d8)/(2*a));}else{roots.push_back(q/a);roots.push_back(c/q);}}return roots;};auto refine_pair=[&](Values z){const auto&f=ae[first];const auto&g=ae[second];for(int an=0;an<20;
++an){Real fv=f.evaluate(z,2),gv=g.evaluate(z,2);Real fx=f.linear[0].to_real()+2*f.q(0,0).to_real()*z[0]+f.q(0,1).to_real()*z[1];Real fy=f.linear[1].to_real()+f.q(0,1).to_real()*z[0]+2*f.q(1,1).to_real()*z[1];
Real gx=g.linear[0].to_real()+2*g.q(0,0).to_real()*z[0]+g.q(0,1).to_real()*z[1];Real gy=g.linear[1].to_real()+g.q(0,1).to_real()*z[0]+2*g.q(1,1).to_real()*z[1];Real b6=fx*gy-fy*gx;Real ac=1+fabs(fx*gy)+fabs(fy*gx);if(fabs(b6)<=1e-20L*ac)break;
Real dx=(-fv*gy+fy*gv)/b6;Real dy=(-fx*gv+fv*gx)/b6;z[0]+=dx;z[1]+=dy;if(max(fabs(dx),fabs(dy))<=1e-18L*(1+fabs(z[0])+fabs(z[1])))break;}return z;};Vec<Values>a2;bool av=false;int ab=0;for(const auto&ba:fa){Real bh=ba.midpoint();
Vec<Real>fs=elimRoots(ae[first],bh);auto hx=elimRoots(ae[second],bh);for(Real value:hx){bool ce=false;for(Real current:fs)if(fabs(current-value)<=1e-12L*(1+fabs(current)+fabs(value)))ce=true;if(!ce)fs.push_back(value);}
for(Real ey:fs){Values a7{};a7[cs]=bh;a7[db]=ey;a7=refine_pair(a7);auto eu=lift(a7);if(!verify_numeric(low,eu,nvar))continue;bool exact_candidate=false;auto rx=rational_reconstruct(a7[0]),ry=rational_reconstruct(a7[1]);
if(rx&&ry){ExactRow exact{};for(int i=0;i<nvar;++i){exact[i]=sol.constant[i]+sol.coefficient[i][0]*(*rx)+sol.coefficient[i][1]*(*ry);}exact_candidate=verify_exact(low,exact,nvar);}int rank=f14<MAX_V>(ae,a7,2);(void)rank;ab=0;
av=av||exact_candidate||f18<MAX_V>(ae,c8,c7,a7,2);addUnique(a2,eu,nvar);}}if(a2.empty())return reply(unsure);return finish(a2,av,ab);}
#if GS_ENABLE_LEVENBERG_MARQUARDT
if(sol.free_count<=GS_LM_MAX_FREE_VARIABLES){Vec<Values>a2;bool av=false;int ab=0;auto e9=f20(ae,sol.free_count);for(auto a7:e9){Real residual=0;if(!f1f<MAX_V>(ae,c8,c7,a7,sol.free_count,&residual))continue;auto eu=lift(a7);
if(!verify_numeric(low,eu,nvar))continue;int rank=f14<MAX_V>(ae,a7,sol.free_count);ab=max(ab,sol.free_count-rank);av=av||f18<MAX_V>(ae,c8,c7,a7,sol.free_count);addUnique(a2,eu,nvar);}if(!a2.empty()){auto res=finish(a2,av,ab);
if(dd&&ab>0&&res.status!=multi){res.status=freeVal;res.feasibility_certified=av;}return res;}if(proveEmpty()){auto r=reply(noSol);r.feasibility_certified=true;return r;}
return reply(unsure);}
#endif
if(proveEmpty()){auto r=reply(noSol);r.feasibility_certified=true;return r;}
return reply(St::Unsupported);}
bool verify_exact(const Lowered&low,const ExactRow&x,int nvar)const{for(const auto&p:low.eqs)if(!p.evaluate_exact(x,nvar).is_zero())return false;for(const auto&p:low.geq)if(p.evaluate_exact(x,nvar).sign()<0)return false;
for(const auto&p:low.gtr)if(p.evaluate_exact(x,nvar).sign()<=0)return false;return true;}
bool verify_numeric(const Lowered&low,const Values&x,int nvar)const{auto okay_eq=[&](const Poly&p){Real v=p.evaluate(x,nvar),ac=1;for(int i=0;i<nvar;++i)ac+=fabs(p.linear[i].to_real()*x[i]);for(int i=0;i<nvar;++i)for(int j=i;
j<nvar;++j)ac+=fabs(p.q(i,j).to_real()*x[i]*x[j]);return fabs(v)<=1e-12L*ac;};for(const auto&p:low.eqs)if(!okay_eq(p))return false;for(const auto&p:low.geq){Real v=p.evaluate(x,nvar);if(v<-1e-12L*(1+fabs(v)))return false;}
for(const auto&p:low.gtr){Real v=p.evaluate(x,nvar);if(v<=1e-12L)return false;}return true;}};
inline const char*status_name(St s){switch(s){case St::ExactRational:return "ExactRational";case St::DerivedValue:return "DerivedValue";case St::VerifiedNumeric:return "VerifiedNumeric";
case St::MultipleSolutionsSameValue:return "MultipleSolutionsSameValue";case St::MultipleValues:return "MultipleValues";case St::Underdetermined:return "Underdetermined";case St::FrameDependent:return "FrameDependent";
case St::Infeasible:return "Infeasible";case St::BranchLimit:return "BranchLimit";case St::NumericallyUncertain:return "NumericallyUncertain";case St::OverflowRisk:return "OverflowRisk";case St::Unsupported:return "Unsupported";
case St::Unbounded:return "Unbounded";case St::OptimumNotAttained:return "OptimumNotAttained";case St::CertifiedAlgebraic:return "CertifiedAlgebraic";}return "Unknown";}
/* Public competitive-geometry algorithms. */
struct SegmentR{PtR a{},b{};};
struct CircleR{PtR center{};Real radius{0};};
struct AxisAlignedSegmentI{PtI a{},b{};};
enum class PointLocation:uint8_t{Outside,Boundary,Inside};using Loc=PointLocation;

enum class CircleRelation:uint8_t{Separate,ExternallyTangent,Intersect,InternallyTangent,Contained,Coincident};
inline Real length(const PtR&v){return std::sqrt(max<Real>(0,norm2(v)));}
inline Real distance(const PtR&a,const PtR&b){return length(a-b);}
inline PtR rotate(const PtR&p,Real angle){Real c=std::cos(angle),s=std::sin(angle);return{p.x*c-p.y*s,p.x*s+p.y*c};}
inline PtR rotate_around(const PtR&p,const PtR&center,Real angle){return center+rotate(p-center,angle);}
inline Real angle_between(const PtR&a,const PtR&b){return std::atan2(fabs(cross(a,b)),dot(a,b));}
inline PtR projection(const PtR&p,const PtR&a,const PtR&b){PtR d=b-a;Real z=norm2(d);if(z==0)return a;return a+d*(dot(p-a,d)/z);}
inline PtR reflection(const PtR&p,const PtR&a,const PtR&b){PtR q=projection(p,a,b);return q*Real(2)-p;}
inline int ccw_classify(const PtR&a,const PtR&b,const PtR&p,Real eps=1e-12L){PtR u=b-a,v=p-a;Real c=cross(u,v),sc=1+length(u)*length(v);if(c>eps*sc)return 1;if(c<-eps*sc)return-1;Real d=dot(u,v);if(d<-eps*sc)return 2;
if(norm2(u)+eps*sc<norm2(v))return-2;return 0;}
inline bool lines_parallel(const PtR&a,const PtR&b,const PtR&c,const PtR&d,Real eps=1e-12L){PtR u=b-a,v=d-c;return fabs(cross(u,v))<=eps*(1+length(u)*length(v));}
inline bool lines_orthogonal(const PtR&a,const PtR&b,const PtR&c,const PtR&d,Real eps=1e-12L){PtR u=b-a,v=d-c;return fabs(dot(u,v))<=eps*(1+length(u)*length(v));}
inline Real point_line_distance(const PtR&p,const PtR&a,const PtR&b){PtR d=b-a;Real z=length(d);return z==0?distance(p,a):fabs(cross(d,p-a))/z;}
inline Real point_segment_distance(const PtR&p,const PtR&a,const PtR&b){PtR d=b-a;Real z=norm2(d);if(z==0)return distance(p,a);Real t=dot(p-a,d)/z;if(t<=0)return distance(p,a);if(t>=1)return distance(p,b);return distance(p,a+d*t);}
inline bool segments_intersect(const PtR&a,const PtR&b,const PtR&c,const PtR&d,Real eps=1e-12L){auto s=[&](Real x){Real q=eps*(1+fabs(x));return x>q?1:x<-q?-1:0;};Real c1=cross(b-a,c-a),c2=cross(b-a,d-a),c3=cross(d-c,a-c),c4=cross(d-c,b-c);
int a1=s(c1),a2=s(c2),a3=s(c3),a4=s(c4);auto on=[&](const PtR&p,const PtR&x,const PtR&y){return fabs(cross(y-x,p-x))<=eps*(1+length(y-x)*length(p-x))&&dot(p-x,p-y)<=eps*(1+norm2(y-x));};if(!a1&&on(c,a,b))return true;
if(!a2&&on(d,a,b))return true;if(!a3&&on(a,c,d))return true;if(!a4&&on(b,c,d))return true;return a1*a2<0&&a3*a4<0;}
inline Real segment_distance(const PtR&a,const PtR&b,const PtR&c,const PtR&d){if(segments_intersect(a,b,c,d))return 0;
return min(min(point_segment_distance(a,c,d),point_segment_distance(b,c,d)),min(point_segment_distance(c,a,b),point_segment_distance(d,a,b)));}
inline IntersectionResult<PtR> segment_segment_intersection(const PtR&a,const PtR&b,const PtR&c,const PtR&d,Real eps=1e-12L){auto r=line_line_intersection(a,b,c,d,eps);
if(r.kind==Ik::One){if(point_segment_distance(r.first,a,b)<=eps&&point_segment_distance(r.first,c,d)<=eps)return r;return{Ik::None,{},{}};}if(r.kind==Ik::Infinite&&segments_intersect(a,b,c,d,eps))return r;
return r.kind==Ik::Degenerate?r:IntersectionResult<PtR>{Ik::None,{},{}};}
namespace detail{inline PtR anchor(const Vec<PtR>&p){
  // Avoid anchoring a short edge at a distant outlier.
  auto o=&p[0];Real d=fabs(o->x)+fabs(o->y);
  if(d)for(auto&q:p){Real t=fabs(q.x)+fabs(q.y);if(t<d){d=t;o=&q;}}
  return *o;
}}
inline Real polygon_area2(const Vec<PtR>&p){
  if(p.size()<3)return 0;
  Real s=0;auto o=detail::anchor(p),u=p.back()-o;
  for(auto&q:p){auto v=q-o;s+=cross(u,v);u=v;}
  return s;
}
inline Real polygon_area(const Vec<PtR>&p){return fabs(polygon_area2(p))/2;}
inline bool is_convex_polygon(const Vec<PtR>&p,Real eps=1e-12L){if(p.size()<3)return false;int sg=0;for(size_t i=0;i<p.size();++i){Real c=cross(p[(i+1)%p.size()]-p[i],p[(i+2)%p.size()]-p[(i+1)%p.size()]);if(fabs(c)<=eps)continue;int q=c>0?1:-1;
if(sg&&sg!=q)return false;sg=q;}return sg!=0;}
inline Loc point_in_polygon(const Vec<PtR>&p,const PtR&q,Real eps=1e-12L){
  if(p.empty())return Loc::Outside;
  bool in=false;auto a=p.back()-q;
  for(auto&v:p){
	auto b=v-q;
	if(dot(a,b)<=eps&&fabs(cross(a,b))<=eps*(1+length(a)*length(b)))return Loc::Boundary;
	if(a.y<=eps?b.y>eps&&cross(a,b)>eps:b.y<=eps&&cross(b,a)>eps)in=!in;
	a=b;
  }
  return in?Loc::Inside:Loc::Outside;
}
inline Loc point_in_convex_polygon(const Vec<PtR>&p,const PtR&q,Real eps=1e-12L){
  size_t n=p.size();
  if(n<3)return point_in_polygon(p,q,eps);
  auto o=p[0],d=q-o;
  size_t l=1,r=n-1;
  Real turn=cross(p[l]-o,p[r]-o);
  if(!turn){
	auto same=[&](PtR a){return a.x==o.x&&a.y==o.y;};
	while(l<r&&same(p[l]))++l;
	while(l<r&&same(p[r]))--r;
	turn=cross(p[l]-o,p[r]-o);
	if(!turn)return point_in_polygon(p,q,eps);
  }
  bool cw=turn<0;if(cw)d=o-q;
  auto side=[&](size_t i){return cross(p[i]-o,d);};
  Real a=side(l),b=side(r);
  if(a<-eps||b>eps)return Loc::Outside;
  if(a<=eps||b>=-eps){
	if((a<=eps&&point_segment_distance(q,o,p[l])<=eps)||
	   (b>=-eps&&point_segment_distance(q,o,p[r])<=eps))return Loc::Boundary;
	return point_in_polygon(p,q,eps);
  }
  while(r-l>1){
	size_t m=(l+r)/2;
	auto w=p[m]-o;if(w.x*d.y>=w.y*d.x)l=m;else r=m;
  }
  Real c=cross(p[r]-p[l],q-p[l]);if(cw)c=-c;
  return c<-eps?Loc::Outside:c>eps?Loc::Inside:Loc::Boundary;
}
namespace detail{
inline constexpr auto lex=[](auto&a,auto&b){return a.x<b.x||(a.x==b.x&&a.y<b.y);};
inline int cycle(const Vec<PtI>&p,bool strict){
  size_t n=p.size();
  if(n<3)return 0;
  auto b=p.back();
  while(--n&&p[n-1].x==b.x&&p[n-1].y==b.y){}
  if(!n)return 0;
  auto a=p[n-1];
  int s=0,k=0;
  for(auto c:p){
	if(b.x==c.x&&b.y==c.y){if(strict)return 0;continue;}
	// A convex boundary has exactly two lexicographic direction changes.
	if(lex(a,b)!=lex(b,c)&&++k>2)return 0;
	int z=orient(a,b,c);
	if(!z){if(strict||!on_segment(b,a,c))return 0;}
	else if(s&&s!=z)return 0;else s=z;
	a=b;b=c;
  }
  return s;
}
template<class P>Vec<P>hull(Vec<P>p,bool keep,Real e,Vec<size_t>*ids=nullptr){
  constexpr bool exact=std::is_base_of_v<PtI,P>;
  if constexpr(std::is_same_v<P,PtI>)if(p.size()>=32)if(int s=cycle(p,true)){
	if(s<0)std::reverse(p.begin(),p.end());
	std::rotate(p.begin(),std::min_element(p.begin(),p.end(),lex),p.end());
	return p;
  }
  bool sorted=std::is_sorted(p.begin(),p.end(),lex);
  if(!sorted)std::sort(p.begin(),p.end(),lex);
  if constexpr(exact&&!std::is_same_v<P,PtI>)if(ids){
	ids->resize(p.size());
	for(size_t i=0;i<p.size();++i){(*ids)[i]=p[i].i;p[i].i=i;}
  }
  p.erase(std::unique(p.begin(),p.end(),[&](P a,P b){
	if constexpr(exact)return a.x==b.x&&a.y==b.y;
	else return fabs(a.x-b.x)<=e&&fabs(a.y-b.y)<=e;
  }),p.end());
  if(p.size()<2)return p;
  if(keep&&std::all_of(p.begin()+1,p.end()-1,[&](P q){
	if constexpr(exact)return !orient(p[0],p.back(),q);
	else{P d=p.back()-p[0],v=q-p[0];return !(fabs(cross(d,v))>e*(1+length(d)*length(v)));}
  }))return p;
  Vec<P>h;
  if(sorted)h.reserve(p.size()+1);
  auto bad=[&](P a,P b,P c){
	if constexpr(exact){int z=orient(a,b,c);return keep?z<0:z<=0;}
	else{Real z=cross(b-a,c-b);return keep?z<-e:z<=e;}
  };
  auto add=[&](P q,size_t t){
	while(h.size()>=t&&bad(h[h.size()-2],h.back(),q))h.pop_back();
	h.push_back(q);
  };
  for(auto q:p)add(q,2);
  size_t t=h.size()+1;
  for(size_t i=p.size()-1;i>0;--i)add(p[i-1],t);
  h.pop_back();return h;
}
}
inline Vec<PtI>convex_hull(Vec<PtI>p,bool keep=true){return detail::hull(std::move(p),keep,0);}
inline Vec<PtR>convex_hull(Vec<PtR>p,bool keep=false,Real e=1e-12L){return detail::hull(std::move(p),keep,e);}
inline void rotate_polygon_start_lowest(Vec<PtI>&p){if(p.empty())return;auto it=std::min_element(p.begin(),p.end(),[](auto&a,auto&b){return a.y<b.y||(a.y==b.y&&a.x<b.x);});std::rotate(p.begin(),it,p.end());}
namespace detail{
template<class P,class F>auto diameter2(const Vec<P>&p,F dist){
  size_t n=p.size(),k=1;
  decltype(dist(P{},P{})) best{};
  if(n<2)return best;
  auto o=p[0];
  while(k<n&&o.x==p[k].x&&o.y==p[k].y)++k;
  int s=0;
  for(size_t i=k+1;!s&&i<n;++i){
	auto z=edge_cross(o,p[k],o,p[i]);
	s=(z>0)-(z<0);
  }
  if(!s){
	auto [a,b]=std::minmax_element(p.begin(),p.end(),lex);
	return dist(*a,*b);
  }
  // The opposite support advances at most two laps, including ties.
  auto at=[&](size_t i)->const P&{return p[i<n?i:i-n];};
  for(size_t i=0,j=1;i<n;++i){
	auto&a=p[i],&b=at(i+1);
	if(a.x==b.x&&a.y==b.y)continue;
	j=max(j,i+1);
	while(j+1<i+n&&s*edge_cross(a,b,at(j),at(j+1))>=0)++j;
	auto&q=at(j);
	best=max(best,max(dist(a,q),dist(b,q)));
  }
  return best;
}
}
inline Real convex_diameter(const Vec<PtR>&p){return std::sqrt(detail::diameter2(p,[](PtR a,PtR b){return norm2(a-b);}));}
inline pair<bool,U128> diameter2_exact(Vec<PtI>p){
  return detail::diameter2(convex_hull(std::move(p),false),[](PtI a,PtI b){
	auto sq=[](I128 x){U128 y=x<0?-x:x;return y*y;};
	U128 z;
	bool carry=__builtin_add_overflow(sq(I128(a.x)-b.x),sq(I128(a.y)-b.y),&z);
	return pair{carry,z};
  });
}
inline Vec<PtR> convex_cut(const Vec<PtR>&p,const PtR&a,const PtR&b,Real eps=1e-12L){Vec<PtR>r;for(size_t i=0;i<p.size();++i){PtR x=p[i],y=p[(i+1)%p.size()];Real c1=cross(b-a,x-a),c2=cross(b-a,y-a);bool i1=c1>=-eps,i2=c2>=-eps;
if(i1)r.push_back(x);if(i1!=i2){Real t=c1/(c1-c2);r.push_back(x+(y-x)*t);}}return r;}
inline Vec<PtR> convex_polygon_intersection(Vec<PtR>a,const Vec<PtR>&b,Real eps=1e-12L){if(a.empty()||b.empty())return{};Real s=polygon_area2(b);for(size_t i=0;i<b.size()&&!a.empty();++i){PtR x=b[i],y=b[(i+1)%b.size()];
a=s>=0?convex_cut(a,x,y,eps):convex_cut(a,y,x,eps);}return a;}
inline Real point_polygon_boundary_distance(const Vec<PtR>&p,const PtR&q){Real ans=Lim<Real>::infinity();for(size_t i=0;i<p.size();++i)ans=min(ans,point_segment_distance(q,p[i],p[(i+1)%p.size()]));return ans;}
inline Real point_polygon_distance(const Vec<PtR>&p,const PtR&q){return point_in_polygon(p,q)==Loc::Outside?point_polygon_boundary_distance(p,q):0;}
struct ClosestPairResultR{int first{-1},second{-1};Real distance{Lim<Real>::infinity()};};
namespace detail{
struct Site:PtR{int id;};
template<class T>ClosestPairResultR nearest(Vec<T>&p){
	int n=p.size();
	if(n<2)return{};
	constexpr bool ids=std::is_same_v<T,Site>;
	std::sort(p.begin(),p.end(),[](const T&a,const T&b){
		if(a.x!=b.x)return a.x<b.x;
		if constexpr(ids)if(a.y==b.y)return a.id<b.id;
		return a.y<b.y;
	});
	ClosestPairResultR best;
	auto update=[&](const T&a,const T&b){
		Real d=distance(a,b);
		if constexpr(ids){
			if(d>best.distance)return;
			int i=min(a.id,b.id),j=max(a.id,b.id);
			if(d<best.distance||pair{i,j}<pair{best.first,best.second})best={i,j,d};
		}else best.distance=min(best.distance,d);
	};
	// Equal coordinates are ordered by id. Check all groups for the smallest pair.
	for(int i=1;i<n;++i)if(p[i].x==p[i-1].x&&p[i].y==p[i-1].y)update(p[i-1],p[i]);
	if(!best.distance)return best;
	Vec<T>tmp(n);
	auto by_y=[](const T&a,const T&b){return a.y<b.y;};
	auto solve=[&](auto&self,int l,int r)->void{
		if(r-l<=4){
			for(int i=l;i<r;++i)for(int j=l;j<i;++j)update(p[i],p[j]);
			std::sort(p.begin()+l,p.begin()+r,by_y);
			return;
		}
		int m=(l+r)/2;
		Real x=p[m].x;
		self(self,l,m);self(self,m,r);
		std::merge(p.begin()+l,p.begin()+m,p.begin()+m,p.begin()+r,tmp.begin(),by_y);
		// Reuse the consumed prefix of the merge buffer for the strip.
		int size=0;
		for(int i=l;i<r;++i){
			p[i]=tmp[i-l];
			if(fabs(p[i].x-x)>best.distance)continue;
			for(int j=size-1;j>=0&&p[i].y-tmp[j].y<=best.distance;--j)update(p[i],tmp[j]);
			tmp[size++]=p[i];
		}
	};
	solve(solve,0,n);
	return best;
}
}
inline ClosestPairResultR closest_pair(const Vec<PtR>&a){
	Vec<detail::Site>p;
	p.reserve(a.size());
	for(auto&q:a)p.push_back({q,int(p.size())});
	return detail::nearest(p);
}
inline Real closest_pair_distance(Vec<PtR>p){return detail::nearest(p).distance;}
inline CircleR circle_from_two_points(const PtR&a,const PtR&b){PtR c=(a+b)/Real(2);return{c,distance(a,b)/2};}
inline CircleR circle_from_three_points(const PtR&a,const PtR&b,const PtR&c){PtR u=b-a,v=c-a;Real z=2*cross(u,v);if(fabs(z)<=1e-24L)return{{0,0},-1};Real uu=norm2(u),vv=norm2(v);PtR o{a.x+(v.y*uu-u.y*vv)/z,a.y+(u.x*vv-v.x*uu)/z};
return{o,distance(o,a)};}
inline CircleR minimum_enclosing_circle(Vec<PtR>p,Real eps=1e-12L){if(p.empty())return{{0,0},0};uint64_t s=88172645463325252ull;for(size_t i=p.size();i>1;--i){s^=s<<7;s^=s>>9;std::swap(p[i-1],p[s%i]);}CircleR c{p[0],0};
auto in=[&](const PtR&q){return distance(q,c.center)<=c.radius+eps*(1+c.radius);};for(size_t i=0;i<p.size();++i)if(!in(p[i])){c={p[i],0};for(size_t j=0;j<i;++j)if(!in(p[j])){c=circle_from_two_points(p[i],p[j]);
for(size_t k=0;k<j;++k)if(!in(p[k])){auto d=circle_from_three_points(p[i],p[j],p[k]);if(d.radius>=0)c=d;}}}return c;}
class KdTree2D{using D=pair<bool,U128>;
struct N{
  PtI p;int id,l,r;I64 x,X,y,Y;
  U64 span()const{return max(U64(X)-x,U64(Y)-y);}
};
Vec<N>v;
int root=-1;
int build(int l,int r){
  if(l>=r)return-1;
  if(l+1==r)return l;
  int m=l+(r-l)/2;
  I64 x=v[l].p.x,X=x,y=v[l].p.y,Y=y;
  for(int i=l+1;i<r;++i){
	auto [a,b]=v[i].p;
	x=min(x,a);X=max(X,a);
	y=min(y,b);Y=max(Y,b);
  }
  bool h=U64(X)-x>U64(Y)-y;
  if(x!=X||y!=Y)std::nth_element(v.begin()+l,v.begin()+m,v.begin()+r,[h](auto&a,auto&b){return h?a.p.x<b.p.x:a.p.y<b.p.y;});
  auto&a=v[m];
  a={a.p,a.id,build(l,m),build(m+1,r),x,X,y,Y};
  return m;
}
void query(int m,I64 sx,I64 tx,I64 sy,I64 ty,Vec<int>&o)const{if(m<0)return;auto&a=v[m];if(a.X<sx||tx<a.x||a.Y<sy||ty<a.y)return;if(sx<=a.p.x&&a.p.x<=tx&&sy<=a.p.y&&a.p.y<=ty)o.push_back(a.id);query(a.l,sx,tx,sy,ty,o);
query(a.r,sx,tx,sy,ty,o);}
public:KdTree2D()=default;explicit KdTree2D(const Vec<PtI>&p){reset(p);}
void reset(const Vec<PtI>&p){if(p.size()>Lim<int>::max())throw IntegerOverflow();v.clear();v.reserve(p.size());for(auto q:p)v.push_back({q,int(v.size()),-1,-1,q.x,q.x,q.y,q.y});root=build(0,v.size());}
Vec<int> range_search(I64 sx,I64 tx,I64 sy,I64 ty)const{Vec<int>r;query(root,sx,tx,sy,ty,r);std::sort(r.begin(),r.end());return r;}
D bottleneck_distance2()const{
  auto ub=[](const N&a,const N&b){
	U128 x=max(I128(a.X)-b.x,I128(b.X)-a.x);
	U128 y=max(I128(a.Y)-b.y,I128(b.Y)-a.y);
	U128 z=x*x+y*y;
	return D{z<x*x,z};
  };
  D ans{};
  auto go=[&](auto&f,N a,N b,N c)->void{
	D d=min({ub(a,b),ub(a,c),ub(b,c)});
	if(d<=ans)return;
	if(a.span()<b.span())std::swap(a,b);
	if(a.span()<c.span())std::swap(a,c);
	if(!a.span()){ans=d;return;}
	auto [x,y]=a.p;
	f(f,N{a.p,0,-1,-1,x,x,y,y},b,c);
	for(int i:{a.l,a.r})if(i>=0)f(f,v[i],b,c);
  };
  if(v.size()>=3)go(go,v[root],v[root],v[root]);
  return ans;
}
};
inline I64 count_manhattan_segment_intersections(const Vec<AxisAlignedSegmentI>&s){struct E{I64 x,y1,y2;int t;};Vec<E>e;Vec<I64>ys;for(auto z:s){I64 x1=z.a.x,x2=z.b.x,y1=z.a.y,y2=z.b.y;if(x1>x2)std::swap(x1,x2);if(y1>y2)std::swap(y1,y2);
if(y1==y2){e.push_back({x1,y1,y1,0});e.push_back({x2,y1,y1,2});ys.push_back(y1);}else e.push_back({x1,y1,y2,1});}std::sort(ys.begin(),ys.end());ys.erase(std::unique(ys.begin(),ys.end()),ys.end());
std::sort(e.begin(),e.end(),[](auto&a,auto&b){return a.x<b.x||(a.x==b.x&&a.t<b.t);});Vec<int>bit(ys.size()+1);auto add=[&](int i,int z){for(++i;i<(int)bit.size();i+=i&-i)bit[i]+=z;};auto sum=[&](int i){int r=0;for(;i>0;i-=i&-i)r+=bit[i];
return r;};I64 ans=0;for(auto z:e)if(z.t==1){int l=std::lower_bound(ys.begin(),ys.end(),z.y1)-ys.begin(),r=std::upper_bound(ys.begin(),ys.end(),z.y2)-ys.begin();ans+=sum(r)-sum(l);}
else{int i=std::lower_bound(ys.begin(),ys.end(),z.y1)-ys.begin();add(i,z.t==0?1:-1);}return ans;}
inline CircleRelation circle_relation(const CircleR&a,const CircleR&b,Real eps=1e-12L){Real d=distance(a.center,b.center),s=a.radius+b.radius,t=fabs(a.radius-b.radius),sc=eps*(1+d+s);
if(d<=sc&&fabs(a.radius-b.radius)<=sc)return CircleRelation::Coincident;if(d>s+sc)return CircleRelation::Separate;if(fabs(d-s)<=sc)return CircleRelation::ExternallyTangent;if(d<t-sc)return CircleRelation::Contained;
if(fabs(d-t)<=sc)return CircleRelation::InternallyTangent;return CircleRelation::Intersect;}
inline CircleR incircle(const PtR&a,const PtR&b,const PtR&c){Real x=distance(b,c),y=distance(c,a),z=distance(a,b),s=x+y+z;if(s==0)return{{0,0},-1};PtR o=(a*x+b*y+c*z)/s;return{o,point_line_distance(o,a,b)};}
inline CircleR circumcircle(const PtR&a,const PtR&b,const PtR&c){return circle_from_three_points(a,b,c);}
inline Vec<PtR> tangent_points_from_point(const CircleR&c,const PtR&p,Real eps=1e-12L){PtR v=p-c.center;Real d2=norm2(v),r2=c.radius*c.radius;if(d2<r2-eps)return{};if(fabs(d2-r2)<=eps*(1+d2+r2))return{p};
Real l=r2/d2,h=c.radius*std::sqrt(max<Real>(0,d2-r2))/d2;PtR q=c.center+v*l,w{-v.y*h,v.x*h};return{q+w,q-w};}
inline Vec<pair<PtR,PtR>> common_tangents(const CircleR&a,const CircleR&b,Real eps=1e-12L){Vec<pair<PtR,PtR>>r;PtR d=b.center-a.center;Real z=norm2(d);if(z<=eps)return r;for(int s:{-1,1}){Real q=a.radius-s*b.radius,h2=z-q*q;
if(h2<-eps)continue;h2=max<Real>(0,h2);for(int t:{-1,1}){if(h2==0&&t<0)continue;PtR v=(d*q+PtR{-d.y,d.x}*(std::sqrt(h2)*t))/z;PtR p1=a.center+v*a.radius,p2=b.center+v*(b.radius*s);r.push_back({p1,p2});}}return r;}
inline Real circle_circle_intersection_area(const CircleR&a,const CircleR&b){Real d=distance(a.center,b.center),r=a.radius,R=b.radius;if(d>=r+R)return 0;if(d<=fabs(r-R)){Real q=min(r,R);return std::acos(Real(-1))*q*q;}
Real x=(d*d+r*r-R*R)/(2*d*r),y=(d*d+R*R-r*r)/(2*d*R);x=max<Real>(-1,min<Real>(1,x));y=max<Real>(-1,min<Real>(1,y));Real A=2*std::acos(x),B=2*std::acos(y);return(r*r*(A-std::sin(A))+R*R*(B-std::sin(B)))/2;}
inline Real circle_polygon_intersection_area(const CircleR&c,const Vec<PtR>&p){Real r=c.radius,r2=r*r,ans=0;auto f=[&](PtR a,PtR b){a=a-c.center;b=b-c.center;PtR d=b-a;Real A=norm2(d),B=2*dot(a,d),C=norm2(a)-r2;Vec<Real>t{0,1};Real D=B*B-4*A*C;
if(A>0&&D>0){Real z=std::sqrt(D);Real u=(-B-z)/(2*A),v=(-B+z)/(2*A);if(0<u&&u<1)t.push_back(u);if(0<v&&v<1)t.push_back(v);}std::sort(t.begin(),t.end());Real s=0;for(size_t i=0;
i+1<t.size();++i){PtR x=a+d*t[i],y=a+d*t[i+1],m=a+d*((t[i]+t[i+1])/2);if(norm2(m)<=r2)s+=cross(x,y)/2;else s+=r2*std::atan2(cross(x,y),dot(x,y))/2;}return s;};for(size_t i=0;i<p.size();++i)ans+=f(p[i],p[(i+1)%p.size()]);return fabs(ans);}
namespace detail{
inline I64 checked_count(U128 v){
	if(v>Lim<I64>::max())throw std::overflow_error("count");
	return v;
}
inline U128 boundary(const Vec<PtI>&p){
  if(p.empty())return 0;
  auto diff=[](I64 x,I64 y){return x>y?U64(x)-y:U64(y)-x;};
  PtI a=p.back();
  U128 s=0;
  for(auto b:p){
	U64 x=diff(a.x,b.x),y=diff(a.y,b.y);
	s+=!x||!y?(x|y):x==1||y==1?1:std::gcd(x,y);
	a=b;
  }
  return s;
}
}
inline I64 lattice_polygon_boundary_points(const Vec<PtI>&p){
  return detail::checked_count(detail::boundary(p));
}
namespace detail{
inline pair<I64,I128> shoelace(const Vec<PtI>&p){
  if(p.empty())return{};
  PtI a=p.back();
  I128 s=0;
  I64 carry=0;
  for(auto b:p){
	I128 d=detail::det(a,b);
	// Each signed wrap contributes +/- 2^128 and later edges may cancel it.
	if(__builtin_add_overflow(s,d,&s))carry+=d>0?1:-1;
	a=b;
  }
  return{carry,s};
}
inline U128 pick(const Vec<PtI>&p,bool closed){
  auto [hi,s]=shoelace(p);
  U128 lo=s,b=boundary(p);
  hi-=s<0;
  if(hi<0){lo=-lo;hi=-hi-(lo!=0);}
  if(hi>1)throw IntegerOverflow();
  // A simple ring needs at most 129 bits. Twice its area and b have equal parity.
  U128 n=((U128(hi)<<127)|(lo>>1))+1-b/2;
  if(closed&&__builtin_add_overflow(n,b,&n))throw IntegerOverflow();
  return n;
}
}
inline I128 polygon_area2_exact(const Vec<PtI>&p){
  auto [hi,s]=detail::shoelace(p);
  if(hi)throw IntegerOverflow();
  return s;
}
inline I64 lattice_polygon_interior_points_with_holes(const Vec<PtI>&p,const Vec<Vec<PtI>>&holes){
  U128 n=detail::pick(p,false);
  for(auto&h:holes)if(__builtin_sub_overflow(n,detail::pick(h,true),&n))throw IntegerOverflow();
  return detail::checked_count(n);
}
inline I64 lattice_polygon_interior_points(const Vec<PtI>&p){
  return detail::checked_count(detail::pick(p,false));
}

struct HalfPlaneR{PtR a{},b{};};
inline Loc point_in_polygon(const Vec<PtI>&p,const PtI&q){
  if(p.empty())return Loc::Outside;
  PtI a=p.back();bool in=false,h=a.y>q.y;
  for(auto b:p){
	bool k=b.y>q.y;
	if(h!=k){
	  int z=orient(a,b,q);
	  if(!z)return Loc::Boundary;
	  in^=(z>0)==k;
	}else if(b.y==q.y&&on_segment(q,a,b))return Loc::Boundary;
	a=b;h=k;
  }
  return in?Loc::Inside:Loc::Outside;
}
namespace detail{template<bool reuse>Loc fan(const Vec<PtI>&v,const PtI&q,size_t&h){
  auto p=v.data();size_t n=v.size();
  auto eq=[&](PtI a){return a.x==p->x&&a.y==p->y;};
  while(n>2&&eq(p[1]))++p,--n;
  while(n>2&&eq(p[n-1]))--n;
  if(n<3)return point_in_polygon(v,q);
  auto o=*p;size_t l=1,r=n-1;
  int s=orient(o,p[l],p[r]);
  if(!s){
	// The anchor may lie inside a straight edge. Find the first point off its ray.
	size_t i=l,j=r;
	while(j-i>1){
	  size_t m=(i+j)/2;
	  if(on_segment(p[l],o,p[m]))i=m;else j=m;
	}
	s=orient(o,p[l],p[j]);
	if(!s)return point_in_polygon(v,q);
  }
  int a=s*orient(o,p[l],q),b=s*orient(o,p[r],q);
  if(a<0||b>0)return Loc::Outside;
  if(!a||!b){
	for(int rev:{0,1}){
	  l=0;r=n;
	  while(r-l>1){
		size_t m=(l+r)/2;auto u=p[rev?n-m:m];
		if(on_segment(q,o,u))return Loc::Boundary;
		if(on_segment(u,o,q))l=m;else r=m;
	  }
	}
	return Loc::Outside;
  }
  // Compare determinants directly: their difference need not fit I128.
  PtI d;
  if(!__builtin_sub_overflow(q.x,o.x,&d.x)&&!__builtin_sub_overflow(q.y,o.y,&d.y)){
	I128 t=detail::det(o,d);
	auto left=[&](size_t i){auto z=detail::det(p[i],d);return s>0?z>=t:z<=t;};
	// Recheck the previous sector before narrowing the search.
	if(reuse&&h){
	  if(!left(h))r=h;
	  else if(!left(h+1)){l=h;r=h+1;}
	  else l=h+1;
	}
	while(r-l>1){
	  size_t m=(l+r)/2;
	  if(left(m))l=m;else r=m;
	}
  }else while(r-l>1){
	size_t m=(l+r)/2;
	if(s*orient(o,p[m],q)>=0)l=m;else r=m;
  }
  if(reuse)h=l;
  int z=s*orient(p[l],p[r],q);
  return z<0?Loc::Outside:z?Loc::Inside:Loc::Boundary;
}
}
inline Loc point_in_convex_polygon(const Vec<PtI>&v,const PtI&q){size_t h=0;return detail::fan<false>(v,q,h);}
class TranslatedConvexIntersectionI{
  struct E{PtI d;I128 z;};
  struct Block{
	PtI l,h;I128 z=Lim<I128>::min();
	void add(PtI a,PtI b,I128 t){
	  l.x=min(l.x,a.x);h.x=max(h.x,b.x);
	  l.y=min(l.y,a.y);h.y=max(h.y,b.y);
	  z=max(z,t);
	}
	bool covers(PtI r,bool strict)const{
	  auto v=detail::det({r.y<0?h.x:l.x,r.x<0?l.y:h.y},r);
	  return strict?v>z:v>=z;
	}
  }all;
  static constexpr size_t B=64;
  Vec<Block>blocks;PtI origin;
  Vec<E>v;Vec<Arr<PtI,3>>w;
  Vec<PtI>base,shifts;size_t count=0;
  Vec2<I128>lo,hi;bool box=false;
public:
  TranslatedConvexIntersectionI()=default;
  TranslatedConvexIntersectionI(const Vec<PtI>&p,const Vec<PtI>&t){reset(p,t);}
  void reset(Vec<PtI>p,const Vec<PtI>&t){
	v.clear();w.clear();blocks.clear();base.clear();shifts.clear();
	count=t.empty()?0:p.size();
	box=false;
	if(!count)return;
	if(count==4){
	  auto a=p[0],b=p[1],c=p[2],d=p[3];
	  if((a.y==b.y&&c.y==d.y&&a.x==d.x&&c.x==b.x)||(a.x==b.x&&c.x==d.x&&a.y==d.y&&c.y==b.y)){
		if(a.x>c.x)std::swap(a.x,c.x);
		if(a.y>c.y)std::swap(a.y,c.y);
		return rectangle(a,c,t);
	  }
	}
	build(p,t);
  }
private:
  void rectangle(PtI a,PtI c,const Vec<PtI>&t){
	auto l=t[0],h=l;
	for(size_t i=1;i<t.size();++i){
	  auto u=t[i];
	  l.x=min(l.x,u.x);h.x=max(h.x,u.x);
	  l.y=min(l.y,u.y);h.y=max(h.y,u.y);
	}
	lo={I128(a.x)+h.x,I128(a.y)+h.y};
	hi={I128(c.x)+l.x,I128(c.y)+l.y};
	box=true;
  }
  void build(Vec<PtI>&p,const Vec<PtI>&t){
	using detail::det;
	auto l=p.back(),r=l,prev=l;
	box=true;
	for(auto u:p){
	  if(prev.x!=u.x&&prev.y!=u.y){box=false;break;}
	  l.x=min(l.x,u.x);r.x=max(r.x,u.x);
	  l.y=min(l.y,u.y);r.y=max(r.y,u.y);
	  prev=u;
	}
	if(box)return rectangle(l,r,t);
	if(count>=256&&t.size()<=4&&orient(p[0],p[1],p[2])){
	  base=std::move(p);shifts=t;return;
	}
	auto [c,s]=detail::shoelace(p);
	if(!c&&!s){
	  base=convex_hull(std::move(p),false);shifts=convex_hull(t,false);
	  // Three noncollinear shifts cannot share a point on a translated segment.
	  if(shifts.size()>3)shifts.resize(3);
	  return;
	}
	if(c?c<0:s<0)std::reverse(p.begin(),p.end());
	Vec<PtI>h;if(p.size()>=32&&t.size()>=8)h=convex_hull(t,false);
	size_t n=h.size(),j=n;
	if(count>=256&&(n?n:t.size())<=4){
	  base=std::move(p);
	  if(n)shifts=std::move(h);else shifts=t;
	  return;
	}
	v.reserve(p.size());PtI a=p.back();
	for(auto b:p){
	  if(a.x==b.x&&a.y==b.y)continue;
	  PtI d,q=t[0];
	  bool ok=!__builtin_sub_overflow(b.x,a.x,&d.x)&&!__builtin_sub_overflow(b.y,a.y,&d.y);
	  if(n){
		auto up=[&](size_t k){return detail::edge_cross(a,b,h[j],h[k])>0;};
		if(j==n){j=0;for(size_t k=1;k<n;++k)if(up(k))j=k;}
		else while(up((j+1)%n))j=(j+1)%n;
		q=h[j];
	  }else if(t.size()>1){
		if(ok){
		  I128 m=det(d,q);for(auto x:t)if(auto z=det(d,x);z>m){m=z;q=x;}
		}else for(auto x:t)if(detail::edge_cross(a,b,q,x)>0)q=x;
	  }
	  I128 z;
	  if(ok&&!__builtin_sub_overflow(det(d,q),det(a,b),&z))v.push_back({d,z});
	  else w.push_back({a,b,q});
	  a=b;
	}
	if(v.size()<B)return;
	auto mid=[](I64 a,I64 b){return I64((I128(a)+b)/2);};
	// Recenter the bounds only. Unrepresentable offsets use the original tests.
	auto b=p[p.size()/2],m=t[0];a=p.front();
	if(n)m={mid(h[0].x,h[n/2].x),mid(h[0].y,h[n/2].y)};
	if(__builtin_add_overflow(mid(a.x,b.x),m.x,&origin.x)||
	   __builtin_add_overflow(mid(a.y,b.y),m.y,&origin.y))return;
	all={};
	for(size_t i=0;i<v.size();i+=B){
	  Block b{v[i].d,v[i].d};
	  size_t end=min(v.size(),i+B);
	  for(size_t k=i;k<end;++k){
		auto [u,z]=v[k];
		if(__builtin_sub_overflow(z,det(u,origin),&z)){blocks.clear();return;}
		b.add(u,u,z);
	  }
	  all.add(b.l,b.h,b.z);
	  if(end==i+B)blocks.push_back(b);
	}
  }
  template<bool classify>Loc query(const PtI&q)const{
	if(!count)return Loc::Outside;
	Loc state=Loc::Inside;
	auto ge=[&](I128 x,I128 y){
	  if(classify&&x==y)state=Loc::Boundary;
	  return x>=y;
	};
	if(box)return ge(q.x,lo.x)&&ge(q.y,lo.y)&&ge(hi.x,q.x)&&ge(hi.y,q.y)?state:Loc::Outside;
	PtI r;
	auto sub=[&](PtI t){return __builtin_sub_overflow(q.x,t.x,&r.x)||__builtin_sub_overflow(q.y,t.y,&r.y);};
	auto pass=[&](auto&e){return ge(detail::det(e.d,q),e.z);};
	auto i=v.begin();
	if(!blocks.empty()&&!sub(origin)){
	  // Equality can be a boundary hit. Only skip strict bounds for classification.
	  if(all.covers(r,classify))i=v.end();
	  else{
		// Sample widely spaced edges for early rejection only.
		if(v.size()>=512)for(size_t k=0;k<v.size();k+=v.size()/8)
		  if(!pass(v[k]))return Loc::Outside;
		for(auto&b:blocks){
		  if(!b.covers(r,classify)&&!std::all_of(i,i+B,pass))return Loc::Outside;
		  i+=B;
		}
	  }
	}
	if(!std::all_of(i,v.end(),pass))return Loc::Outside;
	for(auto [a,b,t]:w)if(sub(t)||!ge(orient(a,b,r),0))return Loc::Outside;
	size_t h=0;
	for(auto t:shifts){
	  if(sub(t))return Loc::Outside;
	  auto loc=detail::fan<true>(base,r,h);
	  if(loc==Loc::Outside)return loc;
	  if(classify&&loc==Loc::Boundary)state=loc;
	}
	return state;
  }
public:
  Loc locate(const PtI&q)const{return query<true>(q);}
  bool contains(const PtI&q)const{return query<false>(q)!=Loc::Outside;}
  size_t edge_count()const{return count;}
};
inline bool is_convex_polygon(const Vec<PtI>&p){return detail::cycle(p,false);}
inline Vec<PtR> half_plane_intersection(Vec<HalfPlaneR>h,Real eps=1e-12L){auto d=[](const HalfPlaneR&x){return x.b-x.a;};auto ang=[&](const HalfPlaneR&x){PtR v=d(x);return std::atan2(v.y,v.x);};
std::sort(h.begin(),h.end(),[&](const HalfPlaneR&x,const HalfPlaneR&y){Real ax=ang(x),ay=ang(y);if(fabs(ax-ay)>eps)return ax<ay;return cross(d(x),y.a-x.a)>0;});Vec<HalfPlaneR>u;for(auto x:h){if(norm2(d(x))<=eps)continue;
if(!u.empty()&&fabs(cross(d(u.back()),d(x)))<=eps*(1+length(d(u.back()))*length(d(x)))){if(cross(d(u.back()),x.a-u.back().a)>0)u.back()=x;}else u.push_back(x);}
auto inside=[&](const HalfPlaneR&x,const PtR&p){return cross(d(x),p-x.a)>=-eps*(1+length(d(x))*length(p-x.a));};auto ip=[&](const HalfPlaneR&x,const HalfPlaneR&y)->Opt<PtR>{auto z=line_line_intersection(x.a,x.b,y.a,y.b,eps);
if(z.kind!=Ik::One)return nullopt;return z.first;};Vec<HalfPlaneR>q;for(auto x:u){while(q.size()>1){auto p=ip(q[q.size()-2],q.back());if(p&&inside(x,*p))break;q.pop_back();}while(q.size()>1){auto p=ip(q[0],q[1]);if(p&&inside(x,*p))break;
q.erase(q.begin());}q.push_back(x);}while(q.size()>2){auto p=ip(q[q.size()-2],q.back());if(p&&inside(q.front(),*p))break;q.pop_back();}while(q.size()>2){auto p=ip(q[0],q[1]);if(p&&inside(q.back(),*p))break;q.erase(q.begin());}
if(q.size()<3)return{};Vec<PtR>r;for(size_t i=0;i<q.size();++i){auto p=ip(q[i],q[(i+1)%q.size()]);if(!p)return{};r.push_back(*p);}return r;}
inline Vec<PtR> intersection_of_translated_convex_polygons(const Vec<PtR>&base,const Vec<PtR>&translations,Real eps=1e-12L){if(base.size()<3||translations.empty())return{};bool ccw=polygon_area2(base)>0;Vec<HalfPlaneR>h;for(size_t i=0;
i<base.size();++i){PtR a=base[i],b=base[(i+1)%base.size()],e=b-a;if(!ccw){std::swap(a,b);e=b-a;}Real z=-Lim<Real>::infinity();for(auto t:translations)z=max(z,cross(e,t));PtR n{-e.y,e.x};PtR s=a+n*(z/norm2(e));h.push_back({s,s+e});}
return half_plane_intersection(std::move(h),eps);}
inline Real similarity_scale_from_point_sets(const Vec<PtR>&a,const Vec<PtR>&b){if(a.size()!=b.size()||a.empty())return Lim<Real>::quiet_NaN();PtR ca{},cb{};for(auto p:a)ca=ca+p;for(auto p:b)cb=cb+p;ca=ca/Real(a.size());cb=cb/Real(b.size());
Real ra=0,rb=0;for(auto p:a)ra=max(ra,distance(p,ca));for(auto p:b)rb=max(rb,distance(p,cb));return ra==0?Lim<Real>::quiet_NaN():rb/ra;}
inline I64 parse_fixed_decimal(const std::string&s,int digits=4){
  auto bad=[](){throw BadArg("decimal");};
  if(s.empty()||digits<0)bad();
  bool neg=s[0]=='-',dot=false,any=false;
  size_t i=neg||s[0]=='+';
  I64 v=0;
  auto add=[&](int x){
	if(__builtin_mul_overflow(v,10,&v)||__builtin_add_overflow(v,neg?-x:x,&v))throw IntegerOverflow();
  };
  for(;i<s.size();++i){
	if(!dot&&s[i]=='.'){dot=true;continue;}
	int x=s[i]-'0';
	if(x<0||x>9)bad();
	any=true;
	if(!dot||digits){add(x);if(dot)--digits;}
  }
  if(!any)bad();
  while(v&&digits){add(0);--digits;}
  return v;
}
inline U64 integer_sqrt_floor(U128 x){U64 l=0,r=Lim<U64>::max();while(l<r){U64 m=l+(r-l)/2;if((r-l)&1)++m;if((U128)m*m<=x)l=m;else r=m-1;}return l;}
namespace detail{
// Distances on either side of a grid line form two arithmetic progressions.
// For rectangles, add the half-extents to reach the farthest corner.
inline U128 disk(I64 cx,I64 cy,I64 r,I64 s,I64 w=0,I64 h=0,bool open=false){
	if(s<=0||w<0||h<0)throw BadArg("grid");
	if(r<0||(open&&!r))return 0;
	if(w>r||h>r)return 0;
	U64 a=std::llabs(cx%s),b=std::llabs(cy%s),step=s,R=r;
	U128 rr=U128(R)*R-open,total=0;
	for(U64 x0:{a,step-a})for(U64 y0:{b,step-b}){
		// A centered axis needs just one sweep, counting off-axis positions twice.
		if((!a&&x0)||(!b&&y0))continue;
		y0+=h;
		if(y0>R)continue;
		U64 n=(R-y0)/step+1,y=y0+(n-1)*step;
		for(U64 x=x0+w;x<=R;x+=step){
			U128 xx=U128(x)*x;
			while(xx+U128(y)*y>rr){if(!--n)break;y-=step;}
			if(!n)break;
			total+=(b?n:2*U128(n)-1)*(!a&&x!=U64(w)?2:1);
		}
	}
	return total;
}
}
inline I64 count_lattice_rectangles_in_circle_scaled(I64 x,I64 y,I64 r,I64 w,I64 h,I64 s=10000){
	if(s>0&&w>=0&&h>=0&&I128(r)-w-h>=(I128(s)<<32))throw std::overflow_error("count");
	return detail::checked_count(detail::disk(x,y,r,s,w,h));
}
inline I64 count_lattice_points_in_circle_scaled(I64 x,I64 y,I64 r,I64 s=10000){
	return count_lattice_rectangles_in_circle_scaled(x,y,r,0,0,s);
}
inline I64 count_lattice_points_in_annulus_scaled(I64 x,I64 y,I64 lo,I64 hi,I64 s=10000){
	if(lo<=0)return count_lattice_points_in_circle_scaled(x,y,hi,s);
	return lo>hi?0:detail::checked_count(detail::disk(x,y,hi,s)-detail::disk(x,y,lo,s,0,0,true));
}
inline I64 count_unit_squares_in_circle(I64 r){
	if(r<=0)return 0;
	if(r>(1LL<<32))throw std::overflow_error("count");
	return count_lattice_rectangles_in_circle_scaled(0,0,2*r,1,1,2);
}
// At equal x: left, point, right.
namespace detail{
template<class T>Vec<int>box_counts(Vec<Vec2<T>>&p,const Vec<Arr<T,4>>&q){
  Vec<int>res(q.size());
  if(p.size()<=8||q.size()<=8){
	int i=0;
	for(auto [l,b,r,t]:q){
	  for(auto [x,y]:p)res[i]+=l<=x&&x<=r&&b<=y&&y<=t;
	  ++i;
	}
	return res;
  }
  struct Edge{T x;int s,i,l,h;};
  Vec<Edge>e;Vec<T>y;
  e.reserve(2*q.size());y.reserve(p.size());
  std::sort(p.begin(),p.end(),[](const auto&a,const auto&b){return a.y<b.y;});
  for(auto&a:p){
	if(y.empty()||y.back()!=a.y)y.push_back(a.y);
	a.y=y.size(); // Fenwick rank
  }
  for(int i=0;i<(int)q.size();++i){
	auto [a,b,c,d]=q[i];
	if(a>c||b>d)continue;
	int l=std::lower_bound(y.begin(),y.end(),b)-y.begin();
	int h=std::upper_bound(y.begin(),y.end(),d)-y.begin();
	if(l==h)continue;
	e.push_back({a,-1,i,l,h});e.push_back({c,1,i,l,h});
  }
  if(e.empty())return res;
  std::sort(p.begin(),p.end(),[](const auto&a,const auto&b){return a.x<b.x;});
  std::sort(e.begin(),e.end(),[](const Edge&a,const Edge&b){return a.x==b.x?a.s<b.s:a.x<b.x;});
  Vec<int>bit(y.size()+1);
  auto sum=[&](int i){int v=0;for(;i;i&=i-1)v+=bit[i];return v;};
  size_t k=0;
  for(auto [x,s,i,l,h]:e){
	while(k<p.size()&&(p[k].x<x||(s>0&&p[k].x==x)))
	  for(size_t j=p[k++].y;j<bit.size();j+=j&-j)++bit[j];
	res[i]+=s*(sum(h)-sum(l));
  }
  return res;
}
template<bool L1>Vec<int>balls(const Vec<PtI>&p,const Vec<Arr<I64,3>>&q){
  if(q.empty())return{};
  using P=Vec2<I128>;
  auto map=[](I128 x,I128 y){return L1?P{x+y,x-y}:P{x,y};};
  Vec<P>v;Vec<Arr<I128,4>>b;
  v.reserve(p.size());b.reserve(q.size());
  for(auto [x,y]:p)v.push_back(map(x,y));
  for(auto [x,y,r]:q){
	auto [u,w]=map(x,y);
	b.push_back({u-r,w-r,u+r,w+r});
  }
  return box_counts(v,b);
}
}
inline Vec<int>count_points_in_rectangles(Vec<PtI>p,const Vec<Arr<I64,4>>&b){return detail::box_counts(p,b);}
inline Vec<int>count_points_in_manhattan_balls(const Vec<PtI>&p,const Vec<Arr<I64,3>>&q){return detail::balls<true>(p,q);}
inline Vec<int>count_points_in_chebyshev_balls(const Vec<PtI>&p,const Vec<Arr<I64,3>>&q){return detail::balls<false>(p,q);}
struct BoundingBoxR{Real min_x{0},min_y{0},max_x{0},max_y{0};bool empty{true};void add(const PtR&p){if(empty){min_x=max_x=p.x;min_y=max_y=p.y;empty=false;}else{min_x=min(min_x,p.x);max_x=max(max_x,p.x);min_y=min(min_y,p.y);
max_y=max(max_y,p.y);}}
void add(const CircleR&c){add(PtR{c.center.x-c.radius,c.center.y-c.radius});add(PtR{c.center.x+c.radius,c.center.y+c.radius});}
Real width()const{return empty?0:max_x-min_x;}
Real height()const{return empty?0:max_y-min_y;}
Real area()const{return width()*height();}};
inline BoundingBoxR axis_aligned_bounding_box(const Vec<PtR>&p){BoundingBoxR b;for(const auto&q:p)b.add(q);return b;}
inline BoundingBoxR axis_aligned_bounding_box(const Vec<SegmentR>&s,const Vec<CircleR>&c={}){BoundingBoxR b;for(const auto&z:s){b.add(z.a);b.add(z.b);}for(const auto&z:c)b.add(z);return b;}

inline PtR polygon_centroid(const Vec<PtR>&p){
  if(p.empty())return{};
  Real a=0;PtR o=detail::anchor(p),u=p.back()-o,c{};
  for(auto&q:p){auto v=q-o;Real z=cross(u,v);c.x+=(u.x+v.x)*z;a+=z;c.y+=(u.y+v.y)*z;u=v;}
  if(a)return o+c/(3*a);
  c={};for(auto q:p)c=c+(q-o);
  return o+c/Real(p.size());
}

struct OrientedRectangleR{Arr<PtR,4>corners{};Real area{0},width{0},height{0},angle{0};};
namespace detail{
template<int mode>OrientedRectangleR calipers(const Vec<PtR>&in){
  auto p=convex_hull(in,false,0);
  size_t n=p.size();
  OrientedRectangleR b;
  if(n<2){if(n)b.corners.fill(p[0]);return b;}
  if(n==2){
	PtR a=p[0],c=p[1],e=c-a;
	return {{a,c,c,a},0,std::hypot(e.x,e.y),0,std::atan2(e.y,e.x)};
  }
  Real best=Lim<Real>::infinity();
  for(size_t i=0,r=1,t=1,l=1;i<n;++i){
	PtR a=p[i],e=p[(i+1)%n]-a,v{-e.y,e.x};
	Real d=std::hypot(e.x,e.y);
	// Supports advance in cyclic order.
	auto advance=[&](size_t j,PtR u){
	  while(j<i+n&&dot(u,p[(j+1)%n]-p[j%n])>0)++j;
	  return j;
	};
	t=advance(max(t,i+1),v);
	Real h=cross(e,p[t%n]-a)/d;
	if(!mode){best=min(best,h);continue;}
	r=advance(max(r,i+1),e);
	l=advance(max(l,t),e*(-1));
	Real w=dot(e,p[r%n]-p[l%n])/d,s=mode==1?w*h:w+h;
	if(s<best){
	  best=s;
	  PtR u=e/d,o=a+u*(dot(e,p[l%n]-a)/d),x=u*w,y=v/d*h;
	  b={{o,o+x,o+x+y,o+y},w*h,w,h,std::atan2(e.y,e.x)};
	}
  }
  if(!mode)b.height=best;
  return b;
}
}
inline Real convex_polygon_minimum_width(const Vec<PtR>&p){return detail::calipers<0>(p).height;}
inline OrientedRectangleR minimum_area_bounding_rectangle(const Vec<PtR>&p){return detail::calipers<1>(p);}
inline OrientedRectangleR minimum_perimeter_bounding_rectangle(const Vec<PtR>&p){return detail::calipers<2>(p);}
namespace detail{
template<class P>Vec<P>minkowski(Vec<P>a,Vec<P>b,Real eps){
  if(a.empty()||b.empty())return{};
  a=hull(std::move(a),false,eps);
  b=hull(std::move(b),false,eps);
  constexpr bool exact=std::is_same_v<P,PtI>;
  size_t n=a.size(),m=b.size(),i=0,j=0;
  Vec<P>r;r.reserve(n+m);
  // Both hulls start at the lexicographic minimum. Merge their edge directions.
  while(i<n||j<m){
	P x=a[i%n],y=b[j%m],p;
	if constexpr(exact){
	  if(__builtin_add_overflow(x.x,y.x,&p.x)||__builtin_add_overflow(x.y,y.y,&p.y))throw IntegerOverflow();
	}else p=x+y;
	r.push_back(p);
	if(i==n){++j;continue;}
	if(j==m){++i;continue;}
	auto z=edge_cross(x,a[(i+1)%n],y,b[(j+1)%m]);
	if(z>0)++i;
	else if(z<0)++j;
	else{++i;++j;}
  }
  if constexpr(exact)return r;
  else return hull(std::move(r),false,eps);
}
}
inline Vec<PtI>minkowski_sum_convex(Vec<PtI>a,Vec<PtI>b){return detail::minkowski(std::move(a),std::move(b),0);}
inline Vec<PtR>minkowski_sum_convex(Vec<PtR>a,Vec<PtR>b,Real eps=1e-12L){return detail::minkowski(std::move(a),std::move(b),eps);}
inline Real circle_union_area(Vec<CircleR>c,Real eps=1e-12L){const Real pi=std::acos(Real(-1));Real ans=0;for(size_t i=0;i<c.size();++i){if(c[i].radius<=0)continue;bool hidden=false;for(size_t j=0;
j<c.size();++j)if(i!=j){Real d=distance(c[i].center,c[j].center);if(d+c[i].radius<=c[j].radius+eps*(1+d+c[i].radius+c[j].radius)&&(c[j].radius>c[i].radius+eps||j<i)){hidden=true;break;}}if(hidden)continue;Vec<pair<Real,Real>>seg;
for(size_t j=0;j<c.size();++j)if(i!=j){Real d=distance(c[i].center,c[j].center),r=c[i].radius,R=c[j].radius;if(d>=r+R-eps||d+R<=r+eps||d<=eps)continue;Real x=(d*d+r*r-R*R)/(2*d*r);x=max<Real>(-1,min<Real>(1,x));
Real da=std::acos(x),m=std::atan2(c[j].center.y-c[i].center.y,c[j].center.x-c[i].center.x);Real l=m-da,h=m+da;while(l<0){l+=2*pi;h+=2*pi;}while(l>=2*pi){l-=2*pi;h-=2*pi;}if(h<=2*pi)seg.push_back({l,h});else{seg.push_back({l,2*pi});
seg.push_back({0,h-2*pi});}}std::sort(seg.begin(),seg.end());Vec<pair<Real,Real>>u;for(auto z:seg){if(u.empty()||z.first>u.back().second+eps)u.push_back(z);else u.back().second=max(u.back().second,z.second);}Real at=0;
auto add_arc=[&](Real l,Real h){if(h<=l)return;PtR p1=c[i].center+PtR{std::cos(l),std::sin(l)}*c[i].radius,p2=c[i].center+PtR{std::cos(h),std::sin(h)}*c[i].radius;ans+=(cross(c[i].center,p2-p1)+c[i].radius*c[i].radius*(h-l))/2;};
for(auto z:u){add_arc(at,z.first);at=max(at,z.second);}add_arc(at,2*pi);}
return fabs(ans);}

inline int convex_layers_count(Vec<PtI>p){int layers=0;while(p.size()>=3){auto h=convex_hull(p,true);if(h.size()<3)break;++layers;std::set<pair<I64,I64>>rm;for(auto q:h)rm.insert({q.x,q.y});Vec<PtI>n;n.reserve(p.size()-h.size());
for(auto q:p)if(!rm.count({q.x,q.y}))n.push_back(q);p.swap(n);}return layers;}

namespace detail{
// CCW determinants fit unsigned 128 bits even across the full I64 span.
inline U128 area(PtI a,PtI b,PtI c){
  return U128(det(a,b))+det(b,c)+det(c,a);
}
inline I128 checked_area(U128 a,U128 b=0){
  U128 m=Lim<I128>::max();
  if(a>m||b>m-a)throw std::overflow_error("area");
  return a+b;
}
// The farthest vertex on each arc advances monotonically.
inline U128 peak(const Vec<PtI>&h,PtI a,PtI b,int&k,int end){
  U128 s=area(a,b,h[k]);
  while(k+1<end){
	U128 t=area(a,b,h[k+1]);
	if(t<s)break;
	s=t;++k;
  }
  return s;
}
}
inline I128 maximum_triangle_area2(Vec<PtI>p){
  p=convex_hull(std::move(p),false);
  int n=p.size();
  U128 ans=0;
  for(int i=0;i<n-2;++i){
	int k=i+2;
	for(int j=i+1;j<n-1;++j){
	  k=max(k,j+1);
	  ans=max(ans,detail::peak(p,p[i],p[j],k,n));
	  // Once k reaches the end, only j can advance.
	  if(k==n-1){ans=max(ans,detail::peak(p,p[k],p[i],j,k));break;}
	}
  }
  return detail::checked_area(ans);
}
inline I128 maximum_quadrilateral_area2(const Vec<PtI>&p){
  using detail::area;
  auto h=convex_hull(p,false);
  int n=h.size();
  U128 ans=0;
  if(n<3)return 0;
  // A triangular hull needs one additional nonvertex. Remove the smallest ear.
  if(n==3){
	U128 s=area(h[0],h[1],h[2]);
	for(auto q:p){
	  U128 x=area(h[0],h[1],q),y=area(h[1],h[2],q),z=area(h[2],h[0],q);
	  if(max({x,y,z})<s)ans=max(ans,s-min({x,y,z}));
	}
	return detail::checked_area(ans);
  }
  h.reserve(2*h.size());
  for(int i=0;i<n;++i)h.push_back(h[i]);
  I128 best=0;
  for(int i=0;i<n-2;++i){
	int k=i+1,l=i+3;
	for(int j=i+2;j<n&&j<i+n-1;++j){
	  l=max(l,j+1);
	  auto a=detail::peak(h,h[j],h[i],k,j);
	  auto b=detail::peak(h,h[i],h[j],l,i+n);
	  best=max(best,detail::checked_area(a,b));
	}
  }
  return best;
}
inline I64 count_castle_quadruples(const Vec<PtI>&p){int n=(int)p.size();if(n<5)return 0;auto C3=[](I64 x){return x<3?0:x*(x-1)*(x-2)/6;};auto C4=[](I64 x){return x<4?0:x*(x-1)*(x-2)*(x-3)/24;};I64 total=0;for(int q=0;q<n;++q){Vec<PtI>v;
v.reserve(n-1);for(int i=0;i<n;++i)if(i!=q)v.push_back(p[i]-p[q]);auto half=[](const PtI&a){return a.y>0||(a.y==0&&a.x>0);};std::sort(v.begin(),v.end(),[&](const PtI&a,const PtI&b){bool A=half(a),B=half(b);if(A!=B)return A>B;
I128 z=(I128)a.x*b.y-(I128)a.y*b.x;if(z)return z>0;return (I128)a.x*a.x+(I128)a.y*a.y<(I128)b.x*b.x+(I128)b.y*b.y;});int m=v.size();v.insert(v.end(),v.begin(),v.end());I64 bad=0;int j=0;for(int i=0;i<m;++i){if(j<i+1)j=i+1;
while(j<i+m&&(I128)v[i].x*v[j].y-(I128)v[i].y*v[j].x>0)++j;bad+=C3(j-i-1);}total+=C4(m)-bad;}return total;}

inline U64 maximum_bottleneck_triangle_distance2(const Vec<PtI>&p){
  auto [h,d]=KdTree2D(p).bottleneck_distance2();
  if(h||d>Lim<U64>::max())throw IntegerOverflow();
  return d;
}
inline Real maximum_equal_nonoverlapping_circle_radius(const Vec<PtI>&p){
  auto [h,d]=KdTree2D(p).bottleneck_distance2();
  return std::sqrt(d+(h?0x1p128L:0.L))/2;
}

namespace detail{
using Dir=Arr<I128,2>;
inline Dir slope(I128 x,I128 y){
  if(!x)return{0,1};
  if(!y)return{1,0};
  if(x<0){x=-x;y=-y;}
  I128 g=std::gcd(U64(x),U64(y<0?-y:y));
  return{x/g,y/g};
}
}
inline I64 maximum_weight_on_line(const Vec<PtI>&p,const Vec<I64>&w){
  if(p.size()!=w.size())throw BadArg("point/weight size mismatch");
  std::map<Arr<I64,2>,I128>m;
  for(size_t i=0;i<p.size();++i)m[{p[i].x,p[i].y}]+=w[i];
  I128 best=0,left=0;
  for(auto&[a,t]:m)if(t>0){left+=t;best=max(best,t);}
  Vec<pair<detail::Dir,I128>>v;
  for(auto&[a,t]:m)if(t>0){
	if(left<=best)break;
	// Each line is complete at its first positive pivot. Keep all penalties.
	v.clear();
	left-=t;
	I128 s=t;
	t=0;
	for(auto&[b,u]:m)if(u)v.push_back({detail::slope(I128(b[0])-a[0],I128(b[1])-a[1]),u});
	std::sort(v.begin(),v.end());
	for(size_t i=0;i<v.size();){
	  auto d=v[i].first;
	  I128 z=s;
	  do z+=v[i++].second;while(i<v.size()&&v[i].first==d);
	  best=max(best,z);
	}
	if(v.empty()||v[0].first==v.back().first)break;
  }
  if(best>Lim<I64>::max())throw IntegerOverflow();
  return best;
}
inline I64 minimum_collinear_segment_cover(const Vec<pair<PtI,PtI>>&segments){
  Vec<std::tuple<I128,I128,I128,I64,I64>>v;
  v.reserve(segments.size());
  for(auto [a,b]:segments){
	if(a.x==b.x&&a.y==b.y)continue;
	auto [x,y]=detail::slope(I128(b.x)-a.x,I128(b.y)-a.y);
	I64 l=x?a.x:a.y,r=x?b.x:b.y;
	if(l>r)std::swap(l,r);
	v.emplace_back(x*a.y-y*a.x,x,y,l,r);
  }
  std::stable_sort(v.begin(),v.end());
  I64 n=0;
  for(size_t i=0;i<v.size();){
	auto [c,x,y,l,r]=v[i++];
	++n;
	while(i<v.size()){
	  auto&[k,u,w,a,b]=v[i];
	  if(c!=k||x!=u||y!=w||a>r)break;
	  r=max(r,b);
	  ++i;
	}
  }
  return n;
}
class DynamicConvexHullI{using M=std::map<I64,I64>;M up,down;static PtI pt(M::const_iterator i){return{i->first,i->second};}
static bool invalid(const PtI&a,const PtI&b,const PtI&c,bool upper){int z=orient(a,b,c);return upper?z>=0:z<=0;}
static int side(const M&m,M::const_iterator i,PtI p,bool u){
  if(i==m.end())return -1;
  int z;
  if(i->first==p.x)z=(p.y>i->second)-(p.y<i->second);
  else if(i==m.begin())return -1;
  else z=orient(pt(std::prev(i)),pt(i),p);
  return u?-z:z;
}
static void add_chain(M&m,PtI p,bool upper){
  auto it=m.empty()||p.x>m.rbegin()->first?m.end():p.x<=m.begin()->first?m.begin():m.lower_bound(p.x);
  if(side(m,it,p,upper)>=0)return;
  bool last=it==m.end();
  if(it!=m.end()&&it->first==p.x)it->second=p.y;
  else it=m.emplace_hint(it,p.x,p.y);
  while(it!=m.begin()){auto b=std::prev(it);if(b==m.begin())break;auto a=std::prev(b);
	if(!invalid(pt(a),pt(b),pt(it),upper))break;
	m.erase(b);
  }
  if(last)return;
  for(;;){
	auto b=std::next(it);if(b==m.end())break;
	auto c=std::next(b);
	if(c==m.end()||!invalid(pt(it),pt(b),pt(c),upper))break;
	m.erase(b);
  }
}
public:void clear(){up.clear();down.clear();}
void add(PtI p){add_chain(up,p,true);add_chain(down,p,false);}
Loc locate(PtI p)const{
  if(up.empty()||p.x<up.begin()->first||p.x>up.rbegin()->first)return Loc::Outside;
  int a=side(up,up.lower_bound(p.x),p,true);
  if(a<0)return Loc::Outside;
  int b=side(down,down.lower_bound(p.x),p,false);
  if(b<0)return Loc::Outside;
  return a&&b&&p.x!=up.begin()->first&&p.x!=up.rbegin()->first?Loc::Inside:Loc::Boundary;
}
bool contains(PtI p)const{return locate(p)!=Loc::Outside;}
Vec<PtI> vertices()const{
  Vec<PtI> v;
  v.reserve(up.size()+down.size());
  for(auto [x,y]:down)v.push_back({x,y});
  if(v.empty())return v;
  for(auto i=up.rbegin();i!=up.rend();++i){
	auto [x,y]=*i;
	if((x!=v.back().x||y!=v.back().y)&&(x!=v.front().x||y!=v.front().y))v.push_back({x,y});
  }
  return v;
}
size_t upper_size()const{return up.size();}
size_t lower_size()const{return down.size();}};

inline bool rectangle_fits_in_rectangle(Real outer_width,Real outer_height,Real inner_width,Real inner_height,bool strict=false){if(outer_width<outer_height)std::swap(outer_width,outer_height);
if(inner_width<inner_height)std::swap(inner_width,inner_height);Real e=1e-14L*(1+outer_width+outer_height+inner_width+inner_height);auto le=[&](Real x,Real y){return strict?x<y-e:x<=y+e;};
if(le(inner_width,outer_width)&&le(inner_height,outer_height))return true;if(inner_width*inner_width+inner_height*inner_height>outer_width*outer_width+outer_height*outer_height+e)return false;Real l=0,r=acosl(-1)/2;
for(int k=0;k<120;++k){Real m1=(2*l+r)/3,m2=(l+2*r)/3;auto f=[&](Real t){return max((inner_width*cosl(t)+inner_height*sinl(t))/outer_width,(inner_width*sinl(t)+inner_height*cosl(t))/outer_height);};if(f(m1)<f(m2))r=m2;else l=m1;}
Real t=(l+r)/2,w=inner_width*cosl(t)+inner_height*sinl(t),h=inner_width*sinl(t)+inner_height*cosl(t);return le(w,outer_width)&&le(h,outer_height);}
inline I64 farthest_manhattan_distance(const Vec<Vec<I64>>&p){
  if(p.empty())return 0;
  size_t n=p.size(),d=p[0].size();
  for(auto&v:p)if(v.size()!=d)throw BadArg("dimension");
  if(!d||n==1)return 0;
  I128 ans=0;
  if(d>=63||(1ULL<<d)/d>=n){
	for(size_t i=1;i<n;++i)for(size_t j=0;j<i;++j){
	  I128 s=0;
	  for(size_t k=0;k<d;++k){
		I128 x=I128(p[i][k])-p[j][k];
		s+=x<0?-x:x;
	  }
	  ans=max(ans,s);
	}
  }else{
	// Fix one sign. Consecutive Gray codes flip just one other sign.
	size_t m=1ULL<<(d-1);
	I128 inf=Lim<I128>::max();
	Vec<Arr<I128,2>>bounds(m,{inf,-inf});
	for(auto&v:p){
	  I128 s=std::accumulate(v.begin(),v.end(),I128(0));
	  for(size_t i=0;i<m;++i){
		if(i){
		  int j=__builtin_ctzll(i);
		  s+=I128(v[j])*(((i>>(j+1))&1)?2:-2);
		}
		auto&[a,b]=bounds[i];
		a=min(a,s);b=max(b,s);
	  }
	}
	for(auto [a,b]:bounds)ans=max(ans,b-a);
  }
  if(ans>Lim<I64>::max())throw std::overflow_error("manhattan");
  return ans;
}
// A-B contains the translations of B that intersect A.
inline Real signed_distance_between_convex_polygons(const Vec<PtR>&a,Vec<PtR>b){
  for(auto&q:b)q={-q.x,-q.y};
  auto h=minkowski_sum_convex(a,std::move(b),0);
  Real d=Lim<Real>::infinity();
  bool inside=h.size()>2;
  for(size_t i=0;i<h.size();++i){
	PtR x=h[i],y=h[(i+1)%h.size()],e=y-x;
	// Recover the low bits of nearly cancelling products.
	Real p=x.y*y.x,z=x.x*y.y-p;
	if(fabs(z)<1e-6L*fabs(p))z=std::fma(x.x,y.y,-p)+std::fma(-x.y,y.x,p);
	if(z<0)inside=false;
	Real t=dot(e,x)>=0?length(x):dot(e,y)<=0?length(y):fabs(z)/length(e);
	d=min(d,t);
  }
  return inside&&d?-d:d;
}
inline Real distance_between_convex_polygons(const Vec<PtR>&a,const Vec<PtR>&b,Real eps=1e-12L){
  if(a.empty()||b.empty())return Lim<Real>::infinity();
  if(a[0].x==b[0].x&&a[0].y==b[0].y)return 0;
  Real d=signed_distance_between_convex_polygons(a,b);
  return d>fabs(eps)?d:0;
}
inline bool convex_polygons_disjoint(const Vec<PtR>&a,const Vec<PtR>&b,bool allow_touch=false,Real eps=1e-12L){
  return allow_touch?signed_distance_between_convex_polygons(a,b)>=-fabs(eps):distance_between_convex_polygons(a,b,eps)>0;
}
inline Real minimum_regular_polygon_area_through_three_points(const PtR&a,const PtR&b,const PtR&c,int maximum_sides=1000,Real eps=1e-9L){CircleR o=circumcircle(a,b,c);if(o.radius<0)return Lim<Real>::quiet_NaN();const Real pi=acosl(-1);
Arr<Real,3>t{atan2l(a.y-o.center.y,a.x-o.center.x),atan2l(b.y-o.center.y,b.x-o.center.x),atan2l(c.y-o.center.y,c.x-o.center.x)};for(auto&x:t)if(x<0)x+=2*pi;std::sort(t.begin(),t.end());Arr<Real,3>g{t[1]-t[0],t[2]-t[1],2*pi-t[2]+t[0]};
for(int n=3;n<=maximum_sides;++n){Real u=2*pi/n;bool ok=true;for(Real x:g)if(fabs(x/u-std::round(x/u))>eps)ok=false;if(ok)return n*o.radius*o.radius*sinl(2*pi/n)/2;}return Lim<Real>::quiet_NaN();}


struct TriangleTypeCounts{I64 acute{0},right{0},obtuse{0},degenerate{0};};
inline TriangleTypeCounts count_triangle_types(const Vec<PtI>&input){
	struct V{I128 x,y;I64 w;};
	I128 n=input.size(),total=n*(n-1)*(n-2)/6;
	auto b=std::find_if(input.begin(),input.end(),[&](PtI a){return a.x!=input[0].x||a.y!=input[0].y;});
	if(b==input.end()||std::all_of(b+1,input.end(),[&](PtI a){return !orient(input[0],*b,a);}))
		return{0,0,0,detail::checked_count(total)};
	std::map<pair<I64,I64>,I64>freq;
	// Differences up to 2^63-1 allow signed 128-bit dot and cross products.
	constexpr I64 L=1LL<<62;
	bool small=true;
	for(auto a:input){
		++freq[{a.x,a.y}];
		small&=a.x>=-L&&a.x<L&&a.y>=-L&&a.y<L;
	}
	Vec<V>p;
	I128 distinct=0,pairs=0,seen=0;
	for(auto [q,w]:freq){
		p.push_back({q.first,q.second,w});
		distinct+=pairs*w;pairs+=seen*w;seen+=w;
	}
	I128 right=0,obtuse=0,deg=total-distinct;
	Vec<V>v;v.reserve(2*p.size());
	Vec<I64>sum(2*p.size()+1);
	auto half=[](const V&a){return a.y>0||(a.y==0&&a.x>0);};
	auto cr=[&](const V&a,const V&b){return small?a.x*b.y-a.y*b.x:f4b(f4a(a.x,b.y),f4a(-a.y,b.x));};
	auto dt=[&](const V&a,const V&b){return small?a.x*b.x+a.y*b.y:f4b(f4a(a.x,b.x),f4a(a.y,b.y));};
	for(auto o:p){
		v.clear();
		for(auto a:p)if(a.x!=o.x||a.y!=o.y)v.push_back({a.x-o.x,a.y-o.y,a.w});
		std::sort(v.begin(),v.end(),[&](const V&a,const V&b){return half(a)!=half(b)?half(a):cr(a,b)>0;});
		// Merge each ray so its perpendicular and opposite are single entries.
		int m=0;
		for(auto a:v){
			if(m&&half(v[m-1])==half(a)&&!cr(v[m-1],a))v[m-1].w+=a.w;
			else v[m++]=a;
		}
		v.resize(m);
		for(int i=0;i<m;++i)v.push_back(v[i]);
		for(int i=0;i<2*m;++i)sum[i+1]=sum[i]+v[i].w;
		for(int i=0,j=1,k=1;i<m;++i){
			V a=v[i];
			I128 w=I128(o.w)*a.w;
			k=max(k,i+1);
			while(k<i+m&&cr(a,v[k])>0)++k;
			j=max(j,i+1);
			while(j<k&&dt(a,v[j])>0)++j;
			if(j<k&&!dt(a,v[j]))right+=w*v[j++].w;
			obtuse+=w*(sum[k]-sum[j]);
			// Only the middle point sees opposite rays. Count one orientation.
			if(k<m&&!cr(a,v[k]))deg+=w*v[k].w;
		}
	}
	using detail::checked_count;
	return{checked_count(total-deg-right-obtuse),checked_count(right),checked_count(obtuse),checked_count(deg)};
}
inline Real maximum_angle_radians(const Vec<PtR>&p){
  Real pi=acosl(-1),best=0;
  Vec<Real>a;
  for(auto o:p){
	a.clear();
	for(auto q:p)if(q.x!=o.x||q.y!=o.y)a.push_back(atan2l(q.y-o.y,q.x-o.x));
	std::sort(a.begin(),a.end());
	size_t j=0;
	for(Real t:a){
	  while(j<a.size()&&a[j]-t<pi)++j;
	  if(j)best=max(best,a[j-1]-t);
	  if(j<a.size())best=max(best,2*pi-(a[j]-t));
	  if(best==pi)return pi;
	}
  }
  return best;
}
inline Real maximum_angle_radians(const Vec<PtI>&p){Vec<PtR>q;q.reserve(p.size());for(auto x:p)q.push_back({(Real)x.x,(Real)x.y});return maximum_angle_radians(q);}
inline Real maximum_angle_degrees(const Vec<PtR>&p){return maximum_angle_radians(p)*180/acosl(-1);}
inline Real maximum_angle_degrees(const Vec<PtI>&p){return maximum_angle_radians(p)*180/acosl(-1);}
inline Vec<Real> nearest_site_direction_probabilities(const Vec<PtI>&p){
  struct Q:PtI{size_t i;};
  Vec<Q>a(p.size());
  for(size_t i=0;i<p.size();++i)a[i]={p[i],i};
  Vec<size_t>ids;
  auto h=detail::hull(std::move(a),false,0,&ids);
  Vec<Real>r(p.size());
  size_t n=h.size();
  for(size_t i=0;i<n;++i){
	auto x=h[(i+n-1)%n],y=h[i],z=h[(i+1)%n];
	auto d=[](PtI a,PtI b){return PtR{Real(I128(a.x)-b.x),Real(I128(a.y)-b.y)};};
	Real w=n<3?1.L/n:atan2l(detail::area(x,y,z),dot(d(y,x),d(z,y)))/(2*acosl(-1));
	size_t j=y.i+1;
	while(j<p.size()&&p[ids[j]].x==y.x&&p[ids[j]].y==y.y)++j;
	for(size_t k=y.i;k<j;++k)r[ids[k]]=w/(j-y.i);
  }
  return r;
}
inline Real right_circular_cone_volume(Real radius,Real height){return acosl(-1)*radius*radius*height/3;}
inline Real right_circular_cone_volume_prefix(Real base_x,Real radius,Real height,Real x){if(height<=0||radius<0)return Lim<Real>::quiet_NaN();if(x<=base_x)return 0;if(x>=base_x+height)return right_circular_cone_volume(radius,height);
Real u=(x-base_x)/height;return right_circular_cone_volume(radius,height)*(1-(1-u)*(1-u)*(1-u));}
inline Real right_circular_cone_volume_between(Real base_x,Real radius,Real height,Real left,Real right){if(left>right)std::swap(left,right);
return right_circular_cone_volume_prefix(base_x,radius,height,right)-right_circular_cone_volume_prefix(base_x,radius,height,left);}
namespace detail{
inline bool sides(Real&a,Real&b,Real&c,Real eps){
  if(a<b)std::swap(a,b);
  if(a<c)std::swap(a,c);
  if(b<c)std::swap(b,c);
  return std::isfinite(a)&&c>0&&c>(a-b)-eps*a;
}
template<int mode>Real heron(Real a,Real b,Real c){
  if(!sides(a,b,c,0))return Lim<Real>::quiet_NaN();
  // Kahan's factors divided by a,c,c,a. The sine is opposite b.
  Real d=a-b,p=1+(b/a+c/a);
  Real s=std::sqrt(p*((c-d)/c)*(1+d/c)*(1+(b-c)/a))/2;
  if(mode==0)return (a*(s/2))*c;
  if(mode==1)return c*(s/p);
  return (b/2)/s;
}
template<int mode>Real triangle(Real a,Real b,Real c){
  // Use direct Heron only for well-separated factors.
  Real h=a/4+b/4+c/4;
  if(h>1e-60L&&h<1e60L&&a<h*1.875L&&b<h*1.875L&&c<h*1.875L){
	h*=2;
	Real z=std::sqrt(h*(h-a)*(h-b)*(h-c));
	if(mode==0)return z;
	if(mode==1)return z/h;
	return a*b*c/(4*z);
  }
  return heron<mode>(a,b,c);
}}
inline Real triangle_area_from_sides(Real a,Real b,Real c){return detail::triangle<0>(a,b,c);}
inline Real triangle_inradius_from_sides(Real a,Real b,Real c){return detail::triangle<1>(a,b,c);}
inline Real triangle_circumradius_from_sides(Real a,Real b,Real c){return detail::triangle<2>(a,b,c);}
inline bool weighted_distance_k_feasible(const Vec<PtR>&points,const Vec<Real>&coefficient,int k,Real time,Real eps=1e-11L){int n=(int)points.size();if((int)coefficient.size()!=n||k<0||k>n||time<0)return false;if(k==0)return true;
Vec<PtR>candidate=points;candidate.reserve(n+n*(n-1));for(int i=0;i<n;++i){if(!(coefficient[i]>0))return false;for(int j=i+1;j<n;++j){Real ri=time/coefficient[i],rj=time/coefficient[j];
auto q=circle_circle_intersection(points[i],ri*ri,points[j],rj*rj);if(q.kind==Ik::One)candidate.push_back(q.first);else if(q.kind==Ik::Two){candidate.push_back(q.first);candidate.push_back(q.second);}}}for(const auto&q:candidate){int count=0;
for(int i=0;i<n;++i)if(coefficient[i]*distance(q,points[i])<=time+eps*(1+time))++count;if(count>=k)return true;}return false;}
inline Real minimum_kth_weighted_distance(const Vec<PtR>&points,const Vec<Real>&coefficient,int k,int iterations=100){int n=(int)points.size();if((int)coefficient.size()!=n||k<1||k>n)return Lim<Real>::quiet_NaN();
for(Real c:coefficient)if(!(c>0))return Lim<Real>::quiet_NaN();if(weighted_distance_k_feasible(points,coefficient,k,0))return 0;Real lo=0,hi=1;for(int z=0;z<200&&!weighted_distance_k_feasible(points,coefficient,k,hi);++z)hi*=2;
if(!std::isfinite(hi))return hi;for(int z=0;z<iterations;++z){Real mid=(lo+hi)/2;if(weighted_distance_k_feasible(points,coefficient,k,mid))hi=mid;else lo=mid;}return hi;}
struct MovingPointDistanceResult{Real time{0},distance{0};PtR first{},second{};};
inline MovingPointDistanceResult minimum_distance_between_moving_points(const PtR&a0,const PtR&a1,const PtR&b0,const PtR&b1,Real start_time=0,Real end_time=1){if(start_time>end_time)std::swap(start_time,end_time);PtR r0=a0-b0,rv=(a1-a0)-(b1-b0);
Real duration=end_time-start_time,u=0,z=norm2(rv);if(z>0)u=std::clamp(-dot(r0,rv)/z,Real(0),Real(1));PtR a=a0+(a1-a0)*u,b=b0+(b1-b0)*u;return{start_time+duration*u,distance(a,b),a,b};}
inline bool is_triangle_sides(Real a,Real b,Real c,Real eps=1e-12L){return detail::sides(a,b,c,eps);}
inline bool is_right_triangle_sides(I64 a,I64 b,I64 c){if(a<=0||b<=0||c<=0)return false;Arr<I128,3>x{a,b,c};std::sort(x.begin(),x.end());return x[0]*x[0]+x[1]*x[1]==x[2]*x[2];}
inline Arr<Integer,3> pythagorean_triple_with_leg(I64 leg){if(leg<3)throw BadArg("leg");Integer x=leg,y,z;if(leg&1){y=(x*x-1)/2;z=(x*x+1)/2;}else{y=x*x/4-1;z=x*x/4+1;}return{x,y,z};}
inline Arr<PtR,4> square_from_adjacent_vertices(const PtR&a,const PtR&b,bool counterclockwise=true){PtR d=b-a,r=counterclockwise?PtR{-d.y,d.x}:PtR{d.y,-d.x};return{a,b,b+r,a+r};}
inline Arr<PtR,4> square_from_diagonal(const PtR&a,const PtR&c,bool counterclockwise=true){PtR m=(a+c)/2,d=(c-a)/2,r=counterclockwise?PtR{-d.y,d.x}:PtR{d.y,-d.x};return{a,m-r,c,m+r};}



inline PtI normalize_direction(PtI v){
  I128 x=v.x,y=v.y,g=std::gcd(U64(x<0?-x:x),U64(y<0?-y:y));
  return g?PtI{I64(x/g),I64(y/g)}:v;
}
namespace detail{
inline int f5a(PtI v){return v.y?v.y<0:v.x?int(v.x<0):-1;}
}
inline bool polar_angle_less(PtI a,PtI b){int x=detail::f5a(a),y=detail::f5a(b);return x!=y?x<y:I128(a.x)*b.y>I128(a.y)*b.x;}
inline void sort_by_polar_angle(Vec<PtI>&v){std::sort(v.begin(),v.end(),polar_angle_less);}
class PolarDirectionCounterI{Vec<PtI>d;Vec<I64>p;size_t f(PtI v)const{return std::lower_bound(d.begin(),d.end(),v,polar_angle_less)-d.begin();}
size_t g(PtI v)const{return std::upper_bound(d.begin(),d.end(),v,polar_angle_less)-d.begin();}
public:void reset(const Vec<PtI>&v){Vec<pair<PtI,I64>>a;a.reserve(v.size());for(auto q:v)a.push_back({q,1});reset(a);}
void reset(const Vec<pair<PtI,I64>>&v){Vec<pair<PtI,I64>>a;I128 t=0;
for(auto [x,w]:v){if(w<0)throw BadArg("negative weight");if((x.x||x.y)&&w){t+=w;a.emplace_back(x,w);}}
if(t>Lim<I64>::max())throw IntegerOverflow();
std::sort(a.begin(),a.end(),[](auto&x,auto&y){return polar_angle_less(x.first,y.first);});d.clear();p.assign(1,0);for(auto [x,w]:a){
if(d.empty()||polar_angle_less(d.back(),x)){d.push_back(x);p.push_back(p.back());}
p.back()+=w;}}
I64 total_weight()const{return p.empty()?0:p.back();}
size_t distinct_direction_count()const{return d.size();}
I64 direction_weight(PtI v)const{return count_counterclockwise_inclusive(v,v);}
I64 count_counterclockwise_inclusive(PtI a,PtI b)const{if(d.empty()||(!a.x&&!a.y)||(!b.x&&!b.y))return 0;size_t l=f(a),r=g(b);
return p[r]-p[l]+(polar_angle_less(b,a)?p.back():0);}
I64 count_clockwise_inclusive(PtI a,PtI b)const{return count_counterclockwise_inclusive(b,a);}};

inline IntersectionResult<PtR>segment_circle_intersection(const PtR&a,const PtR&b,const PtR&o,Real rad2,Real eps=1e-12L){PtR d=b-a;if(norm2(d)<=eps){Real z=norm2(a-o)-rad2;
if(fabs(z)<=eps*(1+fabs(rad2)))return{Ik::One,a,a};return{Ik::None,{},{}};}auto q=line_circle_intersection(a,b,o,rad2,eps);if(q.kind==Ik::None||q.kind==Ik::Degenerate)return q;Vec<PtR>x;
auto add=[&](PtR p){Real t=dot(p-a,d)/norm2(d);if(t<-eps||t>1+eps)return;for(auto z:x)if(distance(z,p)<=eps*(1+length(d)))return;x.push_back(p);};add(q.first);if(q.kind==Ik::Two)add(q.second);if(x.empty())return{Ik::None,{},{}};
if(x.size()==1)return{Ik::One,x[0],x[0]};return{Ik::Two,x[0],x[1]};}

inline bool segment_intersects_convex_polygon_interior(const Vec<PtR>&polygon,const PtR&a,const PtR&b,Real eps=1e-12L){int n=(int)polygon.size();if(n<3)return false;
if(point_in_convex_polygon(polygon,a,eps)==Loc::Inside||point_in_convex_polygon(polygon,b,eps)==Loc::Inside)return true;PtR d=b-a;Real lo=0,hi=1;for(int i=0;i<n;++i){PtR e=polygon[(i+1)%n]-polygon[i];Real f0=cross(e,a-polygon[i]),fd=cross(e,d);
Real sc=eps*(1+length(e)*(1+length(a-polygon[i])+length(d)));if(fabs(fd)<=sc){if(f0<-sc)return false;continue;}Real t=-f0/fd;if(fd>0)lo=max(lo,t);else hi=min(hi,t);if(lo>hi+eps)return false;}lo=max(lo,Real(0));
hi=min(hi,Real(1));if(hi-lo<=eps)return false;PtR m=a+d*((lo+hi)/2);return point_in_convex_polygon(polygon,m,eps)==Loc::Inside;}
inline Vec<int>convex_polygon_visible_vertices_ccw(const Vec<PtR>&polygon,const PtR&p,Real eps=1e-12L){Vec<int>r;int n=(int)polygon.size();if(n<1)return r;if(n<3){for(int i=0;i<n;++i)r.push_back(i);return r;}
if(point_in_convex_polygon(polygon,p,eps)!=Loc::Outside)return r;for(int i=0;i<n;++i){PtR u=polygon[i]-polygon[(i+n-1)%n],v=polygon[(i+1)%n]-polygon[i],w=p-polygon[i];Real a=cross(u,w),b=cross(v,w),sc=eps*(1+length(w)*(length(u)+length(v)));
if(a<=sc||b<=sc)r.push_back(i);}return r;}
struct ConvexObstaclePathResult{Real distance{Lim<Real>::quiet_NaN()};Vec<PtR>path;bool direct{false};};
inline ConvexObstaclePathResult shortest_path_avoiding_convex_polygon(const Vec<PtR>&polygon,const PtR&start,const PtR&target,Real eps=1e-12L){int n=(int)polygon.size();if(n<3)return{distance(start,target),{start,target},true};
if(point_in_convex_polygon(polygon,start,eps)!=Loc::Outside||point_in_convex_polygon(polygon,target,eps)!=Loc::Outside)return{};int s=n,t=n+1,N=n+2;Vec<Vec<pair<int,Real>>>g(N);auto edge=[&](int a,int b,Real w){g[a].push_back({b,w});
g[b].push_back({a,w});};for(int i=0;i<n;++i)edge(i,(i+1)%n,distance(polygon[i],polygon[(i+1)%n]));if(!segment_intersects_convex_polygon_interior(polygon,start,target,eps))edge(s,t,distance(start,target));
for(int i:convex_polygon_visible_vertices_ccw(polygon,start,eps))edge(s,i,distance(start,polygon[i]));for(int i:convex_polygon_visible_vertices_ccw(polygon,target,eps))edge(t,i,distance(target,polygon[i]));Vec<Real>d(N,Lim<Real>::infinity());
Vec<int>par(N,-1);using Q=pair<Real,int>;std::priority_queue<Q,Vec<Q>,std::greater<Q>>q;d[s]=0;q.push({0,s});while(!q.empty()){auto [du,u]=q.top();q.pop();if(du!=d[u])continue;for(auto [v,w]:g[u])if(d[v]>du+w){d[v]=du+w;par[v]=u;
q.push({d[v],v});}}if(!std::isfinite(d[t]))return{};Vec<PtR>path;for(int u=t;u!=-1;u=par[u])path.push_back(u==s?start:u==t?target:polygon[u]);std::reverse(path.begin(),path.end());return{d[t],path,path.size()==2};}
inline Real maximum_nonvisible_observer_height(const Vec<PtI>&buildings){if(buildings.size()<2)return-1;for(size_t i=1;i<buildings.size();++i)if(buildings[i-1].x>=buildings[i].x)throw BadArg("x order");
Real ans=-Lim<Real>::infinity();for(size_t i=1;i<buildings.size();++i){Real x0=buildings[i-1].x,y0=buildings[i-1].y,x1=buildings[i].x,y1=buildings[i].y;ans=max(ans,(y0*x1-y1*x0)/(x1-x0));}return ans<0?-1:ans;}
inline Real maximum_equal_circle_radius_in_triangle(Real side_a,Real side_b,Real side_c){Real r=triangle_inradius_from_sides(side_a,side_b,side_c);if(std::isnan(r))return r;Real longest=max({side_a,side_b,side_c});
return longest*r/(longest+2*r);}
inline Real maximum_equal_circle_radius_in_triangle(const PtR&a,const PtR&b,const PtR&c){return maximum_equal_circle_radius_in_triangle(distance(b,c),distance(c,a),distance(a,b));}
inline Opt<Real>circle_center_distance_for_intersection_area(Real radius_a,Real radius_b,Real area,int iterations=120){if(radius_a<0||radius_b<0||area<0)return nullopt;
Real pi=acosl(-1),maximum=pi*min(radius_a,radius_b)*min(radius_a,radius_b),tol=1e-13L*(1+maximum);if(area>maximum+tol)return nullopt;if(area<=tol)return radius_a+radius_b;if(maximum-area<=tol)return fabs(radius_a-radius_b);
Real lo=fabs(radius_a-radius_b),hi=radius_a+radius_b;for(int i=0;i<iterations;++i){Real m=(lo+hi)/2,z=circle_circle_intersection_area(CircleR{{0,0},radius_a},CircleR{{m,0},radius_b});if(z>area)lo=m;else hi=m;}return(lo+hi)/2;}







struct RectangleUnionMeasure{Real area{0},perimeter{0};};
inline RectangleUnionMeasure axis_aligned_rectangle_union_measure(const Vec<BoundingBoxR>&boxes){
  struct E{Real x;int lo,hi,d;};
  Vec<E>e;Vec<Real>y;
  auto valid=[](auto&q){return q.width()>0&&q.height()>0;};
  for(auto&q:boxes)if(valid(q)){y.push_back(q.min_y);y.push_back(q.max_y);}
  if(y.empty())return{};
  e.reserve(y.size());
  std::sort(y.begin(),y.end());y.erase(std::unique(y.begin(),y.end()),y.end());
  auto rank=[&](Real z){return std::lower_bound(y.begin(),y.end(),z)-y.begin();};
  for(auto&q:boxes)if(valid(q)){
	int l=rank(q.min_y),r=rank(q.max_y);
	e.push_back({q.min_x,l,r,1});e.push_back({q.max_x,l,r,-1});
  }
  // Insert before removal on shared edges.
  std::sort(e.begin(),e.end(),[](auto&a,auto&b){return a.x==b.x?a.d>b.d:a.x<b.x;});
  int n=y.size()-1;
  struct Node{Real len;int cover,parts;bool left,right;};
  // k leaves take 2*k-1 nodes in preorder.
  Vec<Node>tree(2*n);
  RectangleUnionMeasure out;
  auto&root=tree[1];Real last=e[0].x;
  for(auto q:e){
	Real dx=q.x-last,before=root.len;
	out.area+=before*dx;out.perimeter+=2*root.parts*dx;
	auto add=[&](auto&self,int i,int l,int r)->void{
	  auto&v=tree[i];
	  int m=(l+r)/2,j=i+2*(m-l);
	  if(q.lo<=l&&r<=q.hi)v.cover+=q.d;
	  else{
		if(q.lo<m)self(self,i+1,l,m);
		if(q.hi>m)self(self,j,m,r);
	  }
	  if(v.cover)v={y[r]-y[l],v.cover,1,true,true};
	  else if(r-l==1)v={};
	  else{
		auto&a=tree[i+1],&c=tree[j];
		v={a.len+c.len,0,a.parts+c.parts-(a.right&&c.left),a.left,c.right};
	  }
	};
	add(add,1,0,n);
	out.perimeter+=fabs(root.len-before);
	last=q.x;
  }
  return out;
}
inline Real axis_aligned_rectangle_union_area(const Vec<BoundingBoxR>&rectangles){return axis_aligned_rectangle_union_measure(rectangles).area;}
inline Real axis_aligned_rectangle_union_perimeter(const Vec<BoundingBoxR>&rectangles){return axis_aligned_rectangle_union_measure(rectangles).perimeter;}

}
#endif
