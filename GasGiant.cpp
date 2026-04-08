#include "GasGiant.h"
#include "Belt.h"
#include "Terrestrial.h"
#include "Dice.h"
#include "SolarSystem.h"
#include "Star.h"
#include <set>

GasGiant::GasGiant(const TCHAR* name, SolarSystem* ss, const TCHAR* des, OrbitCenter* orbit)
   : Body(name, ss, des, orbit, BodyType::BTGas)
   , Planet(this)
{
   BaseSize();
   BaseAtmosphere();
   BaseHydro();
   SetUWP();
   int numMoons = BaseNumMoons();
   BaseOrbLimits();
   float hml = m_hillSphere * 0.5f;
   if (hml < 1.537) {
      numMoons = 0;
   }
   float mor = std::min(std::floor(hml) - 2, 200.f + numMoons);
   std::set<float> moons;
   int dm = 0;
   if (mor < 60.f) {
      ++dm;
   }
   float dist;
   int retry = 0;
   for (int i = 0; i < numMoons; ++i) {
      int dd = dice::D2() + dm;
      if (dd <= 3) { // Inner
         dist = std::round((dice::D2() - 2) * mor / 60.f + 2.f);
      }
      else if (dd <= 5) { //Middle
         dist = std::round(((dice::D2() - 2) / 30.f + 1.f / 6.f) * mor + 3);
      }
      else { //Outer
         dist = std::round(((dice::D2() - 2) / 20.f + 0.5f) * mor + 4);
      }
      if (!(moons.insert(dist)).second) {
         if (retry < 5) {
            --i;
            ++retry;
         }
      }
   }
   char rockNum = 'a';
   int ringNum = 1;
   for (const auto& d : moons) {
      TSize ms = MoonSize();
      TCHAR mdes[10];
      TCHAR moon_name[20];
      if (ms == TSize::sR) {
         swprintf_s(mdes, 10, L"R0%d", ringNum++);
      }
      else {
         std::wstring ws;
         ws+= rockNum;
         swprintf_s(mdes, 10, L"%s", ws.c_str());
         ++rockNum;
      }
      swprintf_s(moon_name, 20, L"%s %s", Name(), mdes);
      OrbitCenter* mo = new OrbitCenter(moon_name, this, OrbitCenter::KMToOrbitNo(d*RadiusKM()*2.f));
      if (ms == TSize::sR) {
         mo->OtherType(BodyType::BTBelt);
         mo->PlaceBody(new Belt(Name(), ss, mdes, mo), BodyType::BTBelt);
      }
      else if (ms == TSize::sG) {
         mo->OtherType(BodyType::BTGas);
         mo->PlaceBody(new GasGiant(Name(), ss, mdes, mo, ms), BodyType::BTGas);
      }
      else {
         mo->OtherType(BodyType::BTRock);
         mo->PlaceBody(new Terrestrial(Name(), ss, mdes, mo, ms), BTRock);
      }
      m_orbits.push_back(mo);
   }
   BaseDay();
   Complete();
}

GasGiant::GasGiant(const TCHAR* name, SolarSystem* ss, const TCHAR* des, OrbitCenter* orbit, TSize size)
   : Body(name, ss, des, orbit, BodyType::BTGas)
   , Planet(this)
{
   BaseSize();
   if (size == sG) {
      m_atmosphere = 26; // S
      m_diameter = (float)(dice::D3_1() + dice::D3_1());
      m_mass = 5.f * (dice::D1() + 1);
   }
   else if (size == sH) {
      m_atmosphere = 21; // M
      m_diameter = dice::D1() + 6.f;
      m_mass = 20.f * (dice::D3() - 1);
   }
   BaseHydro();
   SetUWP();
   BaseDay();
   Complete();
}

void GasGiant::BaseSize(int)
{
   m_size = sG;
   r_to_km = 12742.f; // Earth diameters
   m_to_sol = 3e-6f;
   int roll = dice::D1();
   SClass sClass = m_ss->Primary()->Class();
   SType sType = m_ss->Primary()->Type();
   if (sClass == SClass::BD || sClass == SClass::VI) {
      --roll;
   }
   else if (sClass == SClass::V && sType == SType::M) {
      --roll;
   }
   if (m_orbit->Spread() < 0.1) {
      --roll;
   }
   if (roll <= 2) {
      m_atmosphere = 26; // S
      m_diameter = (float)(dice::D3_1() + dice::D3_1());
      m_mass = 5.f * (dice::D1() + 1);
   }
   else if (roll <= 4) {
      m_atmosphere = 21; // M
      m_diameter = dice::D1() + 6.f;
      m_mass = 20.f * (dice::D3() - 1);
   }
   else {
      m_atmosphere = 20; // L
      m_diameter = dice::D2() + 6.f;
      m_mass = dice::D3_1() * 50.f * (dice::D3() + 4);
      if (m_mass > 3000.f) {
         m_mass -= 200.f * (dice::D2() - 2);
      }
   }
   m_density = m_mass / std::pow(m_diameter, 3.f);
   m_grav = m_mass / std::pow(m_diameter, 2.f);
   m_albedo = 0.05f + (dice::D2()) * 0.05f;
}

void GasGiant::GenSizeProfile(TCHAR* buff, int len) const
{
   swprintf_s(buff, len, L"%s-%d-%4.2f-%.2f-%.2f", Size(), (int)m_diameter, m_density, m_grav, m_mass);
}

void GasGiant::BaseAtmosphere()
{
   // all been set by BaseSize
   CheckTech(20);
}

void GasGiant::GenAtmProfile(TCHAR* buff, int len) const
{
   swprintf_s(buff, len, L"H-1000-0.000");
}

void GasGiant::BaseHydro()
{
   m_hydro = (int)std::round(m_diameter);
}

void GasGiant::GenHydroProfile(TCHAR* buff, int len) const
{
   swprintf_s(buff, len, L"");
}

void GasGiant::BaseValue()
{
}

void GasGiant::GenValueProfile(TCHAR* buff, int len) const
{
   swprintf_s(buff, len, L"0-0-0-1-1");
}

void GasGiant::Save(std::ofstream& output) const
{
   Body::Save(output);
   Planet::Save(output);
}

GasGiant::GasGiant(SolarSystem* ss, OrbitCenter* orbit, std::ifstream& input)
   : Body(ss, orbit, input), Planet(this, input)
{
}

TSize GasGiant::MoonSize()
{
   TSize size = sR;
   TSize psize = (TSize)((int)TSize::s0 + m_size);
   int dd = dice::D1();
   if (dd <= 3) {
      size = TSize::sS;
   }
   else if (dd <= 5) {
      size = (TSize)(dice::D3_1() - 1);
      if (size == TSize::s0) {
         size = TSize::sR;
      }
   }
   else {
      dd = dice::D1();
      if (dd <= 3) {
         size = (TSize)(TSize::s0 + dice::D1());
      }
      else if (dd <= 5) {
         dd = dice::D2() - 2;
         if (dd == 0) {
            size = sR;
         }
         else {
            size = (TSize)(TSize::s0 + dd);
         }
      }
      else {
         size = (TSize)(TSize::s0 + dice::D2() + 4);
      }
   }
   if (size == sG && psize == sG) { // Gas Giant moon
      if (dice::D2() == 12) {
         size = sH;
      }
   }
   return size;
}