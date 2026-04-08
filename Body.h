#pragma once
#include "Winheader.h"
#include "SolarSystem.h"
#include "OrbitCenter.h"
#include "Civilization.h"
#include "StarIO.h"
#include <vector>
#include <stdio.h>


enum TSize : char {
   s0,
   s1,
   s2,
   s3,
   s4,
   s5,
   s6,
   s7,
   s8,
   s9,
   sA,
   sB,
   sC,
   sD,
   sE,
   sF,
   sG, // Small Gas Giant
   sH, // Medium Gas Giant - will become sG after placement
   sI, // Large Gas Giant - will become sG after placement
   sR = 25,
   sS = 26
};
namespace StarPort {
   enum StarPort : unsigned char {
      A = 10,
      B = 11,
      C = 12,
      D = 13,
      E = 14,
      F = 15,
      G = 16,
      H = 17,
      X = 31,
      Y = 32
   };
}

// Trade Codes:
#define TRADE_CODE_NONE                  0x00000000
#define TRADE_CODE_AGRICULTURAL          0x00000001
#define TRADE_CODE_ASTEROID              0x00000002
#define TRADE_CODE_BARREN                0x00000004
#define TRADE_CODE_DESERT                0x00000008
#define TRADE_CODE_FLUID_OCEANS          0x00000010
#define TRADE_CODE_GARDEN                0x00000020
#define TRADE_CODE_HIGH_POPULATION       0x00000040
#define TRADE_CODE_HIGH_TECH             0x00000080
#define TRADE_CODE_ICE_CAPPED            0x00000100
#define TRADE_CODE_INDUSTRIAL            0x00000200
#define TRADE_CODE_LOW_POPULATION        0x00000400
#define TRADE_CODE_LOW_TECH              0x00000800
#define TRADE_CODE_NON_AGRICULTURAL      0x00001000
#define TRADE_CODE_NON_INDUSTRIAL        0x00002000
#define TRADE_CODE_POOR                  0x00004000
#define TRADE_CODE_RICH                  0x00008000
#define TRADE_CODE_VACUUM                0x00010000
#define TRADE_CODE_WATERWORLD            0x00020000
#define TRADE_CODE_FROZEN                0x00040000
#define TRADE_CODE_COLD                  0x00080000
#define TRADE_CODE_HOT                   0x00100000
#define TRADE_CODE_BOILING               0x00200000
#define TRADE_CODE_COLONY                0x00400000
#define TRADE_CODE_FARMING               0x00800000
#define TRADE_CODE_FREEPORT              0x01000000
#define TRADE_CODE_MILITARY_BASE         0x02000000
#define TRADE_CODE_MINING_FACILITY       0x04000000
#define TRADE_CODE_PENAL_COLONY          0x08000000
#define TRADE_CODE_RESEARCH_BASE         0x10000000


class Body : public StarIO
{
   friend class Planet;
   public:
      Body(const TCHAR* name, SolarSystem* ss);
      Body(const TCHAR* name, SolarSystem* ss, const TCHAR* des, OrbitCenter* orbit, BodyType bt);
      virtual ~Body();

      inline float Mass() const { return m_mass; }

      inline float MassSol() const { return m_mass * m_to_sol; }

      inline float Gravity() const { return m_grav; }

      inline float Radius() const { return m_diameter / 2.f; }

      inline float RadiusKM() const { return Radius() * r_to_km; }

      inline float Temperature() const { return m_temp; }

      inline void SetTemperature(float temp) { m_temp = temp; }

      inline float OrbitNo() const { return (m_orbit != nullptr ? m_orbit->OrbitNo() : 0.f); }

      inline float OrbRad() const { return (m_orbit != nullptr ? m_orbit->RadiusAU() : 0.f); }

      inline float OrbRadPD() const { return (m_orbit != nullptr ? m_orbit->RadiusPD() : 0.f); }

      inline float Eccentricity() const { return (m_orbit != nullptr ? m_orbit->Eccentricity() : 0.f); }

      inline float Period() const { return (m_orbit != nullptr ? m_orbit->Period() : 0.f); }

      inline float PeriodHr() const { return (m_orbit != nullptr ? m_orbit->PeriodHr() : 0.f); }

      inline const Body* Primary() const { return (m_orbit != nullptr ? m_orbit->PrimaryBody() : nullptr); }

      virtual void BaseSize(int size=-1) = 0;
      virtual void BaseAtmosphere() = 0;
      virtual void BaseHydro() = 0;
      virtual void BaseValue() = 0;

      virtual void GenCharacteristics(TCHAR* buffer, int len) const;
      virtual void GenSizeProfile(TCHAR* buffer, int len) const = 0;
      virtual void GenAtmProfile(TCHAR* buffer, int len) const = 0;
      virtual void GenHydroProfile(TCHAR* buffer, int len) const = 0;
      virtual void GenTempProfile(TCHAR* buffer, int len) const;
      virtual void GenValueProfile(TCHAR* buffer, int len) const = 0;

      int NumGovernments() const { return m_civ->NumGovernments(); }

      void GenPopulationProfile(TCHAR* buffer, int len) const;
      void GenPortProfile(TCHAR* buffer, int len) const;
      void GenRelationProfile(TCHAR* buffer, int len, int which) const;
      void GenGovProfile(TCHAR* buffer, int len, int which) const;
      void GenLawProfile(TCHAR* buffer, int len, int which) const;
      void GenTechProfile(TCHAR* buffer, int len, int which) const;
      void GenCultureProfile(TCHAR* buffer, int len, int which) const;
      void GenEconomyProfile(TCHAR* buffer, int len, int which) const;
      void GenMilitaryProfile(TCHAR* buffer, int len, int which) const;

