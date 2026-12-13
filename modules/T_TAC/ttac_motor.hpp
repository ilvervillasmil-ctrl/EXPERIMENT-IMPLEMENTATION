#pragma once
// SPARTACO — T-TAC — Ilver Villasmil
// modules/T_TAC/ttac_motor.hpp
// Z: dominio entero exacto; proveedores externos.
#include <algorithm>
#include <array>
#include <cstddef>
#include <functional>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>
namespace spartaco::t_tac::ttac_motor {
inline void require(bool condition)
{
    if (!condition)
        throw std::domain_error("T-TAC: invalid mathematical premise");
}

template<class Z>
Z abs(Z a)
{
    return a < Z(0) ? Z(-a) : a;
}

// División euclidiana: b > 0.
template<class Z>
Z floor_div(Z a, Z b)
{
    require(b > Z(0));

    Z q = a / b;
    Z r = a % b;

    if (r < Z(0))
        --q;

    return q;
}

template<class Z>
Z ceil_div(Z a, Z b)
{
    return -floor_div<Z>(Z(-a), b);
}

template<class Z>
Z mod(Z a, Z m)
{
    require(m > Z(0));

    Z r = a % m;

    if (r < Z(0))
        r += m;

    return r;
}

template<class Z>
Z gcd(Z a, Z b)
{
    a = abs<Z>(a);
    b = abs<Z>(b);

    while (b != Z(0)) {
        Z r = a % b;
        a = b;
        b = r;
    }

    return a;
}

template<class Z>
Z lcm(Z a, Z b)
{
    if (a == Z(0) || b == Z(0))
        return Z(0);

    return abs<Z>((a / gcd<Z>(a, b)) * b);
}

template<class Z>
Z power(Z base, Z exponent)
{
    require(exponent >= Z(0));

    Z result = 1;

    while (exponent > Z(0)) {
        if (exponent % Z(2) != Z(0))
            result *= base;

        exponent /= Z(2);

        if (exponent != Z(0))
            base *= base;
    }

    return result;
}

template<class Z>
Z cube(Z b)
{
    return b * b * b;
}

// Fracción exacta normalizada.
template<class Z>
struct Rational {
    Z numerator;
    Z denominator;

