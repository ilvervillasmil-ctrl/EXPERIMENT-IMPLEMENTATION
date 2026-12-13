#pragma once

#include "ttac_representation.hpp"

#include <array>
#include <chrono>
#include <cstdint>
#include <exception>
#include <functional>
#include <optional>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace spartaco::t_tac::experiments {

using exploration::Z;

namespace m = ttac_motor;

// ============================================================
// REGISTRO INTEGRAL DE TEOREMAS T-TAC
// ============================================================

enum class Theorem : std::uint8_t {
    T01 = 1,
    T02,
    T03,
    T04,
    T05,
    T06,
    T07,
    T08,
    T09,
    T10,
    T11,
    T12,
    T13,
    T14,
    T15,
    T16,
    T17,
    T18,
    T19,
    T20,
    T21,
    T22,
    T23,
    T24,
    T_RNAVE,
    T_RACI
};

struct TheoremDescriptor {
    Theorem id;
    std::string_view name;
};

inline constexpr std::array<TheoremDescriptor, 26>
theorems {{

    {Theorem::T01,
     "Direccionamiento volumetrico"},

    {Theorem::T02,
     "Descomposicion cuadratica"},

    {Theorem::T03,
     "Frontera cubica"},

    {Theorem::T04,
     "Capas concentricas"},

    {Theorem::T05,
     "Crecimiento cubico recursivo"},

    {Theorem::T06,
     "Simetria central"},

    {Theorem::T07,
     "Incidencia prima volumetrica"},

    {Theorem::T08,
     "Orientacion modular"},

    {Theorem::T09,
     "Acoplamiento toroide-cubo"},

    {Theorem::T10,
     "Cierre orbital"},

    {Theorem::T11,
     "Periodicidad factorial"},

    {Theorem::T12,
     "Ocupacion modular exacta"},

    {Theorem::T13,
     "Proyeccion primorial"},

    {Theorem::T14,
     "Ocupacion residual"},

    {Theorem::T15,
     "Interseccion modular"},

    {Theorem::T16,
     "Incidencia sobre secciones"},

    {Theorem::T17,
     "T-REIM: anulacion estructural hereditaria"},

    {Theorem::T18,
     "Conservacion exacta de Mobius"},

    {Theorem::T19,
     "Equivalencia aritmetica de reduccion"},

    {Theorem::T20,
     "Recurrencia estructural del estado reducido"},

    {Theorem::T21,
     "Extension toroidal conservativa"},

    {Theorem::T22,
     "Acoplamiento representacional multiescala"},

    {Theorem::T23,
     "Coexistencia finita e infinita"},

    {Theorem::T24,
     "Unidad relacional y conservacion representacional"},

    {Theorem::T_RNAVE,
     "Direccionamiento espacial reversible"},

    {Theorem::T_RACI,
     "Reutilizacion aritmetica de intervalos"}

}};

// ============================================================
// ESTADOS DE EJECUCION Y VERIFICACION
// ============================================================

enum class Status {
    pending,
    running,
    verified,
    counterexample,
    incomplete,
    invalid_input,
    unavailable,
    execution_error
};

struct Evidence {
    std::string identity;
    std::string obtained;
    std::string expected;
    bool verified = false;
};

struct Result {
    Theorem theorem;
    Status status = Status::pending;

    std::vector<Evidence> evidence;

    Z checks = 0;
    Z successful = 0;
    Z failed = 0;

    std::chrono::nanoseconds elapsed {};

    std::string diagnostic;

    [[nodiscard]]
    bool verified() const noexcept {
        return status == Status::verified;
    }
};

// ============================================================
// VERIFICACION DE IDENTIDADES
// ============================================================

inline void verify(
    Result& result,
    std::string identity,
    const Z& obtained,
    const Z& expected
) {
    const bool equal = obtained == expected;

    result.evidence.push_back({
        std::move(identity),
        obtained.get_str(),
        expected.get_str(),
        equal
    });

    ++result.checks;

    if (equal) {
        ++result.successful;
    } else {
        ++result.failed;
    }
}