      void GenTradeCodes();
      void Complete();

      int TradeCode() const { return m_trade_code; }

      const wchar_t* TradeCodeString() const { return m_TradeCode.c_str(); }

      float HZCODelta() const;
      float HZCORatio() const;
      float HZCORatioAU() const;
      void BaseOrbLimits();

      inline size_t Satellites() const { return m_orbits.size(); }

      inline const Body* Satellite(int i) const { return m_orbits[i]->OrbitalBody(); }

      inline const TCHAR* Name() const { return m_name; }

      inline void Name(const TCHAR* name) { swprintf(m_name, 100, L"%s", name); }

      inline const TCHAR* Designation() const { return m_des; }

      inline void Designation(const TCHAR* des) { swprintf(m_des, 8, L"%s", des); }

      inline void SetUWP() {
         swprintf(m_UWP, 10, L"%s%s%s%s%s%s%s-%s", StarPort(), Size(), Atmosphere(), Hydro(),
                  Population(), Government(), Law(), TechLevel());
         GenTradeCodes();
      }

      inline const TCHAR* UWP() const { return m_UWP; }

      inline BodyType BType() const { return m_bt; }

      inline void BType(BodyType bt) { m_bt = bt; }

      inline SolarSystem* GetSS() const { return m_ss; }

      inline OrbitCenter* GetOrbitCenter() const { return m_orbit; }

      inline void setOrbitCenter(OrbitCenter* orbit) { m_orbit = orbit; }

      //inline Star* GetPrimary() const { return m_ss->Primary(); }

      inline int SizeNo() const { return m_size; }

      inline int AtmosphereNo() const { return m_atmosphere; }

      inline int HydroNo() const { return m_hydro; }

      inline int PopulationNo() const { return (m_civ != nullptr ? m_civ->m_pop : 0); }

      inline int GovernmentNo() const { return (m_civ != nullptr ? m_civ->m_gov : 0); }

      inline int LawNo() const { return (m_civ != nullptr ? m_civ->m_law : 0); }

      inline int TechNo() const { return (m_civ != nullptr ? m_civ->m_tech : 0); }

      inline unsigned char StarPortNo() const { return(m_civ != nullptr ? m_civ->m_port : StarPort::X); }

      inline int HabitabilityNo() const { return m_habitability; }

      inline int ResourceNo() const { return m_resource; }

      inline const TCHAR* Size() const { return eHex[m_size]; }

      inline const TCHAR* Atmosphere() const { return eHex[m_atmosphere]; }

      inline const TCHAR* Hydro() const { return eHex[m_hydro]; }

      inline const TCHAR* Population() const { return eHex[(m_civ != nullptr ? m_civ->m_pop : 0)]; }

      inline const TCHAR* Government() const { return eHex[(m_civ != nullptr ? m_civ->m_gov : 0)]; }

      inline const TCHAR* Law() const { return eHex[(m_civ != nullptr ? m_civ->m_law : 0)]; }

      inline const TCHAR* TechLevel() const { return eHex[(m_civ != nullptr ? m_civ->m_tech : 0)]; }

      inline const TCHAR* StarPort() const { return eHex[(m_civ != nullptr ? m_civ->m_port : StarPort::X)]; }

      inline const TCHAR* Habitability() const { return eHex[m_habitability]; }

      Body* BestBody()  ;

      float Value() const { return m_value; }

      float BioValue() const { return m_bio_value; }

      float ResourceValue() const;
      float HabitabilityValue() const;
      float BiologicalValue() const;

      virtual bool Sophont() const { return false; }

      void AddCiv(CivInit type);

      void FindImportant(std::vector<const Body*> &important) const;

      inline void CheckTech(unsigned short newMin) { m_min_tech = std::max(m_min_tech, newMin); }

      inline int MinTech() const { return m_min_tech; }

      static std::vector<const TCHAR*> eHex;

      // StarIO
      virtual void Save(std::ofstream& output) const override;

      Body(SolarSystem* ss, OrbitCenter* orbit, std::ifstream & input);
      // IO Factory
      static Body* Factory(SolarSystem* ss, OrbitCenter* orbit, std::ifstream& input);


   protected:
      // size pt pt 1
      SolarSystem* m_ss; // copy of system pointer
      OrbitCenter* m_orbit; // copy of orbit
      std::vector<const OrbitCenter*> m_orbits;
      // size driven quantities
      float m_diameter;
      float m_density;
      float m_mass;
      float m_grav=0.f;
      // atmospheric quantities
      float m_pressure;

      float m_temp; // absorbed temperature
      float m_hillSphere=0.f;
      float m_rocheLimit=0.f;
      float r_to_km = 1.f;
      float m_to_sol = 1.f;
      float m_albedo = 0.f;
      float m_green = 0.f;
      float m_value = 0.f;
      float m_bio_value = 0.f;

      TCHAR m_name[100];
      TCHAR m_des[8];
      TCHAR m_UWP[10];
      BodyType m_bt;
      TSize m_size;
      unsigned short m_atmosphere;
      unsigned short m_hydro;
      unsigned short m_habitability = 0;
      unsigned short m_resource = 0;
      unsigned short m_min_tech = 0;

      Civilization* m_civ;
      int m_trade_code;   // compute
      std::wstring m_TradeCode;
};

