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

#ifndef PBRT_MATERIALS_THREELOBES_H
#define PBRT_MATERIALS_THREELOBES_H

// materials/threelobes.h*
#include "pbrt.h"
#include "material.h"
//#include "texture.h"

namespace pbrt {

// Forward declarations
// class TextureParams;
class CustomLobeBRDF: public BxDF{
public:
    CustomLobeBRDF(const Spectrum &Kd, Float grazingDeg, Float boostFac,
                   const Spectrum &Ks, Float a, Float p, 
                   const Spectrum &Kb, Float b, Float q);
    Spectrum f(const Vector3f &wo, const Vector3f &wi) const;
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

// ThreeLobeMaterial Declarations
class ThreeLobeMaterial : public Material {
  public:
    ThreeLobeMaterial(//const std::shared_ptr<Texture<Spectrum>> &Kd,
                      //const std::shared_ptr<Texture<Float>> &grazingDeg,
                      //const std::shared_ptr<Texture<Float>> &boostFac,
                      //const std::shared_ptr<Texture<Float>> &bumpMap
                    const std::shared_ptr<Texture<Spectrum>> &Kd, Float grazingDeg, Float boostFac, 
                   const std::shared_ptr<Texture<Spectrum>> &Ks, Float a, Float p, 
                   const std::shared_ptr<Texture<Spectrum>> &Kb, Float b, Float q);

    void ComputeScatteringFunctions(SurfaceInteraction *si, MemoryArena &arena,
                                    TransportMode mode,
                                    bool allowMultipleLobes) const override;

  private:
    //std::shared_ptr<Texture<Spectrum>> Kd;
    //std::shared_ptr<Texture<Float>> grazingDeg;
    //std::shared_ptr<Texture<Float>> boostFac;
    //std::shared_ptr<Texture<Float>> bumpMap;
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

Material *CreateThreeLobeMaterial(const TextureParams &mp);

}  // namespace pbrt

#endif  // PBRT_MATERIALS_THREELOBES_H