inline void verify(
    Result& result,
    std::string identity,
    bool condition
) {
    verify(
        result,
        std::move(identity),
        Z(condition ? 1 : 0),
        Z(1)
    );
}

// ============================================================
// EJECUTOR EXPERIMENTAL
//
// No impone limites artificiales de tiempo o magnitud.
// No sustituye al administrador de responsabilidades.
// ============================================================

template<class Experiment>
Result execute(
    Theorem theorem,
    Experiment&& experiment
) {
    using Clock = std::chrono::steady_clock;

    Result result {};
    result.theorem = theorem;
    result.status = Status::running;

    const auto start = Clock::now();

    try {
        std::invoke(
            std::forward<Experiment>(experiment),
            result
        );

        if (result.failed != 0) {
            result.status = Status::counterexample;
        }
        else if (result.checks == 0) {
            result.status = Status::incomplete;
        }
        else {
            result.status = Status::verified;
        }
    }
    catch (const std::invalid_argument& e) {
        result.status = Status::invalid_input;
        result.diagnostic = e.what();
    }
    catch (const std::exception& e) {
        result.status = Status::execution_error;
        result.diagnostic = e.what();
    }
    catch (...) {
        result.status = Status::execution_error;
        result.diagnostic = "Error no identificado";
    }

    result.elapsed =
        std::chrono::duration_cast<
            std::chrono::nanoseconds
        >(Clock::now() - start);

    return result;
}

// ============================================================
// T01 — DIRECCIONAMIENTO VOLUMETRICO
// ============================================================

inline Result test_T01(
    const Z& L,
    const Z& B,
    const Z& n
) {
    return execute(Theorem::T01, [&](Result& r) {

        const auto c = m::coordinates(L, B, n);

        verify(
            r,
            "address(coordinates(n)) == n",
            m::address(L, B, c),
            n
        );

        verify(r, "x >= 0", c.x >= 0);
        verify(r, "y >= 0", c.y >= 0);
        verify(r, "z >= 0", c.z >= 0);

        verify(r, "x < B", c.x < B);
        verify(r, "y < B", c.y < B);
        verify(r, "z < B", c.z < B);
    });
}

// ============================================================
// T04 — CAPAS CONCENTRICAS
// ============================================================

inline Result test_T04(const Z& k) {
    return execute(Theorem::T04, [&](Result& r) {

        m::require(k >= 0);

        const Z outer = 2*k + 1;

        const Z expected =
            k == 0
            ? Z(1)
            : Z(
                m::cube(outer) -
                m::cube(Z(outer - 2))
            );

        verify(
            r,
            "Conservacion de cardinalidad de capa",
            m::concentric_layer(k),
            expected
        );
    });
}

// ============================================================
// T05 — CRECIMIENTO CUBICO RECURSIVO
// ============================================================

inline Result test_T05(
    const Z& p,
    const Z& k
) {
    return execute(Theorem::T05, [&](Result& r) {

        m::require(p > 1 && k >= 0);

        const Z current =
            m::recursive_growth(p, k);

        const Z next =
            m::recursive_growth(p, Z(k + 1));

        verify(
            r,
            "Recurrencia cubica",
            next,
            m::cube(current)
        );
    });
}

// ============================================================
// T06 — SIMETRIA CENTRAL
// ============================================================

inline Result test_T06(
    const Z& L,
    const Z& B,
    const Z& n
) {
    return execute(Theorem::T06, [&](Result& r) {

        const Z s =
            m::central_symmetry(L, B, n);

        const Z recovered =
            m::central_symmetry(L, B, s);

        verify(
            r,
            "Involucion de simetria",
            recovered,
            n
        );

        verify(
            r,
            "Conservacion de suma simetrica",
            Z(n + s),
            Z(2*L + m::cube(B) - 1)
        );
    });
}

// ============================================================
// T09 — ACOPLAMIENTO TOROIDE-CUBO
// ============================================================

