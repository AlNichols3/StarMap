#include "Region.h"
#include "MegaHex.h"
#include "SuperHex.h"
#include "SolarHex.h"
#include "SolarSystem.h"
#include "Dice.h"
#include "StarMapWindow.h"

#include <algorithm>

Region::Region(int sizeX, int sizeY)
{
   hexLenX = sizeX;
   hexLenY = sizeY;
   mHexLenX = (hexLenX + 1) / 5 + 1;
   mHexLenY = (hexLenY + 2) / 5 + 1;
   sHexLenX = (mHexLenX + 1)/ 5 + 1;
   sHexLenY = (mHexLenY + 2) / 5 + 1;

   //    std::vector<std::vector < SuperHex*> > m_sMap;
   //    std::vector<std::vector<MegaHex*> > m_map;
   //    std::vector<std::vector<int> > m_count; // number of true neighbors
   m_map.resize(mHexLenX);
   m_count.resize(mHexLenX);
   for (int i = 0; i < mHexLenX; ++i) {  // left right
      m_map[i].reserve(mHexLenY);
      m_count[i].reserve(mHexLenY);
      for (int j = 0; j < mHexLenY; ++j) { //up down
         m_map[i].push_back(nullptr);
         m_count[i].push_back(0);
      }
   }
   // generate super hex map
   m_sMap.resize(sHexLenX);
   for (int i = 0; i < sHexLenX; ++i) { // left right
      m_sMap[i].reserve(sHexLenY);
      for (int j = 0; j < sHexLenY; ++j) { //up down
         int q = j + 1 - (i) / 2;
         int r = i + 1;
         int s = -q - r;
         SuperHex *sx = new SuperHex(q, r, s);
         sx->Generate(mHexLenX, mHexLenY);
         for (auto& m : sx->hexMap) {
            MegaHex* mx = m.second;
            mx->IDensity((dice::D1() > 3 ? 1 : 0));
            m_map[mx->I()-1][mx->J()-1] = mx;
         }
         m_sMap[i].push_back(sx);
      }
   }
   // generate map
   // add connections
   m_energy = 0.f;
   m_on = 0;
   for (int i = 0; i < mHexLenX; ++i) { // left right
      for (int j = 0; j < mHexLenY; ++j) {  //up down
         MegaHex* center = m_map[i][j];
         if (center != nullptr) {
            int jAdjOffset = i % 2;
            int n = 0;
            if (j > 1 && m_map[i][j - 1] != nullptr) {
               center->neighbors[0] = m_map[i][j - 1];
               m_count[i][j] += m_map[i][j - 1]->IDensity();
            }
            if (i + 1 < mHexLenX && j + jAdjOffset > 0 && m_map[i + 1][j + jAdjOffset - 1] != nullptr) {
               center->neighbors[1] = m_map[i + 1][j + jAdjOffset - 1];
               m_count[i][j] += m_map[i + 1][j + jAdjOffset - 1]->IDensity();
               ++n;
            }
            if (i + 1 < mHexLenX && j + jAdjOffset < mHexLenY && m_map[i + 1][j + jAdjOffset] != nullptr) {
               center->neighbors[2] = m_map[i + 1][j + jAdjOffset];
               m_count[i][j] += m_map[i + 1][j + jAdjOffset]->IDensity();
               ++n;
            }
            if (j + 1 < mHexLenY && m_map[i][j + 1] != nullptr) {
               center->neighbors[3] = m_map[i][j + 1];
               m_count[i][j] += m_map[i][j + 1]->IDensity();
               ++n;
            }
            if (i > 0 && j + jAdjOffset < mHexLenY && m_map[i - 1][j + jAdjOffset] != nullptr) {
               center->neighbors[4] = m_map[i - 1][j + jAdjOffset];
               m_count[i][j] += m_map[i - 1][j + jAdjOffset]->IDensity();
               ++n;
            }
            if (i > 0 && j + jAdjOffset > 0 && m_map[i - 1][j + jAdjOffset - 1] != nullptr) {
               center->neighbors[5] = m_map[i - 1][j + jAdjOffset - 1];
               m_count[i][j] += m_map[i - 1][j + jAdjOffset - 1]->IDensity();
               ++n;
            }
            m_energy += (1 - 2 * m_map[i][j]->IDensity()) * (2 * m_count[i][j] - n);
            m_on += m_map[i][j]->IDensity();
         }
      }
   }

   // Super Hex neighbors
   for (int i = 0; i < sHexLenX; ++i) { // left right
      for (int j = 0; j < sHexLenY; ++j) { //up down
         SuperHex* center = m_sMap[i][j];
         int jAdjOffset = i % 2;
         if (j > 1) {
            center->neighbors[0] = m_sMap[i][j - 1];
         }
         if (i < sHexLenX-1 && j + jAdjOffset > 0) {
            center->neighbors[1] = m_sMap[i + 1][j + jAdjOffset - 1];
         }
         if (i < sHexLenX-1 && j + jAdjOffset < sHexLenY) {
            center->neighbors[2] = m_sMap[i + 1][j + jAdjOffset];
         }
         if (j < sHexLenY-1) {
            center->neighbors[3] = m_sMap[i][j + 1];
         }
         if (i > 0 && j + jAdjOffset < sHexLenY) {
            center->neighbors[4] = m_sMap[i - 1][j + jAdjOffset];
         }
         if (i > 0 && j + jAdjOffset > 0) {
            center->neighbors[5] = m_sMap[i - 1][j + jAdjOffset - 1];
         }
      }
   }

   // put all super hexes into super hex map
   for (int i = 0; i < sHexLenX; ++i) {
      for (int j = 0; j < sHexLenY; ++j) {
         SuperHex* sx = SHex(i, j);
         sHexMap[sx->Tag()] = sx;
      }
   }
   // put all mega hexes into mega hex map
   for (int i = 0; i < mHexLenX; ++i) {
      for (int j = 0; j < mHexLenY; ++j) {
         MegaHex* mx = MHex(i, j);
         if (mx != nullptr) {
            mHexMap[mx->Tag()] = mx;
         }
      }
   }
}

