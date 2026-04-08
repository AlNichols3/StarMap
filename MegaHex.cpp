#include "MegaHex.h"
#include "SolarHex.h"
#include "SolarSystem.h"
#include "Dice.h"

MegaHex::MegaHex(int q, int r, int s)
   : Hex(q, r, s)
{
   m_superHex = Hex::Round((q - 0.01f) / 5.f + 1.f, (r - 2.f) / 5.f + 1.f, (s + 2.01f) / 5.f - 2.f);
}

MegaHex::MegaHex(const Hex* hx)
   : Hex(hx->Q(), hx->R(), hx->S())
{
   m_superHex = Hex::Round((hx->Q() - 0.01f) / 5.f + 1.f, (hx->R() - 2.f) / 5.f + 1.f, (hx->S() + 2.01f) / 5.f - 2.f);
}

MegaHex::MegaHex(std::ifstream& input)
   : Hex(input)
{
   StarIO::ReadData(input, m_density);
   StarIO::ReadData(input, m_generated);
   m_superHex = Hex::Round((Q() - 0.01f) / 5.f + 1.f, (R() - 2.f) / 5.f + 1.f, (S() + 2.01f) / 5.f - 2.f);
}

MegaHex::~MegaHex()
{
   delete m_superHex;
}

float MegaHex::Density()
{
   if (m_generated || hexMap.size()>0) {
      return hexMap.size() / 25.f;
   }
   else {
      return (float)m_density;
   }
}

void MegaHex::Generate(int hexLenX, int hexLenY)
{
   int myTag = Tag();
   for (int dr = -3; dr < 4; ++dr) {
      for (int dq = -3; dq < 4; ++dq) {
         int sr = 5 * (R()-1)+2 + dr;
         int sq = 5 * (Q()-1) + dq;
         SolarHex* sx = new SolarHex(sq, sr, -sq - sr);
         if (sx->I() <= hexLenX && sx->J() <= hexLenY) {
            if (sx->Tag() > 0) {
               if (sx->MegaHex()->Tag() == myTag) {
                  if (dice::D2() - 2 <= m_density) {
                     sx->AddSolarSystem(new SolarSystem(sx));
                     hexMap[sx->Tag()] = sx;
                  }
                  allHexMap[sx->Tag()] = sx;
               }
               else {
                  delete sx;
               }
            }
         }
      }
   }
   m_generated = true;
}

const SolarHex* MegaHex::GetSolarHex(int tag, int hexLenX, int hexLenY)
{
   if (!m_generated) {
      Generate(hexLenX, hexLenY);
   }
   if (allHexMap.contains(tag)) {
      return allHexMap[tag];
   }
   else {
      return nullptr;
   }
}

void MegaHex::Save(std::ofstream& output) const
{
   Hex::Save(output);
   WriteData(output, m_density);
   WriteData(output, m_generated);
}