    Rational(Z n, Z d)
        : numerator(n), denominator(d)
    {
        require(d != Z(0));

        if (denominator < Z(0)) {
            numerator = -numerator;
            denominator = -denominator;
        }

        Z g = gcd<Z>(numerator, denominator);

        numerator /= g;
        denominator /= g;
    }
};

template<class Z>
struct Coordinate3 {
    Z x;
    Z y;
    Z z;
};

template<class Z>
struct Coordinate2 {
    Z u;
    Z v;
};

// T-TAC-01
// n = L + x + By + B²z.
template<class Z>
Z address(Z L, Z B, Coordinate3<Z> c)
{
    require(B > Z(0));

    require(c.x >= Z(0) && c.x < B);
    require(c.y >= Z(0) && c.y < B);
    require(c.z >= Z(0) && c.z < B);

    return L + c.x + B*c.y + B*B*c.z;
}

template<class Z>
Coordinate3<Z> coordinates(Z L, Z B, Z n)
{
    require(B > Z(0));

    Z r = n - L;

    require(r >= Z(0) && r < cube(B));

    return {
        mod(r, B),
        mod<Z>(r/B, B),
        r/(B*B)
    };
}

// T-TAC-01 — Generalización dimensional.
// M = product(B_i).
template<class Z>
Z dimensional_capacity(std::span<const Z> bases)
{
    require(!bases.empty());

    Z M = 1;

    for (const Z& B : bases) {
        require(B > Z(0));
        M *= B;
    }

    return M;
}

// n = L + kM + sum(x_i*w_i).
template<class Z>
Z dimensional_address(
    Z L,
    Z k,
    std::span<const Z> bases,
    std::span<const Z> coordinates)
{
    require(!bases.empty());
    require(bases.size() == coordinates.size());
    require(k >= Z(0));

    Z r = 0;
    Z w = 1;

    for (std::size_t i = 0; i < bases.size(); ++i) {
        require(bases[i] > Z(0));
        require(coordinates[i] >= Z(0));
        require(coordinates[i] < bases[i]);

        r += coordinates[i]*w;
        w *= bases[i];
    }

    return L + k*w + r;
}

template<class Z>
struct DimensionalPosition {
    Z cycle;
    std::vector<Z> coordinates;
};

template<class Z>
DimensionalPosition<Z> dimensional_inverse(
    Z L,
    Z n,
    std::span<const Z> bases)
{
    require(n >= L);

    Z M = dimensional_capacity(bases);
    Z s = n - L;

    DimensionalPosition<Z> result{
        s/M,
        {}
    };

    Z r = mod(s, M);

    for (const Z& B : bases) {
        result.coordinates.push_back(mod(r, B));
        r /= B;
    }

    return result;
}

// T-TAC-02
// Cada sección cúbica elemental contiene B² posiciones.
template<class Z>
Z section_cardinality(Z B)
{
    require(B > Z(0));
    return B*B;
}

enum class Section {
    x, y, z, xy, xz, yz
};

template<class Z>
bool in_section(
    Coordinate3<Z> c,
    Section section,
    Z value)
{
    switch (section) {
        case Section::x:  return c.x == value;
        case Section::y:  return c.y == value;
        case Section::z:  return c.z == value;
        case Section::xy: return c.x == c.y;
        case Section::xz: return c.x == c.z;
        case Section::yz: return c.y == c.z;
    }

    return false;
}

// T-TAC-03
// S(B) = B³ - max(B-2,0)³.
template<class Z>
Z interior(Z B)
{
    require(B > Z(0));

    if (B <= Z(2))
        return Z(0);

    return cube<Z>(B-Z(2));
}

template<class Z>
Z boundary(Z B)
{
    return cube(B) - interior(B);
}

// Generalización a dimensiones arbitrarias.
template<class Z>
Z dimensional_boundary(std::span<const Z> bases)
{
    Z total = dimensional_capacity(bases);
    Z inner = 1;

    for (const Z& B : bases) {
        if (B <= Z(2))
            return total;

        inner *= B-Z(2);
    }

    return total-inner;
}

// T-TAC-04
// S_0 = 1; S_k = 24k²+2.
template<class Z>
Z concentric_layer(Z k)
{
    require(k >= Z(0));

    if (k == Z(0))
        return Z(1);

    return Z(24)*k*k + Z(2);
}

template<class Z>
Z layer_of(Z B, Coordinate3<Z> c)
{
    require(B > Z(0));
    require(mod(B, Z(2)) == Z(1));

    require(c.x >= Z(0) && c.x < B);
    require(c.y >= Z(0) && c.y < B);
    require(c.z >= Z(0) && c.z < B);

    Z r = (B-Z(1))/Z(2);

    return std::max({
        abs<Z>(c.x-r),
        abs<Z>(c.y-r),
        abs<Z>(c.z-r)
    });
}

// T-TAC-05
// B_k = p^(3^k).
template<class Z>
Z recursive_growth(Z p, Z k)
{
    require(p >= Z(2));
    require(k >= Z(0));

    return power(p, power(Z(3), k));
}

// T-TAC-06
// n' = 2L + B³ - 1 - n.
template<class Z>
Z central_symmetry(Z L, Z B, Z n)
{
    require(B > Z(0));
    require(n >= L && n < L+cube(B));

    return Z(2)*L + cube(B) - Z(1) - n;
}

template<class Z>
std::optional<Z> center(Z L, Z B)
{
    require(B > Z(0));

    if (mod(B, Z(2)) == Z(0))
        return std::nullopt;

    return L + (cube(B)-Z(1))/Z(2);
}

// T-TAC-09
// u = x; v = y + Bz.
template<class Z>
Coordinate2<Z> cube_to_torus(
    Z B,
    Coordinate3<Z> c)
{
    require(B > Z(0));
    require(c.x >= Z(0) && c.x < B);
    require(c.y >= Z(0) && c.y < B);
    require(c.z >= Z(0) && c.z < B);

    return {c.x, c.y+B*c.z};
}

template<class Z>
Coordinate3<Z> torus_to_cube(
    Z B,
    Coordinate2<Z> c)
{
    require(B > Z(0));
    require(c.u >= Z(0) && c.u < B);
    require(c.v >= Z(0) && c.v < B*B);

    return {
        c.u,
        mod(c.v, B),
        c.v/B
    };
}

// T-TAC-10
// D = gcd(M,q); T = M/D.
template<class Z>
struct OrbitalClosure {
    Z number_of_orbits;
    Z orbit_length;
};

template<class Z>
OrbitalClosure<Z> orbital_closure(Z M, Z q)
{
    require(M > Z(0));

    Z D = gcd<Z>(M, q);

    return {D, M/D};
}

// T-TAC-07
// r = (-L - By - B²z) mod p.
template<class Z>
Z row_residue(Z L, Z B, Z p, Z y, Z z)
{
    require(B > Z(0));
    require(p > Z(1));
    require(y >= Z(0) && y < B);
    require(z >= Z(0) && z < B);

    return mod<Z>(-L - B*y - B*B*z, p);
}

template<class Z>
Z row_occupation(Z L, Z B, Z p, Z y, Z z)
{
    Z r = row_residue(L, B, p, y, z);

    if (r >= B)
        return Z(0);

    return Z(1) + (B - Z(1) - r) / p;
}

// T-TAC-08
// x + by + b²z ≡ -L (mod p).
template<class Z>
struct ModularOrientation {
    Z b;
    Z b_squared;
    Z rhs;
};

template<class Z>
ModularOrientation<Z> orientation(Z L, Z B, Z p)
{
    require(B > Z(0));
    require(p > Z(1));

    Z b = mod(B, p);

    return {
        b,
        mod<Z>(b*b, p),
        mod<Z>(-L, p)
    };
}

// T-TAC-11
// W_q = product of all primes p < q.
//
// Premisa externa:
// primes contiene exactamente los primos menores que q,
// ordenados, sin duplicados y certificados por su autoridad.
template<class Z>
Z primorial(std::span<const Z> primes)
{
    Z result = 1;

    for (const Z& p : primes) {
        require(p > Z(1));
        result *= p;
    }

    return result;
}

template<class Z>
Z factorial_period(Z q, std::span<const Z> primes)
{
    require(q > Z(1));

    return q * primorial(primes);
}

template<class Z>
bool family_member(
    Z n,
    Z q,
    std::span<const Z> primes)
{
    require(q > Z(1));

    if (n < q*q || mod(n, q) != Z(0))
        return false;

    Z k = n / q;

    return gcd<Z>(k, primorial(primes)) == Z(1);
}

// T-TAC-12
// Cantidad exacta de múltiplos en [L,U].
template<class Z>
Z multiples(Z q, Z L, Z U)
{
    require(q > Z(0));

    if (U < L)
        return Z(0);

    return floor_div(U, q)
         - floor_div<Z>(L-Z(1), q);
}

// T-TAC-13
// P | Q => (n mod Q) mod P = n mod P.
template<class Z>
Z primorial_projection(Z n, Z P, Z Q)
{
    require(P > Z(0) && Q > Z(0));
    require(mod(Q, P) == Z(0));

    return mod(mod(n, Q), P);
}

// T-TAC-14
// phi(P) = product(p - 1).
template<class Z>
Z residual_occupation(std::span<const Z> primes)
{
    Z result = 1;

    for (const Z& p : primes) {
        require(p > Z(1));
        result *= p - Z(1);
    }

    return result;
}

template<class Z>
Rational<Z> residual_density(std::span<const Z> primes)
{
    return {
        residual_occupation(primes),
        primorial(primes)
    };
}

// T-TAC-15
// Intersección modular mediante mcm.
// Para primos distintos coincide con su producto.
template<class Z>
Z intersection_modulus(std::span<const Z> moduli)
{
    Z m = 1;

    for (const Z& p : moduli) {
        require(p > Z(0));
        m = lcm<Z>(m, p);
    }

    return m;
}

template<class Z>
bool modular_intersection(
    Z n,
    std::span<const Z> moduli)
{
    return mod(n, intersection_modulus(moduli)) == Z(0);
}

// Inversión modular exacta.
template<class Z>
std::optional<Z> modular_inverse(Z a, Z m)
{
    require(m > Z(1));

    Z r0 = m;
    Z r1 = mod(a, m);
    Z t0 = 0;
    Z t1 = 1;

    while (r1 != Z(0)) {
        Z q = r0 / r1;

        Z r = r0 - q*r1;
        Z t = t0 - q*t1;

        r0 = r1;
        r1 = r;

        t0 = t1;
        t1 = t;
    }

    if (r0 != Z(1))
        return std::nullopt;

    return mod(t0, m);
}

// T-TAC-16
// A + alpha*i + beta*j ≡ 0 (mod p).
template<class Z>
bool section_incidence(
    Z A, Z alpha, Z beta,
    Z i, Z j, Z p)
{
    require(p > Z(1));

    return mod<Z>(A + alpha*i + beta*j, p) == Z(0);
}

template<class Z>
std::optional<Z> section_residue(
    Z A, Z alpha, Z beta,
    Z j, Z p)
{
    auto inverse = modular_inverse(alpha, p);

    if (!inverse)
        return std::nullopt;

    return mod<Z>(-(*inverse)*(A + beta*j), p);
}


/*
 * SPARTACO — T-TAC / T-REIM
 * Autor: Ilver Villasmil
 * Archivo: modules/T_TAC/ttac_motor.hpp
 *
 * T-TAC-17, 18, 19, 20.
 *
 * Sin caché administrativa.
 * Sin políticas de memoria.
 * Sin generación de bases primas.
 */






// T-TAC-17
// C(d) = floor(b/d) - floor((a-1)/d).
template<class Z>
Z divisor_occupation(Z a, Z b, Z d)
{
    require(d > Z(0));

    return multiples(d, a, b);
}

// Anulación estructural hereditaria.
// C(d)=0 => C(dp)=0 para todo p entero positivo.
template<class Z>
bool hereditary_annulment(Z a, Z b, Z d)
{
    return divisor_occupation(a, b, d) == Z(0);
}

// T-TAC-18
// Conservación exacta de la inversión de Möbius.
//
// H(a,b,W) = sum_{d|W} mu(d)*C(d).
//
// Premisa: la base contiene primos distintos.
template<class Z>
Z mobius_branch(
    Z a,
    Z b,
    std::span<const Z> primes,
    std::size_t i,
    Z d,
    bool positive)
{
    Z C = divisor_occupation(a, b, d);

    if (C == Z(0))
        return Z(0);

    Z result = positive ? C : Z(-C);

    for (std::size_t j = i; j < primes.size(); ++j) {
        require(primes[j] > Z(1));

        result += mobius_branch<Z>(
            a,
            b,
            primes,
            j+1,
            Z(d*primes[j]),
            !positive
        );
    }

    return result;
}

template<class Z>
Z mobius_occupation(
    Z a,
    Z b,
    std::span<const Z> primes)
{
    if (b < a)
        return Z(0);

    return mobius_branch(
        a, b, primes, 0, Z(1), true
    );
}

// T-TAC-19
// Equivalencia del estado aritmético reducido.
template<class Z>
struct ReducedState {
    std::size_t i;
    Z A;
    Z B;

