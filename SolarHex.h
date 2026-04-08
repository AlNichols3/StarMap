#pragma once
#include "Hex.h"

class SolarSystem;

class SolarHex :
   public Hex
{
   public:
      SolarHex(int q, int r, int s);

      ~SolarHex();
      void AddSolarSystem(SolarSystem* system) { m_system = system; }

      SolarSystem* GetSolarSystem() const { return m_system; }

      int MegaHexTag() const { return m_megaHex->Tag(); }

      const Hex* MegaHex() { return m_megaHex; }

      // StarIO
      virtual void Save(std::ofstream& output) const override;

      SolarHex(std::ifstream& input);

   private:
      SolarSystem* m_system = nullptr;
      const Hex* m_megaHex;
};

