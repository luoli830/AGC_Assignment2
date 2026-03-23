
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


// materials/matte.cpp*
#include "pbrt.h"
#include "material.h"
#include "paramset.h"
#include "reflection.h"
#include "interaction.h"
#include "texture.h"
#include "interaction.h"

namespace pbrt {

class CookTorranceBRDF: public BxDF{
public:
    CookTorranceBRDF(const Spectrum &R, Float m, Float R0)  
        : BxDF(BxDFType(BSDF_REFLECTION | BSDF_GLOSSY)), 
          R(R),
          m(m), R0(R0) {}
    Spectrum f(const Vector3f &wo, const Vector3f &wi) const override{
        //1. Basic dot product in local PBRT coordinate (N is 0, 0, 1)
        Float cosThetaO = AbsCosTheta(wo); // V . N
        Float cosThetaI = AbsCosTheta(wi); // L . N
        Vector3f n(0.f, 0.f, 1.f);
        //Float cosThetaO = Dot(wo, n);
        //Float cosThetaI = Dot(wi, n);
        if (cosThetaO == 0 || cosThetaI == 0) return Spectrum(0.);

        //2. Caculate Half Vector
        Vector3f wh = wi + wo;
        if (wh.x == 0 && wh.y == 0 && wh.z == 0) return Spectrum(0.);
        wh = Normalize(wh);
        Float cosThetaH = AbsCosTheta(wh); // H . N
        //Float cosThetaH = Dot(n, wh);
        Float VoH = Dot(wo, wh);
        //3. Beckmann distribution D
        Float D = CaculateBeckmann(cosThetaH);

        //4. Geometric term G
        Float g1 = 2.f * cosThetaH * cosThetaO / VoH;
        Float g2 = 2.f * cosThetaH * cosThetaI / VoH;
        Float G = std::min({1.0f, g1, g2});

        //5. Fresnel Term - Schlick's Approximation
        Float F = R0 + (1.0f - R0) * std::pow(1.0f - VoH, 5.0f);

        return R * D * F * G / (Pi * cosThetaO * cosThetaI);

    }
    std::string ToString() const override {
        return StringPrintf("[ CookTorranceBRDF R=%s m=%f R0=%f]", 
            R.ToString().c_str(), m, R0);
    }

private:
    const Spectrum R; // Specular color
    const Float m;  //RMS slope / Roughness
    const Float R0; //Fresnel reflectance at 0 degree
    Float CaculateBeckmann(Float cosThetaH) const {
        if (cosThetaH == 0) return 0;
        Float cos2 = cosThetaH * cosThetaH;
        Float tan2 = (1.0f - cos2) / cos2;
        Float m2 = m * m;
        return std::exp(-tan2 / m2) / (Pi * m2 * cos2 * cos2);
    }

};

class CookTorranceMaterial: public Material{
public:
    CookTorranceMaterial(const std::shared_ptr<Texture<Spectrum>> &R, Float m, Float R0)
        : R(R), m(m), R0(R0) {}
    // ThreeLobeMaterial Method Definitions
    void ComputeScatteringFunctions(SurfaceInteraction *si,
                                                MemoryArena &arena,
                                                TransportMode mode,
                                                bool allowMultipleLobes) const override{
        // Perform bump mapping with _bumpMap_, if present
        //if (bumpMap) Bump(bumpMap, si);

        // Evaluate textures for _MatteMaterial_ material and allocate BRDF
        si->bsdf = ARENA_ALLOC(arena, BSDF)(*si);
        Spectrum r = R->Evaluate(*si).Clamp();
        if (!r.IsBlack()){
            si->bsdf->Add(ARENA_ALLOC(arena, CookTorranceBRDF)(r, m, R0));
        }
    }


private:
    std::shared_ptr<Texture<Spectrum>> R;
    Float m;
    Float R0;

   
};

Material *CreateCookTorranceMaterial(const TextureParams &mp) {
    std::shared_ptr<Texture<Spectrum>> r = mp.GetSpectrumTexture("R", Spectrum(0.5f));
    Float m = mp.FindFloat("m", 0.2f);
    Float R0 = mp.FindFloat("R0", 1.0f);
    
    //std::shared_ptr<Texture<Float>> bumpMap = mp.GetFloatTextureOrNull("bumpmap");
    return new CookTorranceMaterial(r, m, R0);
}


}  // namespace pbrt
