/*
    pbrt source code is Copyright(c) 1998-2016
                        Matt Pharr, Greg Humphreys, and Wenzel Jakob.

    This file is part of pbrt.

    Redistribution and use in source and binary forms, with or without
    modification, are permitted provided that the following conditions are
    met:

    - Redistributions of source code must retain the above copyright
      notice, this list of conditions and the following disclaimer.

    - Redistributions in binary form must reproduce the above copyright
      notice, this list of conditions and the following disclaimer in the
      documentation and/or other materials provided with the distribution.

    THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS
    IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED
    TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A
    PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT
    HOLDER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL,
    SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT
    LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE,
    DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY
    THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
    (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE
    OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.

 */

#ifndef PBRT_MATERIALS_COOKTORRANCE_H
#define PBRT_MATERIALS_COOKTORRANCE_H

// materials/COOKTORRANCE.h*
#include "pbrt.h"
#include "material.h"
//#include "texture.h"

namespace pbrt {

// CookTorranceMaterial represents a physical material that uses
// the Cook-Torrance microfacet model for its specular reflection.
class CookTorranceMaterial : public Material {
public:
    // Constructor: R is the reflectance texture, m is roughness, R0 is Fresnel at normal incidence
    CookTorranceMaterial(const std::shared_ptr<Texture<Spectrum>> &R, Float m, Float R0)
        : R(R), m(m), R0(R0) {}

    // Computes the scattering functions (BSDF) for a given surface interaction
    void ComputeScatteringFunctions(SurfaceInteraction *si,
                                    MemoryArena &arena,
                                    TransportMode mode,
                                    bool allowMultipleLobes) const override;

private:
    std::shared_ptr<Texture<Spectrum>> R;
    Float m;
    Float R0;
    
};

// Factory function to create the material from scene file parameters
CookTorranceMaterial *CreateCookTorranceMaterial(const TextureParams &mp);

}  // namespace pbrt

#endif  // PBRT_MATERIALS_COOKTORRANCE_H