inline Result test_T09(
    const Z& L,
    const Z& B,
    const Z& n
) {
    return execute(Theorem::T09, [&](Result& r) {

        const auto cube =
            m::coordinates(L, B, n);

        const auto torus =
            m::cube_to_torus(B, cube);

        const auto recovered =
            m::torus_to_cube(B, torus);

        verify(r, "Conservacion x",
               recovered.x, cube.x);

        verify(r, "Conservacion y",
               recovered.y, cube.y);

        verify(r, "Conservacion z",
               recovered.z, cube.z);

        verify(
            r,
            "Conservacion del entero",
            m::address(L, B, recovered),
            n
        );
    });
}

// ============================================================
// T10 — CIERRE ORBITAL
// ============================================================

inline Result test_T10(
    const Z& M,
    const Z& q
) {
    return execute(Theorem::T10, [&](Result& r) {

        m::require(M > 0 && q > 0);

        const auto orbit =
            m::orbital_closure(M, q);

        verify(
            r,
            "Cierre modular de la orbita",
            m::mod(
                Z(orbit.orbit_length * q),
                M
            ),
            Z(0)
        );

        verify(
            r,
            "Longitud orbital",
            orbit.orbit_length,
            Z(M / m::gcd(M, q))
        );
    });
}

// ============================================================
// T12 — OCUPACION MODULAR EXACTA
// ============================================================

inline Result test_T12(
    const Z& q,
    const Z& L,
    const Z& U
) {
    return execute(Theorem::T12, [&](Result& r) {

        m::require(q > 0 && L <= U);

        const Z analytical =
            m::multiples(q, L, U);

        Z direct = 0;

        // Oraculo independiente de comprobacion.
        for (Z n = L; n <= U; ++n) {
            if (n % q == 0) {
                ++direct;
            }
        }

        verify(
            r,
            "Ocupacion analitica == directa",
            analytical,
            direct
        );
    });
}

// ============================================================
// T13 — PROYECCION PRIMORIAL
// ============================================================

inline Result test_T13(
    const Z& n,
    const Z& previous,
    const Z& current
) {
    return execute(Theorem::T13, [&](Result& r) {

        m::require(previous > 0);
        m::require(current > 0);
        m::require(current % previous == 0);

        verify(
            r,
            "Conservacion de proyeccion primorial",
            m::primorial_projection(
                n,
                previous,
                current
            ),
            m::mod(n, previous)
        );
    });
}

// ============================================================
// T14 — OCUPACION RESIDUAL
// ============================================================

inline Result test_T14(
    const exploration::PrimeBase& base
) {
    return execute(Theorem::T14, [&](Result& r) {

        const Z P = m::primorial(base);

        const Z analytical =
            m::residual_occupation(base);

        Z direct = 0;

        for (Z n = 0; n < P; ++n) {
            if (m::gcd(n, P) == 1) {
                ++direct;
            }
        }

        verify(
            r,
            "Ocupacion residual exacta",
            analytical,
            direct
        );
    });
}

// ============================================================
// T15 — INTERSECCION MODULAR
// ============================================================

inline Result test_T15(
    const Z& L,
    const Z& U,
    std::span<const Z> moduli
) {
    return execute(Theorem::T15, [&](Result& r) {

        m::require(L <= U);
        m::require(!moduli.empty());

        for (const Z& p : moduli) {
            m::require(p > 0);
        }

        const Z modulus =
            m::intersection_modulus(moduli);

        const Z analytical =
            m::multiples(modulus, L, U);

        Z direct = 0;

        for (Z n = L; n <= U; ++n) {

            bool belongs = true;

            for (const Z& p : moduli) {
                if (n % p != 0) {
                    belongs = false;
                    break;
                }
            }

            if (belongs) {
                ++direct;
            }
        }

        verify(
            r,
            "Interseccion modular exacta",
            analytical,
            direct
        );
    });
}

// ============================================================
// T18 — CONSERVACION EXACTA DE MOBIUS
// ============================================================

inline Result test_T18(
    const Z& L,
    const Z& U,
    const exploration::PrimeBase& base
) {
    return execute(Theorem::T18, [&](Result& r) {

        m::require(L <= U);

        const Z mobius =
            m::mobius_occupation(L, U, base);

        const Z P = m::primorial(base);

        Z direct = 0;

        for (Z n = L; n <= U; ++n) {
            if (m::gcd(n, P) == 1) {
                ++direct;
            }
        }

        verify(
            r,
            "Mobius == enumeracion independiente",
            mobius,
            direct
        );
    });
}

