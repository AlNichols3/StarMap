#pragma once
#include <vector>
#include <array>
#include "OrbitCenter.h"
#include "StarIO.h"
class Hex;
class Star;
class SolarHex;


class SolarSystem : StarIO
{
   public:
      SolarSystem(Hex* hex);
      ~SolarSystem();
      Star* Primary() const { return m_stars[0]->PrimaryStar(); }

      OrbitCenter* GetStarOrbit(int i) { return m_stars[i]; }

      Star* GetStar(int i) const { return m_stars[i]->OrbitalStar(); }

      OrbitCenter* CheckCompanion(OrbitCenter* star);
      OrbitCenter* AddSecondaryStar(OrbitCenter* primaryOrbit, int second, float dist);

      inline size_t Stars() const { return m_stars.size(); }

      inline unsigned short GasGiants() const { return m_numGG; }

      inline unsigned short Belts() const { return m_numBelt; }

      inline unsigned short Rocks() const { return m_numRock; }

      inline unsigned short Resources() const { return m_resource; }

      inline unsigned short Habitability() const { return m_habitability; }

      inline unsigned short Biology() const { return m_biovalue; }

      float Luminousity() const { return sStruct[m_maxorb-1]->Luminosity(); }

      Body* BestBody() const;
      int NumSophont() const;

      void ComputeResources();

      std::vector<const Body*> valuedBodies;
      std::array<std::vector<SolarSystem*>, 6> jumpList;
      std::array<std::vector<SolarSystem*>, 6> connectList;
      const Hex* GetHex() const { return m_hex; }

      // StarIO
      virtual void Save(std::ofstream& output) const override;

      SolarSystem(Hex* hex, std::ifstream& input);
      void WalkTree(OrbitCenter* top, int spot);

   private:
      int BaselineNumberDMs(OrbitCenter* primaryOrbit, int worldcount, int numsec);

      Hex* m_hex;
      // up to 4 levels of star - primary, close, near, far
      // plus possible companion for each
      unsigned char m_maxorb;
      std::array<OrbitCenter*, 4> sStruct;
      std::vector<OrbitCenter*> m_stars;
      unsigned short m_numGG;
      unsigned short m_numBelt;
      unsigned short m_numRock;
      unsigned short m_resource = 0;
      unsigned short m_habitability = 0;
      unsigned short m_biovalue = 0;
};

