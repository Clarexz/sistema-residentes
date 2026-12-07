// Listas completas: el backend entrega como máximo 200 registros por página (normalizarFiltro),
// así que pedir porPagina = 500 regresaba solo los primeros 200 sin avisar. Estas funciones piden
// página por página hasta tener el total.
#pragma once

#include <type_traits>
#include <utility>

#include "sr/api.h"

namespace pag {

inline constexpr int kPorPagina = 200;  // el máximo que acepta el backend

// `pedir(filtro)` hace la búsqueda; `filtro` (Filtro o FiltroSeguimiento) trae los demás criterios.
template <class FiltroT, class Pedir>
auto todas(FiltroT filtro, Pedir&& pedir) -> decltype(pedir(filtro)) {
    sr::Filtro& base = [&]() -> sr::Filtro& {
        if constexpr (std::is_same_v<FiltroT, sr::Filtro>) return filtro;
        else return filtro.base;
    }();
    base.porPagina = kPorPagina;
    base.pagina = 1;
    auto r = pedir(filtro);
    if (!r.ok) return r;
    while (static_cast<int64_t>(r.valor.elementos.size()) < r.valor.total) {
        ++base.pagina;
        auto mas = pedir(filtro);
        if (!mas.ok) return mas;
        if (mas.valor.elementos.empty()) break;  // por si el total cambió mientras se pedía
        for (auto& x : mas.valor.elementos) r.valor.elementos.push_back(std::move(x));
    }
    return r;
}

}  // namespace pag
