// UIS–TANA–OMEGA / SPARTACO — T-TAC
// Functional bridge. It TRANSPORTS parameters and results; it owns no theorem.
// Every entry of the table below calls the real function of ttac_motor.hpp
// (the same authority used by ttac_motor.cpp). Integers travel as exact decimal
// strings and never pass through JavaScript numbers.
//
// Exports:
//   ttac_call(name, args_json)   -> {"ok":true,"result":...} | {"ok":false,"error":...}
//   ttac_functions()             -> JSON array with every callable name
//   ttac_scene(...)              -> cubic/toroidal scene (existing export, unchanged contract)
//   ttac_lab(a,b,m)              -> Laboratorio domain [a^m,b^m); buffers via ttac_lab_ptr/len
//   auditor_call(method,input)   -> defined in modules/auditor/arithmetic.cpp
#include "ttac_gmp.hpp"
#include "../auditor/mathematics.hpp"
#include "../../core/AARC_adapter.hpp"
#include <cmath>
#include <limits>
namespace ex = spartaco::t_tac::execution;
#include <cstdint>
#include <deque>
#include <functional>
#include <iomanip>
#include <locale>
#include <map>
#include <numbers>
#include <sstream>
#include <string>
#include <vector>

namespace m = spartaco::t_tac::ttac_motor;
namespace w = experiment::auditor::wire;
using Z = mpz_class;
using J = w::Json;
using Obj = w::Object;
using Arr = w::Array;

