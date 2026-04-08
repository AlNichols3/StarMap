#pragma once
#include "Body.h"
class Planet : private StarIO
{
   friend Body;
   friend Civilization;
   public:
      Planet(Body* body);
      ~Planet() = default;
      void BaseDay();
      int BaseNumMoons();
      int SignificantMoonCount();
      int LargeMoonCount();
      int LargeMoonSizeSum();
      bool LockedMoons();
      void AdjustDay();

      const TCHAR* DayProfile() const { return m_dayProfile; }

      // StarIO
      virtual void Save(std::ofstream& output) const override;

      Planet(Body * body, std::ifstream& input);
   protected:
      int GeneralLockDMs();
      int PlanetToSolarLockDMs();
      int MoonToPlanetLockDMs();
      int PlanetToMoonLockDMs(const Body* moon);
      int LockRoll(int dm);

      Body* m_body;
      // rotation
      float m_siderial_day; // Hours
      float m_days_year;
      float m_solar_day=0.f; // Hours
      float m_tilt;
      unsigned short m_tidalLock = 0; // 0 - Not locked ; 1 - 1:1, 2 : 3:2
      TCHAR m_dayProfile[50];
};

