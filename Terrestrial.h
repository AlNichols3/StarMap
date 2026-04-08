#pragma once
#include "Body.h"
#include "Planet.h"
#include "Taint.h"
struct AtmObj {
   short code;
   short den; // 0 - None; 1 - Trace ; 2 - Very Thin ; 3 - Thin ; 4 - Standard ; 5 - Dense ; 6 - Very Dense ; 7 - Extreme Dense ; 8 - Very Extreme Dense ; 9 - Crushing Dense ( -1 - something else decides )
   short taint; // -1 no ; 0 maybe ; 1 yes
   bool exotic;
   bool corrosive;
   bool insidious;
   bool unusual;
   short temp; // -1 cold ; 0 normal ; 1 hot
};
class Terrestrial : public Body, public Planet
{
   friend Taint;
   public:
      Terrestrial(const TCHAR* name, SolarSystem* ss, const TCHAR* des, OrbitCenter* orbit);
      Terrestrial(const TCHAR* name, SolarSystem* ss, const TCHAR* des, OrbitCenter* orbit, TSize size);
      ~Terrestrial();
      virtual void BaseSize(int size=-1);
      virtual void BaseAtmosphere();
      virtual void BaseHydro();
      void BaseTemp();
      void BaseBiology();
      void BaseResource();
      virtual void BaseValue();
      TSize MoonSize();

      bool Sophont() const override { return m_bio_L_sophont; }

      virtual void GenSizeProfile(TCHAR* buffer, int len) const override;
      virtual void GenAtmProfile(TCHAR* buffer, int len) const override;
      virtual void GenHydroProfile(TCHAR* buffer, int len) const override;
      virtual void GenTempProfile(TCHAR* buffer, int len) const override;
      virtual void GenValueProfile(TCHAR* buffer, int len) const override;
      void GenBioProfile(TCHAR* buffer, int len) const;

      // StarIO
      virtual void Save(std::ofstream& output) const override;

      Terrestrial(SolarSystem* ss, OrbitCenter* orbit, std::ifstream& input);

   private:
      void BaseHabitability();

      // Atmosphere
      AtmObj m_atm;
      float m_o2;
      unsigned short m_sub;
      unsigned short m_hazard;
      std::vector<Taint*> m_taints;
      // Hydro
      unsigned short m_hydro_dist;
      unsigned short m_HydroExact = 0;
      // Temperature
      float m_min_temp;
      float m_max_temp;
      // Biology
      unsigned short m_bio_mass;
      unsigned short m_bio_complex;
      bool m_bio_L_sophont = false; // living
      bool m_bio_E_sophont = false; // extinct
      unsigned short m_bio_diversity;
      unsigned short m_bio_compatibility;
      //
      unsigned short m_refuel;
};

