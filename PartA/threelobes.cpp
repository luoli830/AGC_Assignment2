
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

class CustomLobeBRDF: public BxDF{
public:
    CustomLobeBRDF(const Spectrum &Kd, Float grazingDeg, Float boostFac, 
                   const Spectrum &Ks, Float a, Float p, 
                   const Spectrum &Kb, Float b, Float q)  
        : BxDF(BxDFType(BSDF_REFLECTION | BSDF_DIFFUSE)), 
          Kd(Kd),
          grazingDeg(grazingDeg),
          boostFac(boostFac),
          Ks(Ks), a(a), p(p),
          Kb(Kb), b(b), q(q) {}
    Spectrum f(const Vector3f &wo, const Vector3f &wi) const override{
        // Lobe 1: diffuse like boost grazing degree if wi or wo > 70 e.g. scale by boostFac 
        const Float cosThresh = std::cos(Radians(grazingDeg));
        const Float cosI = AbsCosTheta(wi);
        const Float cosO = AbsCosTheta(wo);
        const bool grazing = (cosI < cosThresh) || (cosO < cosThresh);
        const Float scale = grazing ? boostFac : 1.f;
        Spectrum f1 = Kd * InvPi * scale;

        // Lobe 2: mirror like specular reflection, define Gaussian in (1 - dot)
        // wo, wi are in BSDF local coordinates (normal == (0,0,1))
        Vector3f n(0.f, 0.f, 1.f);
        Vector3f wr = Reflect(wo, n);
        //Vector3f wr = Reflect(wo);
        Float m = std::max(0.f, Dot(wi, wr));
        Float s2 = 1.f - m;
        Float specRim = std::exp(-p * s2 * s2);   // p control specular width
        Spectrum f2 = Ks * a * specRim;  // a control gain
        
        //Lobe 3: back-scattering around incident direction, same Gaussian in (1 - dot)
        Float h = std::max(0.f, Dot(wo, wi));
        Float s3 = 1.f - h;
        Float scatterRim = std::exp(-q * s3 * s3);
        Spectrum f3 = Kb * b * scatterRim;
        return f1;
        return f1 + f2;
        return f1 + f2 + f3;
    }
    std::string ToString() const override {
        return StringPrintf("[ CustomLobeBRDF Kd=%s grazingDeg=%f boostFac=%f Ks=%s a=%f p=%f Kb=%s b=%f q=%f]", 
            Kd.ToString().c_str(), grazingDeg, boostFac, Ks.ToString().c_str(), a, p, b, q);
    }

private:
    const Spectrum Kd;
    const Float grazingDeg;
    const Float boostFac;
    const Spectrum Ks;
    const Float a;
    const Float p;
    const Spectrum Kb;
    const Float b;
    const Float q;
};

class ThreeLobeMaterial: public Material{
public:
    ThreeLobeMaterial(
        //const std::shared_ptr<Texture<Spectrum>> &Kd,
        //              const std::shared_ptr<Texture<Float>> &grazingDeg,
        //              const std::shared_ptr<Texture<Float>> &boostFac,
        //              const std::shared_ptr<Texture<Float>> &bumpMap,
                      const std::shared_ptr<Texture<Spectrum>> &Kd, Float grazingDeg, Float boostFac, 
                   const std::shared_ptr<Texture<Spectrum>> &Ks, Float a, Float p, 
                   const std::shared_ptr<Texture<Spectrum>> &Kb, Float b, Float q
                    )
        : //Kd(Kd),
          //grazingDeg(grazingDeg),
          //boostFac(boostFac),
          //bumpMap(bumpMap),
          Kd(Kd),
          grazingDeg(grazingDeg),
          boostFac(boostFac),
          Ks(Ks), a(a), p(p),
          Kb(Kb), b(b), q(q){}
    // ThreeLobeMaterial Method Definitions
    void ComputeScatteringFunctions(SurfaceInteraction *si,
                                                MemoryArena &arena,
                                                TransportMode mode,
                                                bool allowMultipleLobes) const override{
        // Perform bump mapping with _bumpMap_, if present
        //if (bumpMap) Bump(bumpMap, si);

        // Evaluate textures for _MatteMaterial_ material and allocate BRDF
        si->bsdf = ARENA_ALLOC(arena, BSDF)(*si);
        Spectrum kd = Kd->Evaluate(*si).Clamp();
        Spectrum ks = Ks->Evaluate(*si).Clamp();
        Spectrum kb = Kb->Evaluate(*si).Clamp();
        //Float sig = Clamp(sigma->Evaluate(*si), 0, 90);
        //Float angle = grazingDeg ? grazingDeg->Evaluate(*si): 70.f;
        //Float boost = boostFac ? boostFac->Evaluate(*si): 1.1f;
        si->bsdf->Add(ARENA_ALLOC(arena, CustomLobeBRDF)(kd, grazingDeg, boostFac, ks, a, p, kb, b, q));
        //if (!.IsBlack()) {
        //    si->bsdf->Add(ARENA_ALLOC(arena, CustomLobeBRDF)(kd, angle, boost, ks, a, p, kb, b, q));
            // if (sig == 0)
            //     si->bsdf->Add(ARENA_ALLOC(arena, CustomLobeBRDF)(r));
            // else
            //     si->bsdf->Add(ARENA_ALLOC(arena, OrenNayar)(r, sig));
        //}
    }



private:
    std::shared_ptr<Texture<Spectrum>> Kd;
    Float grazingDeg;
    Float boostFac;

    //std::shared_ptr<Texture<Float>> bumpMap;
    std::shared_ptr<Texture<Spectrum>> Ks;
    Float a;
    Float p;
    std::shared_ptr<Texture<Spectrum>> Kb;
    Float b;
    Float q;
};

Material *CreateThreeLobeMaterial(const TextureParams &mp) {
    std::shared_ptr<Texture<Spectrum>> Kd = mp.GetSpectrumTexture("Kd", Spectrum(0.5f));
    Float grazingDeg = mp.FindFloat("grazingDeg", 70.f);
    Float boostFac = mp.FindFloat("boostFac", 1.1f);
    std::shared_ptr<Texture<Spectrum>> Ks = mp.GetSpectrumTexture("Ks", Spectrum(0.f));
    Float a = mp.FindFloat("a", 1.f);
    Float p = mp.FindFloat("p", 10.f);
    std::shared_ptr<Texture<Spectrum>> Kb = mp.GetSpectrumTexture("Kb", Spectrum(0.f));
    Float b = mp.FindFloat("b", 1.f);
    Float q = mp.FindFloat("q", 10.f);
    //std::shared_ptr<Texture<Float>> bumpMap = mp.GetFloatTextureOrNull("bumpmap");
    return new ThreeLobeMaterial(Kd, grazingDeg, boostFac, Ks, a, p, Kb, b, q);
}


}  // namespace pbrt