namespace {

// ── JSON <-> exact values ────────────────────────────────────────────────
J S(const Z& z) { return J(z.get_str()); }
J N(std::size_t x) { return J(w::Number{std::to_string(x)}); }
J Bo(bool b) { return J(b); }
J Q(const m::Rational<Z>& r) { return J(Obj{{"num", S(r.numerator())}, {"den", S(r.denominator())}}); }
J Opt(const std::optional<Z>& o) { return o ? S(*o) : J(); }
J C3(const m::Coordinate3<Z>& c) { return J(Obj{{"x", S(c.x)}, {"y", S(c.y)}, {"z", S(c.z)}}); }
J C2(const m::Coordinate2<Z>& c) { return J(Obj{{"u", S(c.u)}, {"v", S(c.v)}}); }
J IV(const m::Interval<Z>& i) { return J(Obj{{"lower", S(i.lower)}, {"upper", S(i.upper)}}); }
J EX(const m::Extension<Z>& e) { return J(Obj{{"cycle", S(e.cycle)}, {"residue", S(e.residue)}}); }

Z toZ(const J& j) {
    std::string s;
    if (j.data.index() == 3) s = j.str();
    else if (j.data.index() == 2) s = std::get<w::Number>(j.data).value;
    else throw std::invalid_argument("T-TAC: entero exacto requerido");
    std::size_t i = (!s.empty() && s[0] == '-') ? 1 : 0;
    if (i >= s.size()) throw std::invalid_argument("T-TAC: entero exacto requerido");
    for (std::size_t k = i; k < s.size(); ++k)
        if (s[k] < '0' || s[k] > '9') throw std::invalid_argument("T-TAC: entero exacto requerido");
    return Z(s, 10);
}
m::Coordinate3<Z> toC3(const J& j) { return {toZ(j["x"]), toZ(j["y"]), toZ(j["z"])}; }
m::Coordinate2<Z> toC2(const J& j) { return {toZ(j["u"]), toZ(j["v"])}; }
m::Interval<Z> toIV(const J& j) { return {toZ(j["lower"]), toZ(j["upper"])}; }
m::Extension<Z> toEX(const J& j) { return {toZ(j["cycle"]), toZ(j["residue"])}; }
m::Rational<Z> toQ(const J& j) { return m::Rational<Z>(toZ(j["num"]), toZ(j["den"])); }
J W3(const ex::Window3& r) {
    return Obj{{"x",IV(r.x)},{"y",IV(r.y)},{"z",IV(r.z)}};
}
ex::Window3 toWindow(const J& j) {
    return {toIV(j["x"]),toIV(j["y"]),toIV(j["z"])};
}
std::size_t physical_index(const Z& n) {
    std::size_t value=0, count=0;
    if(n<0 || mpz_sizeinbase(n.get_mpz_t(),2)>std::numeric_limits<std::size_t>::digits)
        throw std::out_of_range("T-TAC: índice fuera de size_t");
    mpz_export(&value,&count,1,sizeof(value),0,0,n.get_mpz_t());
    return value;
}
m::ReducedState<Z> toRS(const J& j) {
    return {physical_index(toZ(j["i"])), toZ(j["A"]), toZ(j["B"])};
}
std::vector<Z> toVec(const J& j) {
    std::vector<Z> r;
    for (const auto& x : j.list()) r.push_back(toZ(x));
    return r;
}
m::Section toSection(const std::string& s) {
    if (s == "x") return m::Section::x;
    if (s == "y") return m::Section::y;
    if (s == "z") return m::Section::z;
    if (s == "xy") return m::Section::xy;
    if (s == "xz") return m::Section::xz;
    if (s == "yz") return m::Section::yz;
    throw std::invalid_argument("T-TAC: sección desconocida");
}

struct Args {
    const Arr& a;
    Args(const Arr& x, std::size_t n) : a(x) {
        if (a.size() != n) throw std::invalid_argument("T-TAC: número de argumentos incorrecto");
    }
    Z z(std::size_t i) const { return toZ(a[i]); }
    std::vector<Z> v(std::size_t i) const { return toVec(a[i]); }
    bool b(std::size_t i) const { return a[i].yes(); }
    std::string s(std::size_t i) const { return a[i].str(); }
    const J& j(std::size_t i) const { return a[i]; }
};
using Seq = m::SpanSequence<Z>;
Seq seq(const std::vector<Z>& v) { return Seq{std::span<const Z>(v)}; }

// Array provider of JSON values (T-TAC-24 tuples of any length).
struct JsonSequence {
    using value_type = J;
    using index_type = std::size_t;
    const Arr& a;
    index_type count() const { return a.size(); }
    const J& term(index_type i) const { return a[i]; }
};

// Stores that only observe the continuation (counting terms of the expansion).
struct CountingStore {
    std::deque<m::MobiusContinuation<Z>> d;
    std::size_t pushes = 0;
    bool empty() const { return d.empty(); }
    m::MobiusContinuation<Z>& back() { return d.back(); }
    void push_back(const m::MobiusContinuation<Z>& c) { ++pushes; d.push_back(c); }
    void pop_back() { d.pop_back(); }
};

// ── T-TAC-24 representations: address | cube | torus (maps are T-TAC's own) ──
Z repToAddress(const Z& L, const Z& B, const std::string& kind, const J& v) {
    if (kind == "address") return toZ(v);
    if (kind == "cube") return m::address<Z>(L, B, toC3(v));
    if (kind == "torus") return m::address<Z>(L, B, ex::torus_to_cube(B, toC2(v)));
    throw std::invalid_argument("T-TAC: representación desconocida");
}
J repFromAddress(const Z& L, const Z& B, const std::string& kind, const Z& n) {
    if (kind == "address") return S(n);
    auto c = ex::coordinates(L, B, n);
    if (kind == "cube") return C3(c);
    if (kind == "torus") return C2(ex::cube_to_torus(B, c));
    throw std::invalid_argument("T-TAC: representación desconocida");
}

using Fn = std::function<J(const Arr&)>;

const std::map<std::string, Fn>& table() {
    static const std::map<std::string, Fn> t = [] {
        std::map<std::string, Fn> r;
        auto add = [&](const char* name, std::size_t n, auto f) {
            r[name] = [n, f](const Arr& a) -> J { return f(Args(a, n)); };
        };
        // Base
        add("abs", 1, [](const Args& a) { return S(m::abs<Z>(a.z(0))); });
        add("floor_div", 2, [](const Args& a) { return S(m::floor_div<Z>(a.z(0), a.z(1))); });
        add("ceil_div", 2, [](const Args& a) { return S(m::ceil_div<Z>(a.z(0), a.z(1))); });
        add("mod", 2, [](const Args& a) { return S(m::mod<Z>(a.z(0), a.z(1))); });
        add("gcd", 2, [](const Args& a) { return S(m::gcd<Z>(a.z(0), a.z(1))); });
        add("lcm", 2, [](const Args& a) { return S(m::lcm<Z>(a.z(0), a.z(1))); });
        add("power", 2, [](const Args& a) { return S(m::power<Z>(a.z(0), a.z(1))); });
        add("cube", 1, [](const Args& a) { return S(m::cube<Z>(a.z(0))); });
        // T-TAC-01 / 02 / 03
        add("address", 3, [](const Args& a) { return S(m::address<Z>(a.z(0), a.z(1), toC3(a.j(2)))); });
        add("coordinates", 3, [](const Args& a) { return C3(ex::coordinates(a.z(0), a.z(1), a.z(2))); });
        add("dimensional_capacity", 1, [](const Args& a) { auto v = a.v(0); return S(m::dimensional_capacity(seq(v))); });
        add("dimensional_address", 4, [](const Args& a) {
            auto b = a.v(2), c = a.v(3);
            return S(m::dimensional_address(a.z(0), a.z(1), seq(b), seq(c)));
        });
        add("dimensional_inverse", 3, [](const Args& a) {
            auto b = a.v(2);
            Arr coords;
            Z cycle = m::dimensional_inverse(a.z(0), a.z(1), seq(b), [&](const Z& x) { coords.push_back(S(x)); });
            return J(Obj{{"cycle", S(cycle)}, {"coordinates", J(coords)}});
        });
        add("section_cardinality", 1, [](const Args& a) { return S(m::section_cardinality<Z>(a.z(0))); });
        add("in_section", 3, [](const Args& a) { return Bo(m::in_section<Z>(toC3(a.j(0)), toSection(a.s(1)), a.z(2))); });
        add("interior", 1, [](const Args& a) { return S(m::interior<Z>(a.z(0))); });
        add("boundary", 1, [](const Args& a) { return S(m::boundary<Z>(a.z(0))); });
        add("dimensional_boundary", 1, [](const Args& a) { auto v = a.v(0); return S(m::dimensional_boundary(seq(v))); });
        // T-TAC-04 / 05 / 06
        add("concentric_layer", 1, [](const Args& a) { return S(m::concentric_layer<Z>(a.z(0))); });
        add("layer_of", 2, [](const Args& a) { return S(m::layer_of<Z>(a.z(0), toC3(a.j(1)))); });
        add("recursive_growth", 2, [](const Args& a) { return S(m::recursive_growth<Z>(a.z(0), a.z(1))); });
        add("central_symmetry", 3, [](const Args& a) { return S(m::central_symmetry<Z>(a.z(0), a.z(1), a.z(2))); });
        add("center", 2, [](const Args& a) { return Opt(m::center<Z>(a.z(0), a.z(1))); });
        // T-TAC-09 / 10
        add("cube_to_torus", 2, [](const Args& a) { return C2(ex::cube_to_torus(a.z(0), toC3(a.j(1)))); });
        add("torus_to_cube", 2, [](const Args& a) { return C3(ex::torus_to_cube(a.z(0), toC2(a.j(1)))); });
        add("orbital_closure", 2, [](const Args& a) {
            auto o = m::orbital_closure<Z>(a.z(0), a.z(1));
            return J(Obj{{"number_of_orbits", S(o.number_of_orbits)}, {"orbit_length", S(o.orbit_length)}});
        });
        // T-TAC-07 / 08
        add("row_residue", 5, [](const Args& a) { return S(m::row_residue<Z>(a.z(0), a.z(1), a.z(2), a.z(3), a.z(4))); });
        add("row_occupation", 5, [](const Args& a) { return S(m::row_occupation<Z>(a.z(0), a.z(1), a.z(2), a.z(3), a.z(4))); });
        add("orientation", 3, [](const Args& a) {
            auto o = m::orientation<Z>(a.z(0), a.z(1), a.z(2));
            return J(Obj{{"b", S(o.b)}, {"b_squared", S(o.b_squared)}, {"rhs", S(o.rhs)}});
        });
        // T-TAC-11 .. 15
        add("primorial", 1, [](const Args& a) { auto v = a.v(0); return S(m::primorial(seq(v))); });
        add("factorial_period", 2, [](const Args& a) { auto v = a.v(1); return S(m::factorial_period(a.z(0), seq(v))); });
        add("family_member", 3, [](const Args& a) { auto v = a.v(2); return Bo(m::family_member(a.z(0), a.z(1), seq(v))); });
        add("multiples", 3, [](const Args& a) { return S(m::multiples<Z>(a.z(0), a.z(1), a.z(2))); });
        add("primorial_projection", 3, [](const Args& a) { return S(m::primorial_projection<Z>(a.z(0), a.z(1), a.z(2))); });
        add("residual_occupation", 1, [](const Args& a) { auto v = a.v(0); return S(m::residual_occupation(seq(v))); });
        add("residual_density", 1, [](const Args& a) { auto v = a.v(0); return Q(m::residual_density(seq(v))); });
        add("intersection_modulus", 1, [](const Args& a) { auto v = a.v(0); return S(m::intersection_modulus(seq(v))); });
        add("modular_intersection", 2, [](const Args& a) { auto v = a.v(1); return Bo(m::modular_intersection(a.z(0), seq(v))); });
        add("modular_inverse", 2, [](const Args& a) { return Opt(m::modular_inverse<Z>(a.z(0), a.z(1))); });
        add("intersection_occupation", 3, [](const Args& a) { auto v = a.v(2); return S(m::intersection_occupation(a.z(0), a.z(1), seq(v))); });
        // T-TAC-16 / 17 / 18 / 19 / 20
        add("section_incidence", 6, [](const Args& a) { return Bo(m::section_incidence<Z>(a.z(0), a.z(1), a.z(2), a.z(3), a.z(4), a.z(5))); });
        add("section_residue", 5, [](const Args& a) { return Opt(m::section_residue<Z>(a.z(0), a.z(1), a.z(2), a.z(3), a.z(4))); });
        add("section_solution", 5, [](const Args& a) {
            auto s = m::section_solution<Z>(a.z(0), a.z(1), a.z(2), a.z(3), a.z(4));
            const char* k = s.kind == m::SectionKind::none ? "none" : s.kind == m::SectionKind::all ? "all" : "residue";
            return J(Obj{{"kind", J(k)}, {"residue", Opt(s.residue)}});
        });
        add("divisor_occupation", 3, [](const Args& a) { return S(m::divisor_occupation<Z>(a.z(0), a.z(1), a.z(2))); });
        add("hereditary_annulment", 3, [](const Args& a) { return Bo(m::hereditary_annulment<Z>(a.z(0), a.z(1), a.z(2))); });
        add("hereditary_bound", 4, [](const Args& a) { return Bo(m::hereditary_bound<Z>(a.z(0), a.z(1), a.z(2), a.z(3))); });
        add("mobius_branch", 6, [](const Args& a) {
            auto v = a.v(2);
            return S(m::mobius_branch(a.z(0), a.z(1), seq(v), physical_index(a.z(3)), a.z(4), a.b(5)));
        });
        add("mobius_occupation", 3, [](const Args& a) { auto v = a.v(2); return S(m::mobius_occupation(a.z(0), a.z(1), seq(v))); });
        add("reduce_state", 4, [](const Args& a) {
            auto s = m::reduce_state<Z>(a.z(0), a.z(1), a.z(2), physical_index(a.z(3)));
            return J(Obj{{"i", N(s.i)}, {"A", S(s.A)}, {"B", S(s.B)}});
        });
        add("structural_recurrence", 2, [](const Args& a) { auto v = a.v(0); return S(m::structural_recurrence(seq(v), toRS(a.j(1)))); });
        add("structural_recurrence_consolidated", 2, [](const Args& a) { auto v = a.v(0); return S(m::structural_recurrence_consolidated(seq(v), toRS(a.j(1)))); });
        add("reduced_occupation", 3, [](const Args& a) { auto v = a.v(2); return S(m::reduced_occupation(a.z(0), a.z(1), seq(v))); });
        add("reduced_occupation_consolidated", 3, [](const Args& a) { auto v = a.v(2); return S(m::reduced_occupation_consolidated(a.z(0), a.z(1), seq(v))); });
        add("family_occupation", 4, [](const Args& a) { auto v = a.v(3); return S(m::family_occupation(a.z(0), a.z(1), a.z(2), seq(v))); });
        add("equivalent", 2, [](const Args& a) { return Bo(m::equivalent(toRS(a.j(0)), toRS(a.j(1)))); });
        // T-TAC-21 (cycles, partitions, geometry)
        add("extend", 3, [](const Args& a) { return EX(m::extend<Z>(a.z(0), a.z(1), a.z(2))); });
        add("recover", 3, [](const Args& a) { return S(m::recover<Z>(a.z(0), a.z(1), toEX(a.j(2)))); });
        add("cycle_interval", 3, [](const Args& a) { return IV(m::cycle_interval<Z>(a.z(0), a.z(1), a.z(2))); });
        add("modular_conservation", 2, [](const Args& a) { return Bo(m::modular_conservation<Z>(a.z(0), a.z(1))); });
        add("cycle_period", 2, [](const Args& a) { return S(m::cycle_period<Z>(a.z(0), a.z(1))); });
        add("resize", 4, [](const Args& a) { return EX(m::resize<Z>(a.z(0), a.z(1), a.z(2), toEX(a.j(3)))); });
        add("partition", 4, [](const Args& a) { return IV(ex::partition(a.z(0), a.z(1), a.z(2), a.z(3))); });
        add("partition_index", 4, [](const Args& a) { return S(ex::partition_index(a.z(0), a.z(1), a.z(2), a.z(3))); });
        add("refine", 3, [](const Args& a) { return IV(ex::refine(toIV(a.j(0)), a.z(1), a.z(2))); });
        add("extended_geometry", 3, [](const Args& a) {
            auto g = m::extended_geometry<Z>(a.z(0), a.z(1), a.z(2));
            return J(Obj{{"cycle", S(g.cycle)}, {"cube", C3(g.cube)}, {"torus", C2(g.torus)}});
        });
        add("index_bits", 1, [](const Args& a) { return S(m::index_bits<Z>(a.z(0))); });
        add("planar_address", 3, [](const Args& a) { return EX(m::planar_address<Z>(a.z(0), a.z(1), a.z(2))); });
        add("common_positions", 2, [](const Args& a) { return S(m::common_positions<Z>(a.z(0), a.z(1))); });
        add("conserved_residues", 3, [](const Args& a) { return S(m::conserved_residues<Z>(a.z(0), a.z(1), a.z(2))); });
        add("modular_reduction", 4, [](const Args& a) { return S(m::modular_reduction<Z>(a.z(0), a.z(1), a.z(2), a.z(3))); });
        add("periodic_occupation", 2, [](const Args& a) { auto v = a.v(1); return S(m::periodic_occupation(a.z(0), seq(v))); });
        add("joint_period", 1, [](const Args& a) { auto v = a.v(0); return S(m::joint_period(seq(v))); });
        add("minimum_joint_cycle", 2, [](const Args& a) { auto v = a.v(1); return S(m::minimum_joint_cycle(a.z(0), seq(v))); });
        add("minimum_maximum_multiplicity", 2, [](const Args& a) { return S(m::minimum_maximum_multiplicity<Z>(a.z(0), a.z(1))); });
        add("family_density", 2, [](const Args& a) { auto v = a.v(1); return Q(m::family_density(a.z(0), seq(v))); });
        add("family_period_conserved", 4, [](const Args& a) { auto v = a.v(3); return Bo(m::family_period_conserved(a.z(0), a.z(1), a.z(2), seq(v))); });
        add("residual_update", 2, [](const Args& a) { return Q(m::residual_update<Z>(toQ(a.j(0)), a.z(1))); });
        // T-TAC-22 (representation)
        add("compact_volume", 4, [](const Args& a) { return S(m::compact_volume<Z>(a.z(0), a.z(1), a.z(2), a.z(3))); });
        // T-TAC-22.9. Request includes the ancestral side B.
        add("zoom_axis", 3, [](const Args& a) {
            return IV(ex::zoom_axis(toIV(a.j(0)),a.z(1),a.z(2)));
        });
        add("zoom", 4, [](const Args& a) {
            auto r=toWindow(a.j(1));
            m::validate_window(a.z(0),r);
            return W3(ex::zoom(r,a.z(2),toC3(a.j(3))));
        });
        add("normalized_center", 2, [](const Args& a) { return Q(m::normalized_center<Z>(a.z(0), a.z(1))); });
        add("virtual_center", 4, [](const Args& a) { return Q(m::virtual_center<Z>(a.z(0), a.z(1), a.z(2), a.z(3))); });
        add("normalized_address", 3, [](const Args& a) { return Q(m::normalized_address<Z>(a.z(0), a.z(1), a.z(2))); });
        add("consolidate", 1, [](const Args& a) {
            std::vector<m::Occupation<Z>> regions;
            for (const auto& x : a.j(0).list()) regions.push_back({toZ(x["occupied"]), toZ(x["capacity"])});
            auto c = m::consolidate(m::SpanSequence<m::Occupation<Z>>{std::span<const m::Occupation<Z>>(regions)});
            return J(Obj{{"occupied", S(c.occupied)}, {"capacity", S(c.capacity)}});
        });
        add("quantize", 3, [](const Args& a) { return S(m::quantize<Z>(a.z(0), a.z(1), a.z(2))); });
        add("differential_region", 4, [](const Args& a) {
            auto d = m::differential_region<Z>(a.z(0), a.z(1), a.z(2), a.z(3));
            return J(Obj{{"conserved", S(d.conserved)}, {"entering", S(d.entering)}, {"leaving", S(d.leaving)}});
        });
        add("changed_positions", 2, [](const Args& a) {
            auto x = a.v(0), y = a.v(1);
            return S(m::changed_positions<Z>(seq(x), seq(y)));
        });
        add("navigation_time", 5, [](const Args& a) { return Q(m::navigation_time<Z>(a.z(0), a.z(1), a.z(2), a.z(3), a.z(4))); });
        add("information_volume", 3, [](const Args& a) { return S(m::information_volume<Z>(a.z(0), a.z(1), a.z(2))); });
        add("information_flow", 4, [](const Args& a) { return Q(m::information_flow<Z>(a.z(0), a.z(1), a.z(2), toQ(a.j(3)))); });
        add("transfer_lower_bound", 2, [](const Args& a) { return Q(m::transfer_lower_bound<Z>(a.z(0), toQ(a.j(1)))); });
        add("manifestation_latency", 2, [](const Args& a) { return S(m::manifestation_latency<Z>(a.z(0), a.z(1))); });
        // T-TAC-23 / 24
        add("recover_cube", 4, [](const Args& a) { return S(ex::recover_cube(a.z(0), a.z(1), a.z(2), toC3(a.j(3)))); });
        add("recover_torus", 4, [](const Args& a) { return S(ex::recover_torus(a.z(0), a.z(1), a.z(2), toC2(a.j(3)))); });
        add("identity_conserved", 3, [](const Args& a) { return Bo(ex::identity_conserved(a.z(0), a.z(1), a.z(2))); });
        // T-TAC-24 with T-TAC's own bijections: kinds "address" | "cube" | "torus".
        add("relational_transport", 5, [](const Args& a) {
            const Z L = a.z(0), B = a.z(1); const std::string from = a.s(2), to = a.s(3);
            return m::relational_transport(a.j(4),
                [&](const J& v) { return repToAddress(L, B, from, v); },
                [&](const Z& n) { return repFromAddress(L, B, to, n); });
        });
        add("transport_relation", 5, [](const Args& a) {
            const Z L = a.z(0), B = a.z(1); const std::string from = a.s(2), to = a.s(3);
            Arr out;
            m::transport_relation(JsonSequence{a.j(4).list()},
                [&](const J& v) { return repToAddress(L, B, from, v); },
                [&](const Z& n) { return repFromAddress(L, B, to, n); },
                [&](const J& v) { out.push_back(v); });
            return J(out);
        });
        add("representational_equivalence", 5, [](const Args& a) {
            const Z L = a.z(0), B = a.z(1); const std::string kind = a.s(2);
            return Bo(m::representational_equivalence(a.z(3), a.z(4),
                [&](const Z& n) { return repFromAddress(L, B, kind, n).dump(); }));
        });
        add("encoding_conservation", 4, [](const Args& a) {
            const Z L = a.z(0), B = a.z(1); const std::string kind = a.s(2);
            return Bo(m::encoding_conservation(a.z(3),
                [&](const Z& n) { return repFromAddress(L, B, kind, n); },
                [&](const J& v) { return repToAddress(L, B, kind, v); }));
        });
        // Laboratorio: largest b with b^m inside the index domain of the sieve (uint32).
        add("lab_limits", 1, [](const Args& a) {
            const Z mm = a.z(0);
            m::require(mm >= 1);
            Z lo = 1, hi = Z(std::numeric_limits<std::uint32_t>::max());
            while (lo < hi) {
                Z mid = (lo + hi + 1) / 2;
                if (m::power<Z>(mid, mm) <= Z(std::numeric_limits<std::uint32_t>::max())) lo = mid; else hi = mid - 1;
            }
            return J(Obj{{"AMAX", S(lo - 1)}, {"BMAX", S(lo)}});
        });
        // Counting view of the T-TAC-18 expansion: result and number of terms.
        add("mobius_terms", 3, [](const Args& a) {
            auto v = a.v(2);
            CountingStore store;
            Z value = m::mobius_occupation(a.z(0), a.z(1), seq(v), store);
            return J(Obj{{"value", S(value)}, {"terms", N(store.pushes)}});
        });
        return r;
    }();
    return t;
}

std::string ok(const J& result) { return J(Obj{{"ok", J(true)}, {"result", result}}).dump(); }
std::string fail(const std::string& why) { return J(Obj{{"ok", J(false)}, {"error", J(why)}}).dump(); }

}  // namespace

