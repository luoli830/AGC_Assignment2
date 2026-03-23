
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

#include "pbrt.h"
#include "material.h"
#include "paramset.h"
#include "reflection.h"
#include "interaction.h"
#include "texture.h"

namespace pbrt {

class CookTorranceGoldBRDF : public BxDF {
public:
    CookTorranceGoldBRDF(const Spectrum &n, const Spectrum &k, Float m)
        : BxDF(BxDFType(BSDF_REFLECTION | BSDF_GLOSSY)), 
          n(n), k(k), m(m) {}

    Spectrum f(const Vector3f &wo, const Vector3f &wi) const override {
        Float cosThetaO = AbsCosTheta(wo);
        Float cosThetaI = AbsCosTheta(wi);
        if (cosThetaO == 0 || cosThetaI == 0) return Spectrum(0.);

        Vector3f wh = wi + wo;
        if (wh.x == 0 && wh.y == 0 && wh.z == 0) return Spectrum(0.);
        wh = Normalize(wh);
        
        Float cosThetaH = AbsCosTheta(wh);
        Float VoH = std::max(0.0f, Dot(wo, wh)); 

        // 1. Beckmann distribution D
        Float D = CaculateBeckmann(cosThetaH);

        // 2. Geometric term G
        Float g1 = 2.f * cosThetaH * cosThetaO / VoH;
        Float g2 = 2.f * cosThetaH * cosThetaI / VoH;
        Float G = std::min({1.0f, g1, g2});

        // 3. Rescaled Schlick's (Complex n, k) - Corrected from Page 3 of PDF
        Float x5 = std::pow(1.f - VoH, 5.f);
        Spectrum nMinus1 = n - Spectrum(1.f);
        Spectrum nPlus1 = n + Spectrum(1.f);
        Spectrum k2 = k * k;

        Spectrum numerator = nMinus1 * nMinus1 + 4.f * n * x5 + k2;
        Spectrum denominator = nPlus1 * nPlus1 + k2;
        Spectrum F = numerator / denominator;

        // Final result with standard 4*cosO*cosI denominator
        return (D * F * G) / (4.0f * cosThetaO * cosThetaI);
    }

    std::string ToString() const override {
        return StringPrintf("[ CookTorranceGoldBRDF n=%s k=%s m=%f ]", 
            n.ToString().c_str(), k.ToString().c_str(), m);
    }

private:
    const Spectrum n, k; 
    const Float m;

    Float CaculateBeckmann(Float cosThetaH) const {
        if (cosThetaH <= 0) return 0;
        Float cos2 = cosThetaH * cosThetaH;
        Float tan2 = (1.0f - cos2) / cos2;
        Float m2 = m * m;
        return std::exp(-tan2 / m2) / (Pi * m2 * cos2 * cos2);
    }
};

class CookTorranceGoldMaterial : public Material {
public:
    // Material constructor takes the textures
    CookTorranceGoldMaterial(const std::shared_ptr<Texture<Spectrum>> &n, 
                        const std::shared_ptr<Texture<Spectrum>> &k, Float m)
        : n(n), k(k), m(m) {}

    void ComputeScatteringFunctions(SurfaceInteraction *si,
                                    MemoryArena &arena,
                                    TransportMode mode,
                                    bool allowMultipleLobes) const override {
        si->bsdf = ARENA_ALLOC(arena, BSDF)(*si);
        
        // Evaluate textures to get current Spectrum values
        Spectrum n_val = n->Evaluate(*si).Clamp();
        Spectrum k_val = k->Evaluate(*si).Clamp();
        
        // Pass the values to the BRDF
        si->bsdf->Add(ARENA_ALLOC(arena, CookTorranceGoldBRDF)(n_val, k_val, m));
    }

private:
    std::shared_ptr<Texture<Spectrum>> n, k;
    Float m;
};

Material *CreateCookTorranceGoldMaterial(const TextureParams &mp) {
    Float m = mp.FindFloat("m", 0.2f);
    // Gold: n ~ [0.17, 0.35, 1.5], k ~ [3.1, 2.7, 1.9]
    std::shared_ptr<Texture<Spectrum>> n = mp.GetSpectrumTexture("n", Spectrum(0.17f));
    std::shared_ptr<Texture<Spectrum>> k = mp.GetSpectrumTexture("k", Spectrum(3.1f));
    
    return new CookTorranceGoldMaterial(n, k, m);
}

}  // namespace pbrt
