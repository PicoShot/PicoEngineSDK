#pragma once

#include <pico/core/api.hpp>
#include <pico/core/result.hpp>
#include <pico/graphics/material/material.hpp>
#include <pico/graphics/material/material_document.hpp>
#include <pico/graphics/material/material_reference_resolver.hpp>

namespace pico
{

class MaterialLibrary;

[[nodiscard]] PICO_API Result<MaterialRef> build_material(const MaterialDocument& document, MaterialLibrary& materials,
                                                          MaterialReferenceResolver& resolver);
PICO_API void apply_material_document(Material& material, const MaterialDocument& document,
                                      MaterialReferenceResolver& resolver);
PICO_API void report_material_document_issues(const Material& material, const MaterialDocument& document);

}