extern "C" const char* ttac_functions() {
    static thread_local std::string result;
    Arr names;
    for (const auto& [k, _] : table()) names.push_back(J(k));
    result = J(names).dump();
    return result.c_str();
}

// Coupling integrity only: T-TAC does not run decoupled from CORE (fail closed). CORE does
// not authorize or veto any mathematical operation; it administers how the work executes.
static bool coupled() {
    try {
        return w::Reader(adapter_request("acoplamiento", "{}")).parse()["estado"].str() == "ACOPLADO";
    } catch (...) {
        return false;
    }
}
static const char* denied() {
    static thread_local std::string result;
    result = fail("T-TAC: acoplamiento con CORE roto");
    return result.c_str();
}
static const char* call_run(const char* name, const char* args_json);
extern "C" const char* ttac_call(const char* name, const char* args_json) {
    if (!coupled()) return denied();
    return call_run(name, args_json);
}
static const char* call_run(const char* name, const char* args_json) {
    static thread_local std::string result;
    try {
        auto it = table().find(name ? name : "");
        if (it == table().end()) throw std::invalid_argument("T-TAC: función desconocida");
        J args = w::Reader(args_json ? args_json : "[]").parse();
        result = ok(it->second(args.list()));
    } catch (const std::exception& e) {
        result = fail(e.what());
    } catch (...) {
        result = fail("T-TAC: entrada o ejecución rechazada");
    }
    return result.c_str();
}