// ============================================================
// T19 — EQUIVALENCIA ARITMETICA DE REDUCCION
// ============================================================

inline Result test_T19(
    const Z& L,
    const Z& U,
    const exploration::PrimeBase& base
) {
    return execute(Theorem::T19, [&](Result& r) {

        const Z mobius =
            m::mobius_occupation(L, U, base);

        const Z reim =
            m::reduced_occupation_consolidated(
                L,
                U,
                base
            );

        verify(
            r,
            "Mobius == T-REIM",
            mobius,
            reim
        );
    });
}

// ============================================================
// T21 — EXTENSION TOROIDAL CONSERVATIVA
// ============================================================

inline Result test_T21(
    const Z& L,
    const Z& M,
    const Z& n
) {
    return execute(Theorem::T21, [&](Result& r) {

        const auto extension =
            m::extend(L, M, n);

        verify(
            r,
            "Recuperacion de identidad",
            m::recover(L, M, extension),
            n
        );

        verify(
            r,
            "Residuo dentro del dominio",
            extension.residue >= 0 &&
            extension.residue < M
        );

        verify(
            r,
            "Ciclo no negativo",
            extension.cycle >= 0
        );
    });
}

// ============================================================
// T22 — ACOPLAMIENTO MULTIESCALA
// ============================================================

inline Result test_T22(
    const Z& L,
    const Z& K,
    const Z& V,
    const Z& n
) {
    return execute(Theorem::T22, [&](Result& r) {

        m::require(K > 0 && V > 0);
        m::require(n >= L && n < L + K);

        const Z index =
            m::partition_index(L, K, V, n);

        const auto region =
            m::partition(L, K, V, index);

        verify(
            r,
            "Pertenencia a la region",
            n >= region.lower &&
            n < region.upper
        );

        Z total = 0;

        for (Z j = 0; j < V; ++j) {

            const auto part =
                m::partition(L, K, V, j);

            total += part.cardinality();
        }

        verify(
            r,
            "Conservacion de cardinalidad",
            total,
            K
        );
    });
}

// ============================================================
// T23 — COEXISTENCIA FINITA E INFINITA
// ============================================================

inline Result test_T23(
    const Z& L,
    const Z& old_M,
    const Z& new_M,
    const Z& n
) {
    return execute(Theorem::T23, [&](Result& r) {

        const auto old_state =
            m::extend(L, old_M, n);

        const auto new_state =
            m::extend(L, new_M, n);

        verify(
            r,
            "Identidad en dominio original",
            m::recover(L, old_M, old_state),
            n
        );

        verify(
            r,
            "Identidad en dominio ampliado",
            m::recover(L, new_M, new_state),
            n
        );

        verify(
            r,
            "Invariante entre capacidades",
            m::recover(L, old_M, old_state),
            m::recover(L, new_M, new_state)
        );
    });
}

// ============================================================
// T24 — UNIDAD RELACIONAL
// ============================================================

inline Result test_T24(
    const Z& L,
    const Z& B,
    const Z& n
) {
    return execute(Theorem::T24, [&](Result& r) {

        verify(
            r,
            "Conservacion representacional",
            m::identity_conserved(L, B, n)
        );
    });
}

// ============================================================
// T-RNAVE — DIRECCIONAMIENTO ESPACIAL REVERSIBLE
// ============================================================

inline Result test_RNAVE(
    const Z& L,
    const Z& B,
    const Z& n
) {
    return execute(Theorem::T_RNAVE, [&](Result& r) {

        const auto geometry =
            m::extended_geometry(L, B, n);

        verify(
            r,
            "Recuperacion desde el cubo",
            m::recover_cube(
                L,
                B,
                geometry.cycle,
                geometry.cube
            ),
            n
        );

        verify(
            r,
            "Recuperacion desde el toroide",
            m::recover_torus(
                L,
                B,
                geometry.cycle,
                geometry.torus
            ),
            n
        );
    });
}

