// Copyright (c) 2026 Mikhail Grushinskiy
#pragma once

#include <geos_c.h>
#include <nlohmann/json.hpp>
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>

namespace bbnpack::geo {
inline void require(bool condition, const std::string& what) {
    if (!condition) throw std::runtime_error(what);
}

struct Context {
    GEOSContextHandle_t value = GEOS_init_r();
    ~Context() { GEOS_finish_r(value); }
};
inline GEOSContextHandle_t ctx() {
    static thread_local Context context;
    return context.value;
}

template<auto Free> struct Destroy {
    template<class T> void operator()(T* p) const { Free(ctx(), p); }
};
template<class T, auto Free> using Owner = std::unique_ptr<T, Destroy<Free>>;
using Geometry = Owner<GEOSGeometry, GEOSGeom_destroy_r>;
using Prepared = Owner<const GEOSPreparedGeometry, GEOSPreparedGeom_destroy_r>;
using Parts = std::vector<Geometry>;

inline Geometry checked(GEOSGeometry* raw) {
    require(raw, "Invalid geometry or failed GEOS operation");
    return Geometry(raw);
}

inline bool predicate(char result) {
    require(result != 2, "Failed GEOS predicate");
    return result != 0;
}

inline Geometry read(const nlohmann::json& geometry) {
    Owner<GEOSGeoJSONReader, GEOSGeoJSONReader_destroy_r> reader(GEOSGeoJSONReader_create_r(ctx()));
    return checked(GEOSGeoJSONReader_readGeometry_r(ctx(), reader.get(), geometry.dump().c_str()));
}

inline Geometry rectangle(double west, double south, double east, double north) {
    return checked(GEOSGeom_createRectangle_r(ctx(), west, south, east, north));
}

inline double area(const Geometry& g) {
    double result;
    require(GEOSArea_r(ctx(), g.get(), &result), "Cannot measure area");
    return result;
}

inline Geometry combine(Parts parts) {
    require(!parts.empty(), "Missing chart coverage");
    if (parts.size() == 1 && GEOSGeomTypeId_r(ctx(), parts.front().get()) == GEOS_POLYGON) return std::move(parts.front());
    std::vector<GEOSGeometry*> children;
    children.reserve(parts.size());
    for (auto& p : parts) children.push_back(p.release());
    auto collection = checked(GEOSGeom_createCollection_r(ctx(), GEOS_GEOMETRYCOLLECTION,
                                                           children.data(), children.size()));
    return checked(GEOSUnaryUnion_r(ctx(), collection.get()));
}

struct Mask {
    Geometry geometry;
    Prepared prepared;
    explicit Mask(Geometry g)
        : geometry(std::move(g)), prepared(GEOSPrepare_r(ctx(), geometry.get())) {
        require(prepared && predicate(GEOSisValid_r(ctx(), geometry.get())), "Invalid selection mask");
    }
    bool covers(const Geometry& g) const {
        return predicate(GEOSPreparedCovers_r(ctx(), prepared.get(), g.get()));
    }
    bool overlapsArea(const Geometry& g) const {
        if (!predicate(GEOSPreparedIntersects_r(ctx(), prepared.get(), g.get()))) return false;
        return covers(g) || area(checked(GEOSIntersection_r(ctx(), geometry.get(), g.get()))) > 0;
    }
};
}