// ── Laboratorio: domain [a^m, b^m), families D(q) = {composite n : spf(n)=q} ──
// Direct enumeration (sieve) is the independent instrument; O_tc and O_mob are the
// T-TAC functions family_occupation (T-TAC-12/20) and mobius_occupation (T-TAC-18).
namespace {
std::vector<std::uint32_t> lab_spf, lab_primes;
}
static const char* lab_run(const char* a_s, const char* b_s, const char* m_s);
extern "C" const char* ttac_lab(const char* a_s, const char* b_s, const char* m_s) {
    if (!coupled()) return denied();
    return lab_run(a_s, b_s, m_s);
}
static const char* lab_run(const char* a_s, const char* b_s, const char* m_s) {
    static thread_local std::string result;
    try {
        Z a = toZ(J(std::string(a_s ? a_s : ""))), b = toZ(J(std::string(b_s ? b_s : ""))), mm = toZ(J(std::string(m_s ? m_s : "")));
        m::require(a >= 1 && b > a && mm >= 1);
        const Z loZ = m::power<Z>(a, mm), hiZ = m::power<Z>(b, mm);
        m::require(hiZ <= Z(std::numeric_limits<std::uint32_t>::max()));
        const std::uint64_t lo = loZ.get_ui(), hi = hiZ.get_ui();
        lab_spf.assign(hi, 0);
        for (std::uint64_t i = 2; i < hi; ++i)
            if (lab_spf[i] == 0) {
                lab_spf[i] = static_cast<std::uint32_t>(i);
                if (i * i < hi) for (std::uint64_t j = i * i; j < hi; j += i) if (lab_spf[j] == 0) lab_spf[j] = static_cast<std::uint32_t>(i);
            }
        struct Om { std::uint64_t two = 0, three = 0, more = 0, max = 0; };
        std::map<std::uint64_t, std::uint64_t> direct;
        std::map<std::uint64_t, std::vector<std::uint64_t>> ex;
        std::map<std::uint64_t, Om> omega;
        lab_primes.clear();
        std::uint64_t O = 0;
        for (std::uint64_t x = lo; x < hi; ++x) {
            if (x==1) continue;
            const std::uint64_t q0 = lab_spf[x];
            if (q0 == x) { lab_primes.push_back(static_cast<std::uint32_t>(x)); continue; }
            ++direct[q0]; ++O;
            auto& e = ex[q0]; if (e.size() < 8) e.push_back(x);
            std::uint64_t om = 0, y = x;
            while (y > 1) { y /= lab_spf[y]; ++om; }
            auto& o = omega[q0];
            if (om == 2) ++o.two; else if (om == 3) ++o.three; else ++o.more;
            if (om > o.max) o.max = om;
        }
        std::vector<Z> pr;
        for (std::uint64_t i = 2; i * i < hi; ++i) if (lab_spf[i] == i) pr.push_back(Z(static_cast<unsigned long>(i)));
        const Z K = hiZ - loZ;
        Arr cao; Z O_tc = 0, O_mob = 0; bool allOk = true;
        for (std::size_t idx = 0; idx < pr.size(); ++idx) {
            const Z& q = pr[idx];
            const std::span<const Z> before(pr.data(), idx);
            const Seq prev{before};
            const Z Lq = std::max<Z>(q, m::ceil_div<Z>(loZ, q));
            const Z Uq = m::floor_div<Z>(hiZ - 1, q);
            const Z tc = m::family_occupation(q, loZ, Z(hiZ - 1), prev);
            CountingStore store;
            const Z mob = m::mobius_occupation(Lq, Uq, prev, store);
            const std::uint64_t qn = q.get_ui();
            const std::uint64_t dv = direct.count(qn) ? direct[qn] : 0;
            const bool good = (tc == Z(static_cast<unsigned long>(dv))) && (mob == Z(static_cast<unsigned long>(dv)));
            if (!good) allOk = false;
            Z pp = 1; std::size_t maxOmBound = 0;
            while (pp <= (hiZ - 1) / q) { pp *= q; ++maxOmBound; }
            Obj row{{"q", N(qn)}, {"q2", S(m::power<Z>(q, Z(2)))}, {"L", S(Lq)}, {"U", S(Uq)}, {"tc", S(tc)}, {"mob", S(mob)}, {"dir", N(dv)},
                    {"terms", N(Uq >= Lq ? store.pushes : 0)}, {"ok", Bo(good)}, {"maxOmBound", N(maxOmBound)}, {"omActual", J()}};
            if (omega.count(qn)) {
                const auto& o = omega[qn];
                row["omActual"] = J(Obj{{"two", N(o.two)}, {"three", N(o.three)}, {"more", N(o.more)}, {"max", N(o.max)}});
            }
            cao.push_back(J(row));
            O_tc += tc; O_mob += mob;
        }
        Obj dir, exo, omo;
        for (auto& [q, c] : direct) dir[std::to_string(q)] = N(c);
        for (auto& [q, v] : ex) { Arr arr; for (auto x : v) arr.push_back(N(x)); exo[std::to_string(q)] = J(arr); }
        for (auto& [q, o] : omega) omo[std::to_string(q)] = J(Obj{{"two", N(o.two)}, {"three", N(o.three)}, {"more", N(o.more)}, {"max", N(o.max)}});
        const Z Oz(static_cast<unsigned long>(O)), A(static_cast<unsigned long>(lab_primes.size()));
        const Z unit = lo==1 ? 1 : 0;
        const Z A_rec = K - unit - O_tc;
        result = J(Obj{{"ok", J(true)}, {"a", S(a)}, {"b", S(b)}, {"m", S(mm)}, {"lo", S(loZ)}, {"hi", S(hiZ)}, {"K", S(K)},
                       {"direct", J(dir)}, {"ex", J(exo)}, {"omegaCount", J(omo)}, {"O", S(Oz)}, {"O_tc", S(O_tc)}, {"O_mob", S(O_mob)},
                       {"unit", S(unit)}, {"A", S(A)}, {"A_rec", S(A_rec)}, {"cao", J(cao)},
                       {"caoOk", Bo(allOk && O_tc == Oz && O_mob == Oz)}, {"conserv", Bo(K == Oz + A + unit && A_rec == A)}}).dump();
    } catch (const std::exception& e) {
        result = fail(e.what());
    } catch (...) {
        result = fail("T-TAC: entrada o ejecución rechazada");
    }
    return result.c_str();
}
extern "C" const void* ttac_lab_ptr(int which) { return which == 0 ? static_cast<const void*>(lab_spf.data()) : static_cast<const void*>(lab_primes.data()); }
extern "C" unsigned long ttac_lab_len(int which) { return which == 0 ? lab_spf.size() : lab_primes.size(); }

