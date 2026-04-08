#include "Belt.h"
#include "Star.h"
#include "Dice.h"

Belt::Belt(const TCHAR* name, SolarSystem* ss, const TCHAR* des, OrbitCenter* orbit)
   : Body(name, ss, des, orbit, BodyType::BTBelt)
{
   BaseSize();
   BaseAtmosphere();
   BaseHydro();
   SetUWP();
   BaseValue();
   Complete();
}

void Belt::BaseSize(int)
{
   float delta = m_orbit->HZCODelta(); // + cold, - hot
   m_size = TSize::sR;
   if (m_orbit->CenterType() == Orbit::Body) {
      // ring
      m_spread = dice::D3() * 0.01f + 0.07f;
   }
   else {
      int dd = dice::D2();
      // -1 if next to GG
      // +3 if last one
      m_spread = m_orbit->Spread() * dd * 0.1f;

      // composition
      dd = dice::D2();
      if (delta < 0.f) {
         dd -= 4;
      }
      else if (delta > 2.f) {
         dd += 4;
      }
      dd = std::max(0, std::min(12, dd));
      switch (dd) {
         case 0:
         {
            m_m_type = 60 + dice::D1() * 5;
            m_s_type = dice::D1() * 5;
            m_c_type = 0;
            break;
         }
         case 1:
         {
            m_m_type = 50 + dice::D1() * 5;
            m_s_type = 5 + dice::D1() * 5;
            m_c_type = dice::D3_1();
            break;
         }
         case 2:
         {
            m_m_type = 40 + dice::D1() * 5;
            m_s_type = 15 + dice::D1() * 5;
            m_c_type = dice::D1();
            break;
         }
         case 3:
         {
            m_m_type = 25 + dice::D1() * 5;
            m_s_type = 30 + dice::D1() * 5;
            m_c_type = dice::D1();
            break;
         }
         case 4:
         {
            m_m_type = 15 + dice::D1() * 5;
            m_s_type = 35 + dice::D1() * 5;
            m_c_type = 5 + dice::D1();
            break;
         }
         case 5:
         {
            m_m_type = 5 + dice::D1() * 5;
            m_s_type = 40 + dice::D1() * 5;
            m_c_type = 5 + dice::D1() * 2;
            break;
         }
         case 6:
         {
            m_m_type = dice::D1() * 5;
            m_s_type = 40 + dice::D1() * 5;
            m_c_type = dice::D1() * 5;
            break;
         }
         case 7:
         {
            m_m_type = 5 + dice::D1() * 2;
            m_s_type = 35 + dice::D1() * 5;
            m_c_type = 10 + dice::D1() * 5;
            break;
         }
         case 8:
         {
            m_m_type = 5 + dice::D1();
            m_s_type = 30 + dice::D1() * 5;
            m_c_type = 20 + dice::D1() * 5;
            break;
         }
         case 9:
         {
            m_m_type = dice::D1();
            m_s_type = 15 + dice::D1() * 5;
            m_c_type = 40 + dice::D1() * 5;
            break;
         }
         case 10:
         {
            m_m_type = dice::D1();
            m_s_type = 5 + dice::D1() * 5;
            m_c_type = 50 + dice::D1() * 5;
            break;
         }
         case 11:
         {
            m_m_type = dice::D3_1();
            m_s_type = 5 + dice::D1() * 2;
            m_c_type = 60 + dice::D1() * 5;
            break;
         }
         case 12:
         {
            m_m_type = 0;
            m_s_type = dice::D1();
            m_c_type = 70 + dice::D1() * 5;
            break;
         }
      }
      int sum = m_m_type + m_s_type + m_c_type - 100;
      if (sum > 0) {
         if (m_m_type > sum) {
            m_m_type -= sum;
            sum = 0;
         }
         else {
            sum -= m_m_type;
            m_m_type = 0;
         }
      }
      if (sum > 0) {
         m_s_type -= sum;
         sum = 0;
      }
      if (sum < 0) {
         m_o_type = -sum;
      }
      // bulk
      m_bulk = std::max(1, dice::D2() - (int)std::floor(m_ss->GetStar(0)->Age() * .5f) + (m_c_type / 10));
      // resource
      m_resource = std::max(2, dice::D2() - 7 + m_bulk + (m_m_type / 10) - (m_c_type / 10));
      // size 1 bodies
      m_size1 = dice::D2() - 12 + m_bulk;
      if (delta > 3.f) {
         m_size1 += 2;
      }
      if (m_spread < 0.1f) {
         m_size1 -= 4;
      }
      if (m_size1 < 0) {
         m_size1 = 0;
      }
      // size S bodies
      dd = 1;
      if (delta > 3.f) {
         dd += 3;
      }
      else if (delta > 2.f) {
         dd += 1;
      }
      if (m_spread > 1.f) {
         dd += 1;
      }
      m_sizeS = std::max(0, dice::D2() - 10 + dd * (m_bulk - 1));
   }
}

void Belt::GenSizeProfile(TCHAR* buff, int len) const
{
   if (m_orbit->CenterType() == Orbit::Body) {
      swprintf_s(buff, len, L"%.2f PD", m_spread);
   }
   else {
      swprintf_s(buff, len, L"%.3f-%02d.%02d.%02d.%02d-%s-%s-%d-%d",
                 m_spread, m_m_type, m_s_type, m_c_type, m_o_type, eHex[m_bulk], eHex[m_resource], m_size1, m_sizeS);
   }
}

void Belt::BaseAtmosphere()
{
   m_atmosphere = 0;
   CheckTech(8);
}

void Belt::GenAtmProfile(TCHAR* buff, int len) const
{
   swprintf_s(buff, len, L"0-0.000-0.000");
}

void Belt::BaseHydro()
{
   m_hydro = 0;
}

void Belt::GenHydroProfile(TCHAR* buff, int len) const
{
   swprintf_s(buff, len, L"0-0:00");
}

void Belt::BaseValue()
{
   m_value = (float) m_resource;
}

void Belt::GenValueProfile(TCHAR* buff, int len) const
{
   swprintf_s(buff, len, L"0-0-%s-0-%s-%.1f", eHex[m_resource], eHex[m_min_tech], m_value);
}

void Belt::Save(std::ofstream &output) const
{
   Body::Save(output);
   WriteData(output, m_spread);
   WriteData(output, m_m_type);
   WriteData(output, m_s_type);
   WriteData(output, m_c_type);
   WriteData(output, m_o_type);
   WriteData(output, m_bulk);
   WriteData(output, m_size1);
   WriteData(output, m_sizeS);
}

Belt::Belt(SolarSystem* ss, OrbitCenter* orbit, std::ifstream& input)
   : Body(ss, orbit, input)
{
   StarIO::ReadData(input, m_spread);
   StarIO::ReadData(input, m_m_type);
   StarIO::ReadData(input, m_s_type);
   StarIO::ReadData(input, m_c_type);
   StarIO::ReadData(input, m_o_type);
   StarIO::ReadData(input, m_bulk);
   StarIO::ReadData(input, m_size1);
   StarIO::ReadData(input, m_sizeS);
}