Region::~Region()
{
   for (auto& s : m_sMap) {
      s.clear();
   }
   for (auto& m : m_map) {
      m.clear();
   }
   for (auto& s : sHexMap) {
      delete s.second;
   }
   for (auto& m : mHexMap) {
      delete m.second;
   }
   for (auto& h : hexMap) {
      delete h.second;
   }
}

float Region::Flip(int i, int j) {
   int jAdjOffset = i % 2;
   float energy = 0.f;
   int delta = 0;
   MegaHex* center = m_map[i][j];
   if (center != nullptr) {
      center->IDensity(1 - center->IDensity());
      if (center->IDensity() == 1) {
         ++m_on;
         delta = 1;
      }
      else {
         --m_on;
         delta = -1;
      }
      int n = 0;
      if (j > 1 && m_map[i][j - 1] != nullptr) {
         m_count[i][j - 1] += delta;
         ++n;
      }
      if (i + 1 < mHexLenX && j + jAdjOffset > 0 && m_map[i + 1][j + jAdjOffset - 1] != nullptr) {
         m_count[i + 1][j + jAdjOffset - 1] += delta;
         ++n;
      }
      if (i + 1 < mHexLenX && j + jAdjOffset < mHexLenY && m_map[i + 1][j + jAdjOffset] != nullptr) {
         m_count[i + 1][j + jAdjOffset] += delta;
         ++n;
      }
      if (j + 1 < mHexLenY && m_map[i][j + 1] != nullptr) {
         m_count[i][j + 1] += delta;
         ++n;
      }
      if (i > 0 && j + jAdjOffset < mHexLenY && m_map[i - 1][j + jAdjOffset] != nullptr) {
         m_count[i - 1][j + jAdjOffset] += delta;
         ++n;
      }
      if (i > 0 && j + jAdjOffset > 0 && m_map[i - 1][j + jAdjOffset - 1] != nullptr) {
         m_count[i - 1][j + jAdjOffset - 1] += delta;
         ++n;
      }
      energy = -2.f * delta * (2 * m_count[i][j] - n);
   }
   return energy;
}

void Region::Step()
{
   for (int i1 = 0; i1 < mHexLenX; ++i1) {
      for (int j1 = 0; j1 < mHexLenY; ++j1) {
         int i = dice::DN0(mHexLenX);
         int j = dice::DN0(mHexLenY);
         float dEnergy = Flip(i, j);
         if (dEnergy> 0.f) {
            if (std::pow(0.75, dEnergy) < (dice::DN0(1001))*0.001f) {
               Flip(i, j);
               dEnergy = 0.f;
            }
         }
         m_energy += dEnergy;
      }
   }
}