// ── CORE: the only door is the universal adapter. T-TAC declares its own demand. ──

static const char* scene_run(const char* l, const char* b, const char* p, unsigned resolution, const char* mode);
// Reserve the CAS state and consolidation separately from visual transport.
// Streaming mode does not allocate a B-wide index or a sieve base.
extern "C" const char* ttac_cell_demand(const char* l,const char* b,const char* p,const char* mode) {
    static thread_local std::string result;
    try {
        if(!coupled())throw std::runtime_error("T-TAC: CORE sin respuesta");
        Z L=toZ(J(std::string(l?l:""))),B=toZ(J(std::string(b?b:"")));
        m::require(B>0);
        (void)p;(void)mode;
        struct Accumulators {double mult,fam,pr,co;};
        constexpr size_t state=sizeof(Accumulators);
        // Budget for the wire record and its parsed form, independent of S and J.
        // Numeric text grows with the actual GMP operands.
        const Z upper=L+m::cube(B);
        const auto digits=std::max(L.get_str().size(),upper.get_str().size());
        // Address, bounds, capacity, toroidal coordinates, count, rational density.
        struct ExactFields {
            J address, xlo, xhi, ylo, yhi, zlo, zhi, capacity, u, v, occupied, num, den;
        };
        struct VisualFields {double cube[3],torus[3],intensity; int flag;};
        constexpr auto fields=sizeof(ExactFields)/sizeof(J);
        const size_t record=sizeof(Obj)+sizeof(ExactFields)+fields*digits+sizeof(VisualFields);
        const size_t transport=record+record; // Worker and page
        result=J(Obj{{"ok",Bo(true)},{"estado",N(state)},{"copia",N(state)},
            {"bytes_celda",N(state+state+transport)},{"bytes_fijo",N(0)},
            {"dimension",S(B)}}).dump();
    }catch(const std::exception& e){result=fail(e.what());}
    return result.c_str();
}
extern "C" const char* ttac_core(const char* op, const char* demand) {
    static thread_local std::string result;
    try {
        result = adapter_request(op ? op : "", demand ? demand : "");
    } catch (const std::exception& e) {
        result = fail(e.what());
    } catch (...) {
        result = fail("T-TAC: CORE no respondió");
    }
    return result.c_str();
}

