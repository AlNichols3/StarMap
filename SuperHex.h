#pragma once
#include "Hex.h"
#include <unordered_map>
#include <array>

class MegaHex;

class SuperHex :
   public Hex
{
   public:
      SuperHex(int q, int r, int s) : Hex(q, r, s) { ; }

      SuperHex(const Hex* hx) : Hex(hx->Q(), hx->R(), hx->S()) { ; }

      ~SuperHex() = default;
      std::unordered_map<int, MegaHex*> hexMap;
      std::array<SuperHex*, 6> neighbors;
      float Density() const;

      void Density(float val) { m_density = val; }

      void Generate(int mHexLenX, int mHexLenY);

      //      const MegaHex* GetMegaHex(int tag);
      const MegaHex* Center() const;

      // StarIO
      virtual void Save(std::ofstream& output) const override;

      SuperHex(std::ifstream& input);

   private:
      float m_density = -1.f;
      bool m_generated = false;
};