void Region::SetDensity()
{
   // Set density of super hex from density of mega hexes
   for (int i = 0; i < sHexLenX; ++i) { // left right
      for (int j = 0; j < sHexLenY; ++j) { //up down
         SuperHex* sx = m_sMap[i][j];
         sx->Density(sx->Density());
      }
   }
   for (int i = 0; i < sHexLenX; ++i) { // left right
      for (int j = 0; j < sHexLenY; ++j) { //up down
         SuperHex* sx = m_sMap[i][j];
         Hex center(5 * (sx->Q() - 1), 5 * (sx->R() - 1) + 2, -5 * (sx->Q() - 1) - 5 * (sx->R() - 1) - 2);
         for (auto& m : sx->hexMap) {
            MegaHex* mx = m.second;
            std::vector<const SuperHex*> centers;
            Hex delta = *mx - center;
            int r = delta.R();
            int q = delta.Q();
            int s = delta.S();
            int dist = delta.Length();
            float newDensity = (5 - dist) * 0.2f * sx->Density();
            int rem = dist;
            centers.push_back(sx);
            if (s>0 && q<0 && sx->neighbors[0]!= nullptr) {
               centers.push_back(sx->neighbors[0]);
            }
            if (q < 0 && r>0 && sx->neighbors[1] != nullptr) {
               centers.push_back(sx->neighbors[1]);
            }
            if (r>0 && s<0 && sx->neighbors[2] != nullptr) {
               centers.push_back(sx->neighbors[2]);
            }
            if (s<0 && q>0 && sx->neighbors[3] != nullptr) {
               centers.push_back(sx->neighbors[3]);
            }
            if (q>0 && r<0 && sx->neighbors[4] != nullptr) {
               centers.push_back(sx->neighbors[4]);
            }
            if (r<0 && s>0 && sx->neighbors[5] != nullptr) {
               centers.push_back(sx->neighbors[5]);
            }
            for (auto& cx : centers) {
               Hex cmx(5 * (cx->Q() - 1), 5 * (cx->R() - 1) + 2, -5 * (cx->Q() - 1) - 5 * (cx->R() - 1) - 2);
               Hex cDelta = *mx - cmx;
               dist = cDelta.Length();
               newDensity += (5 - dist) * 0.2f * cx->Density();
               rem -= 5 - dist;
            }
            newDensity += rem* 0.2f * sx->Density();
            mx->IDensity((int)std::round(5*std::sqrt(newDensity)));
         }
      }
   }
}

void Region::Populate()
{
   for (int i = 0; i < mHexLenX; ++i) {
      for (int j = 0; j < mHexLenY; ++j) {
         MegaHex* mx = MHex(i, j);
         if (mx != nullptr) {
            mx->Generate(hexLenX, hexLenY);
            for (auto& h : mx->allHexMap) {
               SolarHex* hx = h.second;
               hexMap[hx->Tag()] = hx;
            }
         }
      }
   }
}

bool Region::FoundPath(SolarSystem* other, int dist, SolarSystem* from)
{
   if (dist > 1) {
      std::vector<SolarSystem*>& mc = from->connectList[dist - 2];
      std::vector<SolarSystem*>& oc = other->connectList[dist - 2];
      std::vector<SolarSystem*> ic;
      std::set_intersection(mc.begin(), mc.end(), oc.begin(), oc.end(), std::back_inserter(ic));
      if (ic.size() > 0) {
         return true;
      }
   }
   return false;
}

void Region::ValidJump(SolarSystem* from, int toTag, int dist)
{
   if (toTag > 0) {
      if (hexMap.contains(toTag)) {
         SolarHex* to = hexMap[toTag];
         if (to != nullptr) {// tag on map
            SolarSystem* other = to->GetSolarSystem();
            if (other != nullptr) { // does other system exist
               other->connectList[dist - 1].push_back(from);
               from->connectList[dist - 1].push_back(other);
               if (FoundPath(other, dist, from)) {
                  return;
               }
               other->jumpList[dist - 1].push_back(from);
               from->jumpList[dist - 1].push_back(other);
            }
         }
      }
   }
}