// ============================================================
// T-RACI — REUTILIZACION ARITMETICA
// ============================================================

inline Result test_RACI(
    const Z& q,
    const Z& L,
    const Z& U,
    const Z& new_L,
    const Z& new_U
) {
    return execute(Theorem::T_RACI, [&](Result& r) {

        m::require(L <= U);
        m::require(new_L <= new_U);
        m::require(exploration::prime(q));

        const auto base =
            exploration::PrimeBase::below(q);

        const Z incremental =
            exploration::reuse_family(
                q,
                base,
                {L, Z(U + 1)},
                {new_L, Z(new_U + 1)}
            );

        const Z recalculated =
            m::family_occupation(
                q,
                new_L,
                new_U,
                base
            );

        verify(
            r,
            "Reutilizacion == recalculo integral",
            incremental,
            recalculated
        );
    });
}

// ============================================================
// REGISTRO DE EXPERIMENTOS EJECUTABLES
// ============================================================

class ExperimentRegistry {

public:

    using Experiment = std::function<Result()>;

private:

    std::array<Experiment, theorems.size()>
        experiments_ {};

    static std::size_t index(Theorem theorem) {

        const auto value =
            static_cast<std::size_t>(theorem);

        if (value == 0 ||
            value > theorems.size()) {

            throw std::invalid_argument(
                "Teorema no registrado"
            );
        }

        return value - 1;
    }

public:

    void register_experiment(
        Theorem theorem,
        Experiment experiment
    ) {
        if (!experiment) {
            throw std::invalid_argument(
                "Experimento vacio"
            );
        }

        auto& slot =
            experiments_[index(theorem)];

        if (slot) {
            throw std::logic_error(
                "Experimento duplicado"
            );
        }

        slot = std::move(experiment);
    }

    [[nodiscard]]
    bool available(Theorem theorem) const {
        return static_cast<bool>(
            experiments_[index(theorem)]
        );
    }

    [[nodiscard]]
    bool complete() const {

        for (const auto& experiment : experiments_) {
            if (!experiment) {
                return false;
            }
        }

        return true;
    }

    [[nodiscard]]
    std::vector<Theorem> missing() const {

        std::vector<Theorem> result;

        for (const auto& descriptor : theorems) {
            if (!available(descriptor.id)) {
                result.push_back(descriptor.id);
            }
        }

        return result;
    }

    [[nodiscard]]
    Result run(Theorem theorem) const {

        const auto& experiment =
            experiments_[index(theorem)];

        if (!experiment) {

            Result result {};

            result.theorem = theorem;
            result.status = Status::unavailable;
            result.diagnostic =
                "Experimento no implementado";

            return result;
        }

        Result result = experiment();

        if (result.theorem != theorem) {
            throw std::logic_error(
                "Identidad experimental incorrecta"
            );
        }

        return result;
    }

    template<class Consumer>
    void run_all(Consumer&& consumer) const {

        for (const auto& descriptor : theorems) {

            std::invoke(
                consumer,
                run(descriptor.id)
            );
        }
    }
};

// ============================================================
// VERIFICACION INTEGRAL DE COBERTURA
// ============================================================

struct Coverage {
    Z total = 0;
    Z verified = 0;
    Z counterexamples = 0;
    Z incomplete = 0;
    Z unavailable = 0;
    Z errors = 0;

    [[nodiscard]]
    bool complete() const {

        return total == Z(theorems.size()) &&
               verified == total &&
               counterexamples == 0 &&
               incomplete == 0 &&
               unavailable == 0 &&
               errors == 0;
    }
};

inline void accumulate(
    Coverage& coverage,
    const Result& result
) {
    ++coverage.total;

    switch (result.status) {

        case Status::verified:
            ++coverage.verified;
            break;

        case Status::counterexample:
            ++coverage.counterexamples;
            break;

        case Status::unavailable:
            ++coverage.unavailable;
            break;

        case Status::invalid_input:
        case Status::execution_error:
            ++coverage.errors;
            break;

        default:
            ++coverage.incomplete;
            break;
    }
}

} // namespace spartaco::t_tac::experiments
