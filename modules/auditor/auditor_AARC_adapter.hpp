// modules/auditor/auditor_core_adapter.cpp
// Adaptador universal. No calcula capacidad, no decide políticas,
// no contiene números fijos. Solo traduce y transporta.

#include <string>
#include <cstring>

extern "C" {
    // Puerta única de CORE (definida dentro de administrador_responsabilidades.rs)
    char* core_call(const char* name, const char* args);
    void  core_free(char* p);
}

// Única función que el módulo auditor (o cualquier otro) necesita.
// op     = nombre de la operación que CORE ya conoce
// demand = JSON con la demanda del módulo (lo que él sabe de sí mismo)
std::string adapter_request(const std::string& op, const std::string& demand_json) {
    char* raw = core_call(op.c_str(), demand_json.c_str());
    std::string result = raw ? std::string(raw) : std::string();
    core_free(raw);
    return result;
}