    bool operator==(const ReducedState&) const = default;
};

template<class Z>
ReducedState<Z> reduce_state(
    Z a,
    Z b,
    Z d,
    std::size_t i)
{
    require(d > Z(0));
    require(a <= b);

    return {
        i,
        floor_div<Z>(a-Z(1), d),
        floor_div(b, d)
    };
}

// T-TAC-20
//
// F(i,A,B) = F(i+1,A,B)
//          - F(i+1,floor(A/p_i),floor(B/p_i)).
//
// F(i,A,A) = 0.
// F(r,A,B) = B-A.
//
// El índice de implementación comienza en cero.
template<class Z>
Z structural_recurrence(
    std::span<const Z> primes,
    ReducedState<Z> state)
{
    require(state.i <= primes.size());
    require(state.A <= state.B);

    if (state.A == state.B)
        return Z(0);

    if (state.i == primes.size())
        return state.B-state.A;

    const Z& p = primes[state.i];

    require(p > Z(1));

    Z total = structural_recurrence<Z>(
        primes,
        {
            state.i+1,
            state.A,
            state.B
        }
    );

    Z excluded = structural_recurrence<Z>(
        primes,
        {
            state.i+1,
            floor_div(state.A, p),
            floor_div(state.B, p)
        }
    );

    return total-excluded;
}

template<class Z>
Z reduced_occupation(
    Z a,
    Z b,
    std::span<const Z> primes)
{
    if (b < a)
        return Z(0);

    return structural_recurrence<Z>(
        primes,
        {0, Z(a-Z(1)), b}
    );
}

// T-TAC-12
// Ocupación exacta de la familia q en [L,U].
template<class Z>
Z family_occupation(
    Z q,
    Z L,
    Z U,
    std::span<const Z> previous_primes)
{
    require(q > Z(1));

    if (U < L)
        return Z(0);

    Z a = ceil_div(L, q);
    Z b = floor_div(U, q);

    if (a < q)
        a = q;

    return reduced_occupation(
        a, b, previous_primes
    );
}


/*
 * SPARTACO — T-TAC
 * Autor: Ilver Villasmil
 * Archivo: modules/T_TAC/ttac_motor.hpp
 *
 * T-TAC-21 — Conservative Toroidal Extension.
 * T-TAC-22 — Multiscale Representational Coupling.
 *
 * Responsabilidad matemática:
 *   Identidad, extensión, partición, escala,
 *   navegación, cuantización y conservación.
 *
 * Sin HTML, JavaScript, GPU, framebuffer físico,
 * administración de memoria ni dependencias de hardware.
 */




template<class Z>
struct Interval {
    Z lower;
    Z upper;