void Region::FindJumps(SolarHex*hx, SolarSystem *me, int dist)
{
   // first point
   for (int i = 0; i < 3; ++i) {
      Hex nx = *hx;
      for (int d = 0; d < dist; ++d) {
         Hex nn = nx.neighbor(i);
         nx = nn;
      }
      int ntag = nx.Tag();
      ValidJump(me, ntag, dist);
      for (int s = 0; s < dist - 1; ++s) {
         nx = nx.neighbor(i + 2);
         ntag = nx.Tag();
         ValidJump(me, ntag, dist);
      }
   }
}

void Region::FindJumps()
{
   for (int dist = 1; dist <= 6; ++dist) {
      for (auto& h : hexMap) {
         SolarHex* hx = h.second;
         SolarSystem* me = hx->GetSolarSystem();
         if (me != nullptr) {
            FindJumps(hx, me, dist);
         }
      }
      for (auto& h : hexMap) {
         SolarHex* hx = h.second;
         SolarSystem* me = hx->GetSolarSystem();
         if (me != nullptr) {
            std::vector<SolarSystem*>& js = me->jumpList[dist - 1];
            std::vector<SolarSystem*>& cs = me->connectList[dist - 1];
            std::sort(js.begin(), js.end());
            std::sort(cs.begin(), cs.end());
            if (dist < 6) {
               std::vector<SolarSystem*>& cn = me->connectList[dist];
               std::copy(cs.begin(), cs.end(), std::back_inserter(cn));
            }
         }
      }
   }
}

void Region::Save(std::ofstream& output) const
{
   WriteData(output, hexLenX);
   WriteData(output, hexLenY);
   WriteData(output, m_energy);
   WriteData(output, m_on);

   const int ssz((int)sHexMap.size());
   WriteData(output, ssz);
   for (auto& sxe : sHexMap) {
      WriteData(output, sxe.first);
      sxe.second->Save(output);
   }
   const int msz((int)mHexMap.size());
   WriteData(output, msz);
   for (auto& sxe : mHexMap) {
      WriteData(output, sxe.first);
      sxe.second->Save(output);
   }
   const int sz((int)hexMap.size());
   WriteData(output, sz);
   for (auto& sxe : hexMap) {
      WriteData(output, sxe.first);
      if (sxe.second) {
         sxe.second->Save(output);
      }
   }
#if 0
   std::array<std::array < SuperHex*, sHexLen>, sHexLen> m_sMap;
   std::array<std::array<MegaHex*, mHexLen>, mHexLen > m_map;
   std::array<std::array<int, mHexLen>, mHexLen > m_count;  // number of true neighbors
#endif
}

Region::Region(std::ifstream& input)
{
   StarMapWindow& smw = StarMapWindow::GetInstance();
   StarIO::ReadData(input, hexLenX);
   StarIO::ReadData(input, hexLenY);
   smw.XSize(hexLenX);
   smw.YSize(hexLenY);
   mHexLenX = (hexLenX + 1) / 5 + 1;
   mHexLenY = (hexLenY + 2) / 5 + 1;
   sHexLenX = (mHexLenX + 1) / 5 + 1;
   sHexLenY = (mHexLenY + 2) / 5 + 1;

   //    std::vector<std::vector < SuperHex*> > m_sMap;
   //    std::vector<std::vector<MegaHex*> > m_map;
   //    std::vector<std::vector<int> > m_count; // number of true neighbors
   StarIO::ReadData(input, m_energy);
   StarIO::ReadData(input, m_on);

   int numEntries;
   StarIO::ReadData(input, numEntries);
   for (int i = 0; i < numEntries; ++i) {
      int tag;
      StarIO::ReadData(input, tag);
      SuperHex* sx = new SuperHex(input);
      sHexMap[tag] = sx;
   }
   StarIO::ReadData(input, numEntries);
   for (int i = 0; i < numEntries; ++i) {
      int tag;
      StarIO::ReadData(input, tag);
      MegaHex* mx = new MegaHex(input);
      mHexMap[tag] = mx;
      SuperHex* sx = sHexMap[mx->SuperHexTag()];
      sx->hexMap[tag] = mx;
   }
   StarIO::ReadData(input, numEntries);
   for (int i = 0; i < numEntries; ++i) {
      int tag;
      StarIO::ReadData(input, tag);
      SolarHex* hx = new SolarHex(input);
      hexMap[tag] = hx;
      MegaHex* mx = mHexMap[hx->MegaHexTag()];
      mx->hexMap[tag] = hx;
   }
   FindJumps();
}