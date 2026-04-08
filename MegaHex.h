#pragma once
#include "Hex.h"
#include <unordered_map>
#include <array>

class SolarHex;

class MegaHex :
   public Hex
{
   public:
      MegaHex(int q, int r, int s);
      MegaHex(const Hex* hx);
      ~MegaHex();
      std::unordered_map<int, SolarHex*> hexMap;
      float Density();
      void Generate(int hexLenX, int hexLenY);
      const SolarHex* GetSolarHex(int tag, int hexLenX, int hexLenY);

      const Hex* SuperHex() const { return m_superHex; }

      int SuperHexTag() const { return m_superHex->Tag(); }

      void IDensity(int val) { m_density = val; }

      int IDensity() { return m_density; }

      // StarIO
      virtual void Save(std::ofstream& output) const override;

      MegaHex(std::ifstream& input);

   public:

      std::array<MegaHex*, 6> neighbors;
      std::unordered_map<int, SolarHex*> allHexMap;
   private:
      int m_density = 1;
      bool m_generated = false;
      const Hex* m_superHex;
};

