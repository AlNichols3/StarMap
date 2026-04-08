#include "SolarHex.h"
#include "SolarSystem.h"

SolarHex::SolarHex(int q, int r, int s)
   : Hex(q, r, s)
{
   m_megaHex = Hex::Round((q - 0.01f) / 5.f + 1.f, (r - 2.f) / 5.f + 1.f, (s + 2.01f) / 5.f - 2.f);
}

SolarHex::SolarHex(std::ifstream &input)
   : Hex(input)
{
   unsigned char present;
   StarIO::ReadData(input, present);
   if (present == 1) {
      m_system = new SolarSystem(this, input);
   }
   m_megaHex = Hex::Round((Q() - 0.01f) / 5.f + 1.f, (R() - 2.f) / 5.f + 1.f, (S() + 2.01f) / 5.f - 2.f);
}

SolarHex::~SolarHex()
{
   delete m_megaHex;
   if (m_system != nullptr) {
      delete m_system;
   }
}

void SolarHex::Save(std::ofstream& output) const
{
   Hex::Save(output);
   unsigned char present = 1;
   if (m_system == nullptr) {
      present = 0;
      WriteData(output, present);
   }
   else {
      WriteData(output, present);
      m_system->Save(output);
   }
}