    Z cardinality() const
    {
        require(upper >= lower);
        return upper-lower;
    }
};

template<class Z>
struct Extension {
    Z cycle;
    Z residue;
};

// T-TAC-21
// n-L = kM+r.
template<class Z>
Extension<Z> extend(Z L, Z M, Z n)
{
    require(M > Z(0));
    require(n >= L);

    Z s = n-L;

    return {s/M, mod(s, M)};
}

template<class Z>
Z recover(Z L, Z M, Extension<Z> e)
{
    require(M > Z(0));
    require(e.cycle >= Z(0));
    require(e.residue >= Z(0));
    require(e.residue < M);

    return L+e.cycle*M+e.residue;
}

template<class Z>
Interval<Z> cycle_interval(Z L, Z M, Z k)
{
    require(M > Z(0));
    require(k >= Z(0));

    return {
        L+k*M,
        L+(k+Z(1))*M
    };
}

// T-TAC-21.1
// P | M => invariancia modular entre ciclos.
template<class Z>
bool modular_conservation(Z M, Z P)
{
    require(M > Z(0));
    require(P > Z(0));

    return mod(M, P) == Z(0);
}

// T-TAC-21.2
// T = P/gcd(M,P).
template<class Z>
Z cycle_period(Z M, Z P)
{
    require(M > Z(0));
    require(P > Z(0));

    return P/gcd<Z>(M, P);
}

// T-TAC-21.3
// Redimensionamiento conservativo.
template<class Z>
Extension<Z> resize(
    Z L,
    Z M,
    Z new_M,
    Extension<Z> state)
{
    Z n = recover(L, M, state);

    return extend(L, new_M, n);
}

// T-TAC-21.4
// J_j = [L+floor(jK/V), L+floor((j+1)K/V)).
template<class Z>
Interval<Z> partition(Z L, Z K, Z V, Z j)
{
    require(K >= Z(0));
    require(V > Z(0));
    require(j >= Z(0) && j < V);

    return {
        L+(j*K)/V,
        L+((j+Z(1))*K)/V
    };
}

// Inversa exacta de la partición.
template<class Z>
Z partition_index(Z L, Z K, Z V, Z n)
{
    require(K > Z(0));
    require(V > Z(0));
    require(n >= L && n < L+K);

    return ((n-L+Z(1))*V-Z(1))/K;
}

// Refinamiento conservativo de cualquier región.
template<class Z>
Interval<Z> refine(
    Interval<Z> region,
    Z subdivisions,
    Z index)
{
    return partition(
        region.lower,
        region.cardinality(),
        subdivisions,
        index
    );
}

// T-TAC-21.5
// Extensión cúbica y toroidal conservativa.
template<class Z>
struct ExtendedGeometry {
    Z cycle;
    Coordinate3<Z> cube;
    Coordinate2<Z> torus;
};

template<class Z>
ExtendedGeometry<Z> extended_geometry(
    Z L,
    Z B,
    Z n)
{
    require(B > Z(0));

    Z M = cube(B);
    auto e = extend(L, M, n);

    auto c = coordinates(
        Z(0), B, e.residue
    );

    return {
        e.cycle,
        c,
        cube_to_torus(B, c)
    };
}

// T-TAC-21.6
// Longitud binaria exacta del índice.
// Convención matemática original: b(0)=0.
template<class Z>
Z index_bits(Z k)
{
    require(k >= Z(0));

    Z bits = 0;

    while (k > Z(0)) {
        k /= Z(2);
        ++bits;
    }

    return bits;
}

// T-TAC-22.1
// Identidad conservada en representación lineal.
template<class Z>
Extension<Z> planar_address(Z L, Z C, Z n)
{
    return extend(L, C, n);
}

// T-TAC-22.2
// J = max(0,V-|delta|).
template<class Z>
Z common_positions(Z V, Z delta)
{
    require(V >= Z(0));

    Z d = abs<Z>(delta);

    if (d >= V)
        return Z(0);

    return V-d;
}

template<class Z>
Z conserved_residues(Z V, Z m, Z delta)
{
    require(V >= Z(0));
    require(m > Z(0));

    return mod(delta, m) == Z(0) ? V : Z(0);
}

// T-TAC-22.3
// Q | B => n ≡ L+x (mod Q).
template<class Z>
Z modular_reduction(Z L, Z B, Z Q, Z x)
{
    require(B > Z(0));
    require(Q > Z(0));
    require(mod(B, Q) == Z(0));
    require(x >= Z(0) && x < B);

    return mod<Z>(L+x, Q);
}

// T-TAC-22.4
// O_q = h*phi(W_q).
//
// Premisa: intervalo formado por h periodos completos,
// situado dentro del dominio activo de la familia.
template<class Z>
Z periodic_occupation(
    Z h,
    std::span<const Z> primes)
{
    require(h >= Z(0));

    return h*residual_occupation(primes);
}

// T-TAC-22.5
// Q = lcm(P_1,...,P_r).
template<class Z>
Z joint_period(std::span<const Z> periods)
{
    Z Q = 1;

    for (const Z& P : periods) {
        require(P > Z(0));
        Q = lcm<Z>(Q, P);
    }

    return Q;
}

template<class Z>
Z minimum_joint_cycle(
    Z M,
    std::span<const Z> periods)
{
    require(M > Z(0));

    Z Q = joint_period(periods);

    return Q/gcd<Z>(Q, M);
}

// T-TAC-22.6
// Cota inferior de la máxima multiplicidad,
// para una asignación total de M elementos a P posiciones.
template<class Z>
Z minimum_maximum_multiplicity(Z M, Z P)
{
    require(M >= Z(0));
    require(P > Z(0));

    return ceil_div(M, P);
}

// T-TAC-22.7
// Equivalencia representacional.
//
// La igualdad se aplica al estado suficiente completo.
// No a una identidad matemática aislada.
template<class State>
bool equivalent(const State& a, const State& b)
{
    return a == b;
}

// T-TAC-22.8
// Volumen compacto de F superficies W*H,
// con beta unidades de almacenamiento por posición.
//
// RGBA8 es el caso particular beta=4 bytes.
template<class Z>
Z compact_volume(Z F, Z W, Z H, Z beta)
{
    require(F >= Z(0));
    require(W > Z(0));
    require(H > Z(0));
    require(beta > Z(0));

    return F*W*H*beta;
}

// ====================================================
// REFINAMIENTOS REPRESENTACIONALES PROPUESTOS
// ====================================================

// Correspondencia exacta del centro de una posición
// sobre una extensión virtual.
template<class Z>
Rational<Z> normalized_center(Z i, Z N)
{
    require(N > Z(0));
    require(i >= Z(0) && i < N);

    return {
        Z(2)*i+Z(1),
        Z(2)*N
    };
}

// x_i = a + (2i+1)*length/(2N).
template<class Z>
Rational<Z> virtual_center(
    Z a,
    Z length,
    Z i,
    Z N)
{
    require(length > Z(0));
    require(N > Z(0));
    require(i >= Z(0) && i < N);

    return {
        Z(2)*N*a+(Z(2)*i+Z(1))*length,
        Z(2)*N
    };
}

// Direccionamiento directo normalizado.
template<class Z>
Rational<Z> normalized_address(Z L, Z K, Z n)
{
    require(K > Z(0));
    require(n >= L && n < L+K);

    return {n-L, K};
}

// Conservación exacta de ocupación.
template<class Z>
struct Occupation {
    Z occupied;
    Z capacity;

