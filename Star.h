#pragma once
#include "Body.h"
class OrbitCenter;

// Sol Rad = 0.00465 AU. take diam/2*0.0465
constexpr float solradToAU = 0.00465f;
enum SType : char {
   Hot = -2,
   Special = -1,
   O = 0,
   B = 1,
   A = 2,
   F = 3,
   G = 4,
   K = 5,
   M = 6
};
enum SClass : char {
   Peculiar = -2,
   Giants = -1,
   Ia = 0,
   Ib = 1,
   II = 2,
   III = 3,
   IV = 4,
   V = 5,
   VI = 6,
   BD = 7,    /// Brown Dwarf
   N = 8,     /// Nebula
   Proto = 9,    /// Protostar
   Prim = 10,    /// Primordial
   SC = 11,    /// Star Cluster
   D = 12,    /// White Dwarf
   BH = 13,    /// Black Hole
   PSR = 14,    /// Pulsar
   NS = 15,    /// Neutron Star
   Anomaly = 16
};
enum SecOp : char {
   SOOther = 0,
   SORandom = 1,
   SOLesser = 2,
   SOSibling = 3,
   SOTwin = 4
};
enum NPType : char {
   Secondary,
   Companion,
   PostStellar
};
class Star : public Body
{
   public:
      Star(const TCHAR* name, SolarSystem* ss, int tdm);
      Star(const TCHAR* name, SolarSystem* ss, const TCHAR* des, NPType npType, OrbitCenter *orbit = nullptr);
      ~Star() = default;

      inline SClass Class() const { return m_class; }

      inline SType Type() const { return m_type; }

      inline unsigned char Sub() const { return m_sub; }

      inline float Luminosity() const { return m_luminosity; }

      inline float Age() const { return m_age; }

      inline float Lifetime() const { return m_life; }

      int SecondaryModifier() const;
      COLORREF Color() const;

      void AddOrbit(OrbitCenter* orbit) { m_orbits.push_back(orbit); }

      // default results that aren't important
      virtual void BaseSize(int size=-1);
      virtual void BaseAtmosphere();
      virtual void BaseHydro();

      virtual void BaseValue() {; }

      virtual void GenCharacteristics(TCHAR* buffer, int len) const override;
      virtual void GenSizeProfile(TCHAR* buffer, int len) const override;
      virtual void GenAtmProfile(TCHAR* buffer, int len) const override;
      virtual void GenHydroProfile(TCHAR* buffer, int len) const override;

      virtual void GenValueProfile(TCHAR* buffer, int len) const override { swprintf_s(buffer, len, L"Star"); }

      // StarIO
      virtual void Save(std::ofstream& output) const override;

      Star(SolarSystem* ss, OrbitCenter* orbit, std::ifstream& input);
   private:
      float BaseTemperature() const;
      float BaseMass() const;
      float BaseDiameter() const;
      void BaseType(int tdm, bool peculiar);
      SType FindType(SClass sClass) const;
      void BaseCharacter();

      SClass m_class;
      SType m_type;
      unsigned char m_sub;
      float m_luminosity;
      float m_age;
      float m_life;
};

