#include "SuperHex.h"
#include "MegaHex.h"
#include "Dice.h"
#include "Region.h"

float SuperHex::Density() const
{
   if (m_density >= 0.f) {
      return m_density;
   }
   else if  (m_generated || hexMap.size() > 0) {
      float denSum = 0.f;
      for (auto& m : hexMap) {
         denSum += m.second->Density();
      }
      return denSum / 25.f;
   }
   else {
      return 0.5f;
   }
}

void SuperHex::Generate(int mHexLenX, int mHexLenY)
{
   int myTag = Tag();
   for (int dr = -3; dr < 4; ++dr) {
      for (int dq = -3; dq < 4; ++dq) {
         int mr = 5 * (R()-1)+2 + dr;
         int mq = 5 * (Q()-1) + dq;
         MegaHex* mx = new MegaHex(mq, mr, -mq - mr);
         if (mx->Name() != nullptr && mx->SuperHex()->Tag() == myTag && mx->I()< mHexLenX+1 && mx->J()< mHexLenY+1) {
            hexMap[mx->Tag()] = mx;
         }
         else {
            delete mx;
         }
      }
   }
   m_generated = true;
}

#if 0
const MegaHex* SuperHex::GetMegaHex(int tag)
{
   if (!m_generated) {
      Generate();
   }
   if (hexMap.contains(tag)) {
      return hexMap[tag];
   }
   else {
      return nullptr;
   }
}

#endif

const MegaHex* SuperHex::Center() const
{
   int tag = Tag(5 * (Q() - 1), 5 * (R() - 1) + 2, -5 * (Q() - 1) - 5 * (R() - 1) - 2);
   if (hexMap.contains(tag)) {
      return hexMap.at(tag);
   }
   else {
      return nullptr;
   }
}

void SuperHex::Save(std::ofstream& output) const
{
   Hex::Save(output);
   WriteData(output, m_density);
   WriteData(output, m_generated);
}

SuperHex::SuperHex(std::ifstream& input) : Hex(input)
{
   StarIO::ReadData(input, m_density);
   StarIO::ReadData(input, m_generated);
}