    Rational<Z> density() const
    {
        require(capacity > Z(0));
        require(occupied >= Z(0));
        require(occupied <= capacity);

        return {occupied, capacity};
    }
};

// Premisa: las regiones son disjuntas.
template<class Z>
Occupation<Z> consolidate(
    std::span<const Occupation<Z>> regions)
{
    Occupation<Z> result{Z(0), Z(0)};

    for (const auto& r : regions) {
        require(r.capacity >= Z(0));
        require(r.occupied >= Z(0));
        require(r.occupied <= r.capacity);

        result.occupied += r.occupied;
        result.capacity += r.capacity;
    }

    return result;
}

// Cuantización exacta con redondeo al más próximo.
// Empates hacia el nivel superior.
//
// C = 2^b-1.
// c = floor((2CO+K)/(2K)).
template<class Z>
Z quantize(Z O, Z K, Z b)
{
    require(K > Z(0));
    require(O >= Z(0) && O <= K);
    require(b > Z(0));

    Z C = power(Z(2), b)-Z(1);

    return (Z(2)*C*O+K)/(Z(2)*K);
}

// Conservación diferencial bidimensional.
//
// Premisas:
// desplazamiento entero, escala constante,
// contenido invariante y correspondencia trasladable.
template<class Z>
struct DifferentialRegion {
    Z conserved;
    Z entering;
    Z leaving;
};

template<class Z>
DifferentialRegion<Z> differential_region(
    Z W, Z H,
    Z dx, Z dy)
{
    require(W > Z(0));
    require(H > Z(0));

    Z conserved =
        common_positions(W, dx) *
        common_positions(H, dy);

    Z total = W*H;

    return {
        conserved,
        total-conserved,
        total-conserved
    };
}

// Diferencia entre dos estados discretos.
// No determina cómo deben transferirse.
template<class Z, class State>
Z changed_positions(
    std::span<const State> before,
    std::span<const State> after)
{
    require(before.size() == after.size());

    Z count = 0;

    for (std::size_t i = 0; i < before.size(); ++i) {
        if (!(before[i] == after[i]))
            ++count;
    }

    return count;
}

// Tiempo de navegación lineal uniforme.
//
// T = D*W*z/(v*K).
// Todas las magnitudes deben utilizar unidades coherentes.
template<class Z>
Rational<Z> navigation_time(
    Z D, Z W, Z z, Z v, Z K)
{
    require(D >= Z(0));
    require(W > Z(0));
    require(z > Z(0));
    require(v > Z(0));
    require(K > Z(0));

    return {D*W*z, v*K};
}

// Volumen lógico de información por imagen.
template<class Z>
Z information_volume(Z W, Z H, Z bits)
{
    return compact_volume(Z(1), W, H, bits);
}

// Flujo bruto ideal.
// B = W*H*b*f.
template<class Z>
Rational<Z> information_flow(
    Z W,
    Z H,
    Z bits,
    Rational<Z> frequency)
{
    require(frequency.numerator >= Z(0));

    return {
        information_volume(W,H,bits) *
        frequency.numerator,
        frequency.denominator
    };
}

// Cota matemática inferior de transferencia.
//
// T >= S/B.
// No mide ni administra un canal físico.
template<class Z>
Rational<Z> transfer_lower_bound(
    Z information,
    Rational<Z> bandwidth)
{
    require(information >= Z(0));
    require(bandwidth.numerator > Z(0));

    return {
        information*bandwidth.denominator,
        bandwidth.numerator
    };
}

// Latencia matemática entre dos acontecimientos.
template<class Z>
Z manifestation_latency(Z available, Z visible)
{
    require(visible >= available);

    return visible-available;
}



// T-TAC-11: ocupación por período mínimo q W_q y densidad.
// Premisa: q primo y base certificada completa de primos menores que q.
template<class Z> Rational<Z> family_density(Z q, std::span<const Z> primes) {
    return {residual_occupation(primes), factorial_period(q, primes)};
}
template<class Z> bool family_period_conserved(Z n, Z m, Z q, std::span<const Z> primes) {
    require(q > Z(1)); require(n >= q*q && m >= q*q);
    require(mod<Z>(n-m, factorial_period(q,primes)) == Z(0));
    return family_member(n,q,primes) == family_member(m,q,primes);
}
// T-TAC-14: actualización exacta R_{j+1}=R_j(p-1)/p.
template<class Z> Rational<Z> residual_update(Rational<Z> r, Z p) {
    require(p > Z(1)); require(r.numerator >= Z(0) && r.numerator <= r.denominator);
    return {r.numerator*(p-Z(1)), r.denominator*p};
}
// T-TAC-15: ocupación de la intersección modular.
template<class Z> Z intersection_occupation(Z L,Z U,std::span<const Z> moduli) {
    return multiples(intersection_modulus(moduli),L,U);
}
// T-TAC-16: para p primo, la fila tiene una clase, todas o ninguna.
enum class SectionKind { none, all, residue };
template<class Z> struct SectionSolution { SectionKind kind; std::optional<Z> residue; };
template<class Z> SectionSolution<Z> section_solution(Z A,Z alpha,Z beta,Z j,Z p) {
    require(p > Z(1));
    if (mod(alpha,p)==Z(0)) return {mod<Z>(A+beta*j,p)==Z(0)?SectionKind::all:SectionKind::none,std::nullopt};
    auto r=section_residue(A,alpha,beta,j,p); require(r.has_value());
    return {SectionKind::residue,r};
}
// T-TAC-17: 0 <= C_dm <= C_d, m>=1.
template<class Z> bool hereditary_bound(Z a,Z b,Z d,Z m) {
    require(d>Z(0) && m>Z(0));
    Z child=divisor_occupation(a,b,Z(d*m));
    return child>=Z(0) && child<=divisor_occupation(a,b,d);
}
// T-TAC-23: identidad reversible en ciclos finitos.
template<class Z> Z recover_cube(Z L,Z B,Z k,Coordinate3<Z> c) {
    require(B>Z(0) && k>=Z(0));
    return address(Z(L+k*cube(B)),B,c);
}
template<class Z> Z recover_torus(Z L,Z B,Z k,Coordinate2<Z> c) {
    return recover_cube(L,B,k,torus_to_cube(B,c));
}
template<class Z> bool identity_conserved(Z L,Z B,Z n) {
    auto e=extended_geometry(L,B,n);
    return recover_cube(L,B,e.cycle,e.cube)==n && recover_torus(L,B,e.cycle,e.torus)==n;
}
// T-TAC-24: Psi_ij = Phi_j o Phi_i^{-1}.
// Premisa: biyecciones sobre el mismo dominio de identidad.
template<class R,class Inverse,class Forward>
auto relational_transport(const R& r,Inverse inverse,Forward forward) {
    return std::invoke(forward,std::invoke(inverse,r));
}
template<class R,std::size_t N,class Inverse,class Forward>
auto transport_relation(const std::array<R,N>& tuple,Inverse inverse,Forward forward) {
    using T=decltype(relational_transport(std::declval<const R&>(),inverse,forward));
    return [&]<std::size_t... I>(std::index_sequence<I...>){return std::array<T,N>{relational_transport(tuple[I],inverse,forward)...};}(std::make_index_sequence<N>{});
}
template<class State,class Transform> bool representational_equivalence(const State& a,const State& b,Transform transform) {
    return std::invoke(transform,a)==std::invoke(transform,b);
}
template<class State,class Encoder,class Decoder> bool encoding_conservation(const State& state,Encoder encode,Decoder decode) {
    return std::invoke(decode,std::invoke(encode,state))==state;
}
} // namespace spartaco::t_tac::ttac_motor
