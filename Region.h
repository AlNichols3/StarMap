#pragma once
#include <array>
#include <unordered_map>
#include "StarIO.h"


class MegaHex;
class SuperHex;
class SolarHex;
class SolarSystem;

class Region : StarIO
{
   public:
      Region(int sizeX, int sizeY);
      ~Region();
      void Step();

      void SetDensity();
      void Populate();
      void FindJumps(SolarHex* hx, SolarSystem* md, int dist);
      void FindJumps();

      std::unordered_map<int, SolarHex*> hexMap;
      std::unordered_map<int, MegaHex*> mHexMap;
      std::unordered_map<int, SuperHex*> sHexMap;

      // StarIO
      void Save(std::ofstream& output) const override;

      Region(std::ifstream& input);

   private:
      float Flip(int i, int j);
      void ValidJump(SolarSystem* from, int tag, int dist);
      bool FoundPath(SolarSystem* other, int dist, SolarSystem* from);

      MegaHex* MHex(int i, int j) const { return m_map[i][j]; }

      SuperHex* SHex(int i, int j) const { return m_sMap[i][j]; }


      std::vector<std::vector < SuperHex*> > m_sMap;
      std::vector<std::vector<MegaHex*> > m_map;
      std::vector<std::vector<int> > m_count; // number of true neighbors
      float m_energy;
      int m_on;
      int hexLenX;
      int hexLenY;
      int mHexLenX;
      int mHexLenY;
      int sHexLenX;
      int sHexLenY;
};

