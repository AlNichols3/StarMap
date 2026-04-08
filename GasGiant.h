#pragma once
#include "Body.h"
#include "Planet.h"
class GasGiant : public Body, public Planet
{
   public:
      GasGiant(const TCHAR* name, SolarSystem* ss, const TCHAR* des, OrbitCenter *orbit);
      GasGiant(const TCHAR* name, SolarSystem* ss, const TCHAR* des, OrbitCenter* orbit, TSize size);
      ~GasGiant() = default;
      virtual void BaseSize(int size=-1);
      virtual void BaseAtmosphere();
      virtual void BaseHydro();
      virtual void BaseValue();
      TSize MoonSize();
      virtual void GenSizeProfile(TCHAR* buffer, int len) const override;
      virtual void GenAtmProfile(TCHAR* buffer, int len) const override;
      virtual void GenHydroProfile(TCHAR* buffer, int len) const override;
      virtual void GenValueProfile(TCHAR* buffer, int len) const override;

      // StarIO
      virtual void Save(std::ofstream& output) const override;

      GasGiant(SolarSystem* ss, OrbitCenter* orbit, std::ifstream& input);

   private:
};

