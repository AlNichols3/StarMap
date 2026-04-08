#pragma once
#include "Winheader.h"
#include "vector"
#include "StarIO.h"
class Body;
class Star;
class OrbitCenter;
class SolarSystem;

enum OrbitType : char {
   Standard,
   Random,
   Eccentric,
   Inclined,
   Retrograde,
   TrojanLead,
   TrojanTrail
};

namespace Orbit {
   enum CenterType : char {
      Center, // another center
      Body,   // an actual object
      Star,   // a star
      Empty
   };
}

enum BodyType : char {
   BTStar,
   BTGas,
   BTRock,
   BTBelt,
   BTCenter,
   BTEmpty
};

union CenterObject {
   OrbitCenter* center;
   Body* body;
   Star* star;
};

class OrbitCenter : StarIO
{
   public:
      OrbitCenter(const TCHAR* name, Star* star); // produces the core orbit center
      OrbitCenter(const TCHAR* name, OrbitCenter* primary, float radiusON, OrbitType ot = OrbitType::Standard);
      OrbitCenter(const TCHAR* name, Body* center, float radiusPD, OrbitType ot = OrbitType::Standard);
      virtual ~OrbitCenter() ;

      float BaseEccentricity(int dm = 0);

      void PlaceStar(Star* star);
      void PlaceCenter(OrbitCenter* other);
      void PlaceBody(Body* body, BodyType bt);

      Star* PrimaryStar();
      Star* OrbitalStar();

      OrbitCenter* PrimaryOrbit() { return (m_p_type == Orbit::Center ? m_primary.center : nullptr); }

      OrbitCenter* OtherOrbit() { return (m_o_type == BTCenter ? m_other.center : nullptr); }

      Body* PrimaryBody() const;
      Body* OrbitalBody() const;

      void OrbitalBody(Body* b, BodyType bt) {
         if (bt == m_o_type) {
            m_other.body = b;
         }
      }

      Orbit::CenterType CenterType() { return m_p_type; }

      BodyType OtherType() { return m_o_type; }

      void OtherType(BodyType ot) { m_o_type = ot; }

      inline float Luminosity() { return m_luminosity; }

      //inline float Temperature() { return 279.f * (float)pow(m_t4, 0.25f); }
      inline float T4() { return m_t4; }

      inline float Mass() { return m_mass; }

      inline float MAO() const { return m_mao; }

      inline float MXO() const { return m_mxo; }

      inline float HZCO() const { return m_hzco; }

      float HZCODelta();
      float HZCORatio();
      float HZCORatioAU();

      inline float MORange() const { return std::max(0.f, m_mxo - m_mao); }

      static float ToOrbitNo(float ToAU);
      static float ToAU(float orb);

      static float KMToOrbitNo(float km) { return km / (0.4f*149597870.9f); }

      inline const TCHAR* Name() { return m_name; }

      inline float OrbitNo() const { return m_orbit; }

      inline float RadiusAU() const { return m_r_AU; }

      inline float RadiusKM() const { return RadiusAU() * 149597870.9f; }

      float RadiusPD() const;

      inline float Eccentricity() const { return m_e; }

      inline void Eccentricity(float e) { m_e = e; }

      inline float Period() { return (float)sqrt(pow(m_r_AU, 3) / m_mass); }

      inline float PeriodHr() { return Period()*8766.f; }

      float BaselineOrbitNumber(int world_count, int sbon);

      const float Spread() { return m_spread; }

      void Spread(float spread) { m_spread = spread; }

      int StarCount();

      // StarIO
      virtual void Save(std::ofstream& output) const override;

      OrbitCenter(SolarSystem* ss, OrbitCenter* orbit, std::ifstream& input);

   private:
      SolarSystem* m_ss;
      TCHAR m_name[20];
      Orbit::CenterType m_p_type;
      BodyType m_o_type;
      CenterObject m_primary;
      CenterObject m_other;
      OrbitType m_ot;
      float m_orbit = 0.f; // Orbit Number
      float m_r_AU = 0.f;  // Orbit in AU
      float m_e = 0.f;  // Eccentricity
      float m_mass = 0.f; // mass of the objects in orbit
      //float m_per = 0.f;   // Period
      float m_luminosity = 0.f; // combined luminosity of pair
      float m_t4 = -1.f; // temperature associated with luminosity of primary
      float m_mao; // Minimum Acceptable Orbit
      float m_hzco; // Habitable Zone Center Orbit
      float m_mxo = 20.f; // Maximum Allowed Orbit
      float m_spread;
      float m_sbo;
      int m_sbon;
};