// ── Scene (existing contract). Graphic projection stays a rendering concern. ──
extern "C" const char* ttac_scene(const char* l, const char* b, const char* p, unsigned resolution, const char* mode) {
    if (!coupled()) return denied();
    return scene_run(l, b, p, resolution, mode);
}
static const char* scene_run(const char* l, const char* b, const char* p, unsigned resolution, const char* mode) {
    static thread_local std::string result;
    try {
        Z L = toZ(J(std::string(l ? l : ""))), B = toZ(J(std::string(b ? b : ""))), P = toZ(J(std::string(p ? p : ""))), G = resolution;
        m::require(B > 0 && G > 0);
        // Legacy mode strings retain cycle zero and the entire cube.
        // JSON mode also carries an exact observation window or target.
        std::string kind=mode?mode:"";
        Z k=0,level=3;
        ex::Interval axis{0,B};
        ex::Window3 r{axis,axis,axis};
        std::optional<Z> target,focus;
        if(kind.starts_with("{")) {
            const J opt=w::Reader(kind).parse();
            kind=opt["mode"].str();
            if(kind=="co"&&!opt["j"].null())level=toZ(opt["j"]);
            if(!opt["cycle"].null()) k=toZ(opt["cycle"]);
            if(!opt["window"].null()) r=toWindow(opt["window"]);
            if(!opt["target"].null()) target=toZ(opt["target"]);
            if(!opt["focus"].null()) focus=toZ(opt["focus"]);
        }
        m::require(k>=0);
        m::require(kind=="st"||kind=="mult"||kind=="fam"||kind=="co"||kind=="pr");
        if(kind=="mult" || kind=="fam")m::require(P>=2);
        auto prime=[](const Z& n){return experiment::auditor::incidencia_pinza(experiment::auditor::Z(n));};
        std::vector<Z> previous;
        if(kind=="fam" || kind=="co"){
            if(kind=="fam" && !prime(P))throw std::invalid_argument("La familia requiere p primo");
            m::require(level>=1);
            for(Z q=2;kind=="fam"?q<P:Z(previous.size())<level;++q)
                if(prime(q))previous.push_back(q);
        }
        m::validate_window(B,r);
        if(target) {
            auto a=ex::geometry(L,B,*target);
            k=a.cycle;
            r=ex::zoom(r,G,a.cube);
        }
        const Z dx=r.x.cardinality(),dy=r.y.cardinality(),dz=r.z.cardinality();
        const Z scale=std::max({dx,dy,dz});
        const Z gx=std::min(G,dx),gy=std::min(G,dy),gz=std::min(G,dz);
        const bool individual=G>=scale;
        const Z anchor=ex::recover_cube(L,B,k,{r.x.lower,r.y.lower,r.z.lower});
        if(focus){
            const auto geo=ex::geometry(L,B,*focus);
            const auto inside=[](const auto& a,const Z& n){return a.lower<=n && n<a.upper;};
            m::require(geo.cycle==k && inside(r.x,geo.cube.x) &&
                       inside(r.y,geo.cube.y) && inside(r.z,geo.cube.z));
        }
        const Z identity=focus.value_or(target.value_or(anchor));
        const auto hash=experiment::auditor::sha256_decimal(experiment::auditor::Z(identity));
        Obj meta{{"ok",Bo(true)},{"window",W3(r)},{"cycle",S(k)},{"volume",S(m::cube(B))},
                 {"G",N(std::min(G,scale).get_ui())},{"individual",Bo(individual)},
                 {"capacity",S(m::window_capacity(r))},{"identity",S(identity)},{"sha256_N",J(hash)}};
        Z total=0;
        std::ostringstream o;
        o.imbue(std::locale::classic());
        o<<"{\"cells\":[";
        auto ratio=[](Z a,Z b){return mpq_class(a,b).get_d();};
        bool first=true;
        for(unsigned z=0;z<gz.get_ui();++z)
        for(unsigned y=0;y<gy.get_ui();++y)
        for(unsigned x=0;x<gx.get_ui();++x){
            ex::Window3 h{ex::refine(r.x,gx,x),ex::refine(r.y,gy,y),ex::refine(r.z,gz,z)};
            const auto& X=h.x;const auto& Y=h.y;const auto& T=h.z;
            ex::Coordinate3 point{X.lower,Y.lower,T.lower};
            Z n=ex::recover_cube(L,B,k,point);
            auto lo=ex::cube_to_torus(B,point);
            auto hi=ex::cube_to_torus(B,{X.upper-1,Y.upper-1,T.upper-1});
            Obj cell{{"n",S(n)},{"window",W3(h)},{"capacity",S(m::window_capacity(h))},
                     {"torus",C2(lo)}};
            int flag=0; double intensity=0;
            if(kind!="st"){
                auto occ=m::window_incidence<Z>(L,B,k,h,kind,P,previous,prime);
                total+=occ.occupied;
                cell["occupied"]=S(occ.occupied);
                cell["density"]=Q(occ.density());
                intensity=ratio(occ.occupied,occ.capacity);
                flag=occ.occupied==0?2:(occ.capacity==occ.occupied?4:3);
            }
            if(!first)o<<',';
            first=false;
            auto row=J(cell).dump();row.pop_back();
            auto center=[&](const ex::Interval& a,const ex::Interval& base){
                return ratio(a.lower+a.upper-base.lower-base.upper,scale);
            };
            double u=ratio(lo.u+hi.u+1,2*B), v=ratio(lo.v+hi.v+1,2*B*B);
            double t=2*std::numbers::pi*u,f=2*std::numbers::pi*v,wr=2.1+.55*std::cos(f);
            o<<row<<std::setprecision(17)<<",\"c\":["<<center(X,r.x)<<','<<center(Y,r.y)<<','<<center(T,r.z)
             <<"],\"t\":["<<wr*std::cos(t)<<','<<.55*std::sin(f)<<','<<wr*std::sin(t)
             <<"],\"intensity\":"<<intensity<<",\"flag\":"<<flag<<"}";
        }
        if(kind!="st"){
            m::Occupation<Z> aggregate{total,m::window_capacity(r)};
            meta["occupied"]=S(total);
            meta["density"]=Q(aggregate.density());
        }
        o<<"],"<<J(meta).dump().substr(1);result=o.str();
    } catch(const std::exception& e){ result=fail(e.what()); }
      catch(...){ result=fail("T-TAC: escena rechazada"); }
    return result.c_str();
}
