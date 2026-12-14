// core/AARC_adapter.hpp
// ADAPTADOR UNIVERSAL de CORE. Un solo archivo para todos los módulos (AUDITOR, T-TAC, ...).
// No calcula capacidad, no decide políticas, no contiene números. Solo traduce y transporta.
// Falla cerrado: sin respuesta de CORE no hay respuesta.
#pragma once
#include <stdexcept>
#include <string>

extern "C" {
    // Puerta única de CORE (definida en core/administrador_responsabilidades.rs).
    char* core_call(const char* name, const char* args);
    void  core_free(char* p);
}

// op     = nombre de la operación que CORE ya conoce
// demand = JSON con la demanda del módulo (lo que el módulo sabe de sí mismo)
inline std::string adapter_request(const std::string& op, const std::string& demand_json) {
    char* raw = core_call(op.c_str(), demand_json.c_str());
    if (!raw) throw std::runtime_error("CORE no respondió");
    std::string result(raw);
    core_free(raw);
    return result;
}
