#include "Terrestrial.h"
#include "Star.h"
#include "Dice.h"
#include <set>
#include <cmath>
#include "Belt.h"

static float presMin[] = { 0.0000f, 0.001f, 0.10f, 0.43f, 0.70f, 1.50f, 2.5f, 10.f, 100.f, 1000.f };
static float presMax[] = { 0.0009f, 0.090f, 0.42f, 0.70f, 1.49f, 2.49f, 10.0f, 100.f, 1000.f, 10000.f };

static std::vector<AtmObj> atmNormal = {
   { 0, 0, -1, false, false, false, false, 0 },
   { 1, 1, -1, false, false, false, false, 0 },
   { 2, 2, 1, false, false, false, false, 0 },
   { 3, 2, -1, false, false, false, false, 0 },
   { 4, 3, 1, false, false, false, false, 0 },
   { 5, 3, -1, false, false, false, false, 0 },
   { 6, 4, -1, false, false, false, false, 0 },
   { 7, 4, 1, false, false, false, false, 0 },
   { 8, 5, -1, false, false, false, false, 0 },
   { 9, 5, 1, false, false, false, false, 0 },
   { 10, -1, -1, true, false, false, false, 0 },
   { 11, -1, -1, false, true, false, false, 0 },
   { 12, -1, -1, false, false, true, false, 0 },
   { 13, 6, -1, false, false, false, false, 0 },
   { 14, 2, -1, false, false, false, false, 0 },
   { 15, -1, -1, false, false, false, true, 0 },
   { 16, 8, -1, false, false, false, false, 0 },
   { 17, 9, -1, false, false, false, false, 0 }
};

static int exoticRoll[] = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 8, 9 };
static std::vector<AtmObj> atmExotic = {
   { 2, 2, 1, true, false, false, false, 0 },
   { 3, 2, -1, true, false, false, false, 0 },
   { 4, 3, 1, true, false, false, false, 0 },
   { 5, 3, -1, true, false, false, false, 0 },
   { 6, 4, -1, true, false, false, false, 0 },
   { 7, 4, 1, true, false, false, false, 0 },
   { 8, 5, -1, true, false, false, false, 0 },
   { 9, 5, 1, true, false, false, false, 0 },
   { 10, 6, -1, true, false, false, false, 0 },
   { 11, 6, 1, true, false, false, false, 0 },
   { 12, 6, -1, true, true, false, false, 0 }
};

static std::vector<AtmObj> atmCorrInsid = {
   { 1, 2, -1, false, true, true, false, -1 },
   { 2, 2, 1, false, true, true, false, 0 },
   { 3, 2, -1, false, true, true, false, 0 },
   { 4, 3, 1, false, true, true, false, 0 },
   { 5, 3, -1, false, true, true, false, 0 },
   { 6, 4, -1, false, true, true, false, 0 },
   { 7, 4, 1, false, true, true, false, 0 },
   { 8, 5, -1, false, true, true, false, 0 },
   { 9, 5, 1, false, true, true, false, 0 },
   { 10, 6, -1, false, true, true, false, 0 },
   { 11, 6, 1, false, true, true, false, 0 },
   { 12, 7, -1, false, true, true, false, 0 },
   { 13, 7, -1, false, true, true, false, 1 },
   { 14, 7, 1, false, true, true, false, 1 },
};

/*
static std::vector<AtmObj> atmUnusual = {
   {1,  7,  false, false, false, false, false, 0},
   {2,  8,  false, false, false, false, false, 0},
   {3,  9,  false, false, false, false, false, 0},

};
*/

static int veryHotRoll[] = { 0, 0, 1, 1, 2, 3, 4, 5, 6, 7, 7, 8, 7, 8, 9, 10, 11 };
static std::vector<AtmObj> atmVeryHot = {
   { 0, 0, -1, false, false, false, false, 0 },
   { 1, 1, -1, false, false, false, false, 0 },
   { 10, 2, 0, true, false, false, false, 0 },
   { 10, 3, 0, true, false, false, false, 0 },
   { 10, 4, 0, true, false, false, false, 0 },
   { 10, 5, 0, true, false, false, false, 0 },
   { 10, 6, 0, true, false, false, false, 0 },
   { 11, -1, -1, false, true, false, false, 0 },
   { 12, -1, -1, false, false, true, false, 0 },
   { 15, -1, -1, false, false, false, true, 0 },
   { 16, 8, -1, false, false, false, false, 0 },
   { 17, 9, -1, false, false, false, false, 0 },
};

static int hotRoll[] = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 11, 12, 13, 14, 15 };
static std::vector<AtmObj> atmHot = {
   { 0, 0, -1, false, false, false, false, 0 },
   { 1, 1, -1, false, false, false, false, 0 },
   { 10, 2, 1, true, false, false, false, 0 },
   { 10, 2, -1, true, false, false, false, 0 },
   { 10, 3, 1, true, false, false, false, 0 },
   { 10, 3, -1, true, false, false, false, 0 },
   { 10, 4, -1, true, false, false, false, 0 },
   { 10, 4, 1, true, false, false, false, 0 },
   { 10, 5, -1, true, false, false, false, 0 },
   { 10, 5, 1, true, false, false, false, 0 },
   { 10, 6, 0, true, false, false, false, 0 },
   { 11, -1, -1, false, true, false, false, 0 },
   { 12, -1, -1, false, false, true, false, 0 },
   { 15, -1, -1, false, false, false, true, 0 },
   { 16, 8, -1, false, false, false, false, 0 },
   { 17, 9, -1, false, false, false, false, 0 },
};

static int coldRoll[] = { 0, 1, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 10, 13, 14, 15 };
static std::vector<AtmObj> atmCold = {
   { 0, 0, -1, false, false, false, false, 0 },
   { 1, 1, -1, false, false, false, false, 0 },
   { 10, 2, 0, true, false, false, false, 0 },
   { 10, 3, 1, true, false, false, false, 0 },
   { 10, 3, -1, true, false, false, false, 0 },
   { 10, 4, -1, true, false, false, false, 0 },
   { 10, 4, 1, true, false, false, false, 0 },
   { 10, 5, -1, true, false, false, false, 0 },
   { 10, 5, 1, true, false, false, false, 0 },
   { 10, 6, 0, true, false, false, false, 0 },
   { 11, -1, -1, false, true, false, false, 0 },
   { 12, -1, -1, false, false, true, false, 0 },
   { 13, 6, -1, false, false, false, false, 0 },
   { 15, -1, -1, false, false, false, true, 0 },
   { 16, 8, -1, false, false, false, false, 0 },
   { 17, 9, -1, false, false, false, false, 0 },
};

static int veryColdRoll[] = { 0, 1, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 13, 14, 12, 14, 14 };
static std::vector<AtmObj> atmVeryCold = {
   { 0, 0, -1, false, false, false, false, 0 },
   { 1, 1, -1, false, false, false, false, 0 },
   { 10, 2, 0, true, false, false, false, 0 },
   { 10, 3, 1, true, false, false, false, 0 },
   { 10, 3, -1, true, false, false, false, 0 },
   { 10, 4, -1, true, false, false, false, 0 },
   { 10, 4, 1, true, false, false, false, 0 },
   { 10, 5, -1, true, false, false, false, 0 },
   { 10, 5, 1, true, false, false, false, 0 },
   { 10, 6, 0, true, false, false, false, 0 },
   { 11, -1, -1, false, true, false, false, 0 },
   { 12, -1, -1, false, false, true, false, 0 },
   { 15, -1, -1, false, false, false, true, 0 },
   { 16, 8, -1, false, false, false, false, 0 },
   { 17, 9, -1, false, false, false, false, 0 },
};

struct GasChar {
   TCHAR name[10];
   float escape;
   int am;
   int bp;
   int mp;
   int ra;
   bool taint;
};
std::vector<GasChar> gasses = {
   { L"H-", 24.00f, 1, 20, 14, 0, false },
   { L"H2", 12.00f, 2, 20, 14, 1200, false },
   { L"He", 6.00f, 4, 4, 0, 400, false },
   { L"CH4", 1.50f, 16, 113, 91, 70, true },
   { L"NH3", 1.42f, 17, 240, 195, 30, true },
   { L"H2O", 1.33f, 18, 373, 273, 100, false },
   { L"HF", 1.20f, 20, 293, 190, 2, true },
   { L"Ne", 1.20f, 20, 27, 25, 50, false },
   { L"Na", 1.04f, 23, 1156, 371, 40, true },
   { L"N2", 0.86f, 28, 77, 63, 60, false },
   { L"CO", 0.86f, 28, 82, 68, 70, true },
   { L"HCN", 0.86f, 28, 299, 260, 30, true },
   { L"C2H6", 0.80f, 30, 184, 90, 70, true },
   { L"O2", 0.75f, 32, 90, 54, 50, false },
   { L"HCl", 0.67f, 36, 321, 247, 1, true },
   { L"F2", 0.63f, 38, 85, 53, 2, true },
   { L"Ar", 0.60f, 40, 87, 83, 20, false },
   { L"CO2", 0.55f, 44, 216, 194, 70, true },
   { L"CH3NO", 0.53f, 45, 483, 275, 15, true },
   { L"CH2O2", 0.52f, 46, 374, 281, 15, true },
   { L"SO2", 0.38f, 64, 263, 201, 20, true },
   { L"Cl2", 0.34f, 70, 239, 171, 1, true },
   { L"Kr", 0.29f, 84, 120, 115, 2, false },
   { L"H2SO4", 0.24f, 98, 718, 388, 20, true }
};

static float corrosivePresMin[] = { 0.10f, 0.10f, 0.10f, 0.43f, 0.43f, 0.70f, 0.70f, 1.50f, 1.50f, 2.50f, 2.50f, 10.0f, 10.0f, 10.0f };
static float corrosivePresMax[] = { 0.42f, 0.42f, 0.42f, 0.70f, 0.70f, 1.49f, 1.49f, 2.49f, 2.49f, 10.0f, 10.0f, 100.f, 100.f, 100.f };
static int corrosiveType[] = { 2, 1, 0, 1, 0, 0, 1, 0, 1, 0, 1, 0, 3, 4 }; // 0-std, 1-taint, 2-cold, 3-hot, 4- hot irritant
static int hazardType[] = { 11, 25, 16, 27, 16, 27, 25, 27 };

Terrestrial::Terrestrial(const TCHAR* name, SolarSystem* ss, const TCHAR* des, OrbitCenter* orbit)
   : Body(name, ss, des, orbit, BodyType::BTRock)
   , Planet(this)
{
   BaseSize();
   BaseAtmosphere();
   BaseHydro();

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
      else if (dd <=5) { //Middle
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
   for (const auto &d : moons) {
      TSize ms = MoonSize();
      TCHAR mdes[10];
      TCHAR moon_name[20];
      if (ms == TSize::sR) {
         swprintf_s(mdes, 10, L"R0%d", ringNum++);
      }
      else {
         std::wstring ws;
         ws += rockNum;
         swprintf_s(mdes, 10, L"%s", ws.c_str());
         ++rockNum;
      }
      swprintf_s(moon_name, 20, L"%s %s", Name(), mdes);
      OrbitCenter* mo = new OrbitCenter(moon_name, this, OrbitCenter::KMToOrbitNo(d * RadiusKM()*2.f));
      if (ms == TSize::sR) {
         mo->OtherType(BodyType::BTBelt);
         mo->PlaceBody(new Belt(Name(), ss, mdes, mo), BodyType::BTBelt);
      }
      else {
         mo->OtherType(BodyType::BTRock);
         mo->PlaceBody(new Terrestrial(Name(), ss, mdes, mo, ms), BTRock);
      }
      m_orbits.push_back(mo);
   }
   BaseDay();
   BaseTemp();
   BaseBiology();
   BaseResource();
   BaseHabitability();
   BaseValue();
   if (m_bio_L_sophont) {
      m_civ = new Civilization(CivInit::Sophont, this);
   }
   SetUWP();
   Complete();
}

Terrestrial::Terrestrial(const TCHAR* name, SolarSystem* ss, const TCHAR* des, OrbitCenter* orbit, TSize size)
   : Body(name, ss, des, orbit, BodyType::BTRock)
   , Planet(this)
{
   BaseSize(size);
   BaseAtmosphere();
   BaseHydro();
   BaseDay();
   BaseTemp();
   BaseBiology();
   BaseResource();
   BaseHabitability();
   BaseValue();
   if (m_bio_L_sophont) {
      m_civ = new Civilization(CivInit::Sophont, this);
   }
   SetUWP();
   Complete();
}

Terrestrial::~Terrestrial()
{
   for (auto& t : m_taints) {
      delete t;
   }
}

void Terrestrial::BaseSize(int size)
{
   r_to_km = 1.f; // these distances are in km
   m_to_sol = 3e-6f;
   float delta = m_orbit->HZCODelta(); // + cold, - hot
   int dd;
   if (size == -1) {
      dd = dice::D1();
      switch (dd) {
         case 1:
         case 2:
            m_size = (TSize)dice::D1();
            break;
         case 3:
         case 4:
            m_size = (TSize)dice::D2();
            break;
         case 5:
         case 6:
            m_size = (TSize)(dice::D2() + 3);
            break;
      }
   }
   else {
      m_size = (TSize)size;
   }
   if (m_size == s0) {
      m_diameter = 0.;
   }
   else if (m_size == sS) {
      m_diameter = 800.f + 300.f * (dice::D3_1() - 1) + 50.f * (dice::D1() - 1) + dice::D100_1() - 1.f;
   }
   else {
      m_diameter = (int)(m_size) * 1600.f + 600.f * (dice::D3_1() - 1) + 100.f * (dice::D1() - 1) + dice::D100_1() - 1.f;
   }

   float density_delta = 0.f;
   float density_base = 0.f;

   dd = dice::D2();
   if (m_size <= s4 || m_size == sS) {
      --dd;
   }
   else if (m_size == s5) {
   }
   else if (m_size <= s9) {
      ++dd;
   }
   else if (m_size < sE) {
      dd += 3;
   }
   if (delta < 0.f) {
      dd += 1;
   }
   else {
      dd -= 1 + (int)std::floor(delta);
   }
   if (m_ss->GetStar(0)->Age() > 10) {
      --dd;
   }
   if (dd <= 4) { // Exotic Ice
      density_base = -0.03f;
      density_delta = 0.03f;
   }
   else if (dd <= 2) { // Mostly Ice
      density_base = 0.12f;
      density_delta = 0.03f;
   }
   else if (dd <= 6) { // Mostly Rock
      density_base = 0.44f;
      density_delta = 0.03f;
   }
   else if (dd<=11) { // Rock and Metal
      density_base = 0.76f;
      density_delta = 0.03f;
   }
   else if (dd<=14) { // Mostly Metal
      density_base = 1.09f;
      density_delta = 0.03f;
   }
   else {// Compressed Metal
      density_base = 1.40f;
      density_delta = 0.05f;
   }
   m_density = density_base + density_delta * dice::D2();
   m_grav = m_density * m_diameter / 12742.f;
   m_mass = m_density * std::pow(m_diameter / 12742.f, 3.f);

   if (m_density <= 0.5f) {
      if (delta < 2.f) {
         m_albedo = 0.2f + (dice::D2() - 3) * 0.05f;
      }
      else {
         m_albedo = 0.25f + (dice::D2() - 2) * 0.07f;
      }
   }
   else {
      m_albedo = 0.04f + (dice::D2() - 2) * 0.02f;
   }
}

void Terrestrial::GenSizeProfile(TCHAR* buff, int len) const
{
   swprintf_s(buff, len, L"%s-%d-%4.2f-%.2f-%.2f", Size(), (int)m_diameter, m_density, m_grav, m_mass);
}

void Terrestrial::BaseAtmosphere()
{
   int entry;
   float delta = m_orbit->HZCODelta();
   int dm = m_size;
   if (m_grav < 0.4f) {
      dm -= 2;
   }
   else if (m_grav < 0.5f) {
      dm -= 1;
   }
   int roll = std::max(0, std::min(17, dice::D2() - 7 + dm));
   if (m_size <= s1 || m_size >= sR) {
      roll = 0;
   }
   if (delta < -2.00) {
      entry = veryHotRoll[roll];
      m_atm = atmVeryHot.at(entry);
   }
   else if (delta < -1.00) {
      entry = hotRoll[roll];
      m_atm = atmHot.at(entry);
   }
   else if (delta > 3.00) {
      entry = veryColdRoll[roll];
      m_atm = atmVeryCold.at(entry);
   }
   else if (delta > 1.00) {
      entry = coldRoll[roll];
      m_atm = atmCold.at(entry);
   }
   else {
      entry = roll;
      m_atm = atmNormal.at(entry);
   }
   m_atmosphere = m_atm.code;
   if (m_atm.den == -1) {
      if (m_atm.insidious || m_atm.corrosive) {
         bool insidious = m_atm.insidious;
         bool corrosive = m_atm.corrosive;
         dm = -1;
         if (m_atm.insidious) {
            dm += 2;
         }
         if (2 <= m_size && m_size <= 4) {
            dm -= 3;
         }
         else if (m_size >= 8) {
            dm += 2;
         }
         if (delta < -1.f) {
            dm += 4;
         }
         else if (delta > 2.f) {
            dm -= 2;
         }
         int roll = std::max(0, std::min(13, dice::D2() + dm));
         m_atm = atmCorrInsid.at(roll);
         m_atm.insidious = insidious;
         m_atm.corrosive = corrosive;
         m_sub = m_atm.code;
         if (insidious) {
            m_hazard = -4;
            if (m_sub >= 12) {
               m_hazard += 2;
            }
            m_hazard = hazardType[std::max(0, std::min(8, dice::D2() + m_hazard))];
         }
      }
      else if (m_atm.exotic) {
         dm = -2;
         if (2 <= m_size && m_size <= 4) {
            dm -= 2;
         }
         if (delta < -1.f) {
            dm -= 2;
         }
         else if (delta > 2.f) {
            dm += 2;
         }
         int roll = std::max(0, std::min(12, dice::D2() + dm));
         m_atm = atmExotic[roll];
         m_sub = m_atm.code;
      }
      else if (m_atm.unusual) {
         // not yet implemented
      }
      else {
         // should be nothing here
      }
   }
   m_pressure = std::round((presMin[m_atm.den] * 100.f + (presMax[m_atm.den] - presMin[m_atm.den]) * dice::DN0(101))) * 0.01f;
   m_o2 = 0.f;
   if (m_atm.exotic) {
   }
   else if (m_atm.corrosive) {
   }
   else if (m_atm.insidious) {
   }
   else if (m_atm.unusual) {
   }
   else { // normal
      if (m_atm.den < 2) {
      }
      else if (m_atm.den < 7) {
         int dm = 0;
         if (m_orbit->PrimaryStar()->Age() > 4.f) {
            dm += 1;
         }
         float o2 = (dice::D2() - 1 + dm) * 0.05f + (dice::D2() - 7) * 0.01f;
         m_o2 = o2 * m_pressure;
      }
   }


   if (m_atm.taint == 0) {
      if (dice::D1() > 4) {
         m_atm.taint = 1;
      }
      else {
         m_atm.taint = -1;
      }
   }
   if (m_atm.taint>0 || m_atm.insidious) {
      m_taints.push_back(new Taint(this));
   }

   m_green = 0.5f * sqrt(m_pressure);
   // Albedo + Green
   switch (m_atmosphere) {
      case 1:
      case 2:
      case 3:
      case 14:
         m_albedo += (dice::D2() - 3) * 0.01f;
         m_green += dice::D3() * 0.01f;
         break;
      case 4:
      case 5:
      case 6:
      case 7:
      case 8:
      case 9:
         m_albedo += (dice::D2()) * 0.01f;
         m_green += dice::D3() * 0.01f;
         break;
      case 10:
         m_albedo += (dice::D2() - 2) * 0.05f;
      case 15:
         m_green *= (dice::D1() - 1);
         m_green = std::min(0.5f, m_green);
         break;
      case 11:
      case 12:
         m_albedo += (dice::D2() - 2) * 0.05f;
      case 16:
      case 17:
         {
            int roll = dice::D1();
            if (roll == 6) {
               m_green *= dice::D3();
            }
            else {
               m_green *= roll;
            }
         }
         break;
      case 13:
         m_albedo += (dice::D2()) * 0.03f;
         m_green += dice::D3() * 0.01f;
         break;
      default:
         break;
   }
   // Green House

   // Min Tech
   switch (m_atmosphere) {
      case 0:
      case 1:
      case 10: // A
         CheckTech(8);
         break;
      case 2:
      case 3:
      case 13: // D
      case 14: // E
         CheckTech(5);
         break;
      case 4:
      case 7:
      case 9:
         CheckTech(3);
         break;
      case 11: // B
         CheckTech(9);
         break;
      case 12: // C
         CheckTech(10);
         break;
      case 15: // F
         CheckTech(10);
         break;
      case 16: // G
      case 17: // H
         CheckTech(14);
         break;
   }
}

void Terrestrial::GenAtmProfile(TCHAR* buff, int len) const
{
   if (m_atm.exotic) {
      swprintf_s(buff, len, L"%s-%.3f-%.3f", Atmosphere(), m_pressure, m_o2);
   }
   else if (m_atm.corrosive) {
      swprintf_s(buff, len, L"%s-St%s:%.3f", Atmosphere(), eHex[m_sub], m_pressure);
   }
   else if (m_atm.insidious) {
      swprintf_s(buff, len, L"%s-St%s:%s:%.3f", Atmosphere(), eHex[m_sub], eHex[m_hazard], m_pressure);
   }
   else if (m_atm.unusual) {
      swprintf_s(buff, len, L"%s - Unusual", Atmosphere());
   }
   else { // normal
      swprintf_s(buff, len, L"%s-%.3f-%.3f", Atmosphere(), m_pressure, m_o2);
   }

   if (m_taints.size() > 0) {
      TCHAR tmp[50];
      for (const auto& t : m_taints) {
         swprintf_s(tmp, 50, L"%s", buff);
         swprintf_s(buff, len, L"%s:%s", tmp, t->Profile());
      }
   }
}

void Terrestrial::BaseHydro()
{
   if (m_size <= 1 || m_size > 20) {
      m_hydro = 0;
      return;
   }
   int dm = m_atmosphere;
   if (m_atmosphere <= 1) {
      dm -= 4;
   }
   else if (m_atmosphere >= 10) {
      dm -= 4;
   }
   if (m_temp > 353) {
      dm -= 6;
   }
   else if (m_temp > 303) {
      dm -= 2;
   }
   m_hydro = std::max(0, std::min(10, dice::D2() - 7 + dm));
   m_hydro_dist = dice::D2() - 2;
   m_HydroExact = std::max(0, std::min(100, 10 * m_hydro + dice::D10_1() - 5));

   // Albedo
   if (m_hydro > 5) {
      m_albedo += (dice::D2() - 4) * 0.03f;
   }
   else if (m_hydro > 1) {
      m_albedo += (dice::D2() - 2) * 0.02f;
   }
}

void Terrestrial::GenHydroProfile(TCHAR* buff, int len) const
{
   swprintf_s(buff, len, L"%s-%s:%02d", eHex[m_hydro], eHex[m_hydro_dist], m_HydroExact);
}

TSize Terrestrial::MoonSize()
{
   TSize size = sR;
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
      int s = m_size - dice::D1() - 1;
      if (s < 0) {
         size = TSize::sS;
      }
      else if (s == 0) {
         size = TSize::sR;
      }
      else {
         size = (TSize)(size);
      }
   }
   if (m_size == TSize::s1) {
      size = TSize::sS;
   }
   if (m_size - size == 2) {
      dd = dice::D2();
      if (dd == 2) {
         size = (TSize)(m_size - 1);
      }
      if (dd == 12) {
         size = m_size;
      }
   }
   return size;
}

void Terrestrial::BaseTemp()
{
   float tilt_factor = sin(m_tilt * 3.141592f / 180.f);
   float rot_factor = 1.f;
   if (m_solar_day > 0.f) {
      rot_factor = sqrt(m_solar_day) / 50.f;
   }
   float geo_factor = (10 - m_hydro) * 0.05f;
   if (m_hydro_dist >= 9) {
      geo_factor+= 0.1f;
   }
   else if (m_hydro_dist <= 1) {
      geo_factor -= 0.1f;
   }
   float all_factor = std::max(0.f, std::min(1.f, tilt_factor + rot_factor + geo_factor));
   float atm_factor = 1.f + m_pressure;
   float lm = all_factor / atm_factor;
   m_min_temp = m_temp * pow((1.f - lm) * (1.f - Eccentricity()) * (1.f - Eccentricity()), 0.25f);
   m_max_temp = m_temp * pow((1.f + lm) * (1.f + Eccentricity()) * (1.f - Eccentricity()), 0.25f);
}

void Terrestrial::GenTempProfile(TCHAR* buffer, int len) const
{
   swprintf(buffer, len, L"%.f/%.f/%.f K", m_min_temp, m_temp, m_max_temp);
}

void Terrestrial::BaseHabitability()
{
   bool worst = false;
   int hab = 10;
   // size
   if (m_size <= 4 || m_size > 20) {
      hab -= 1;
      worst = true;
   }
   else if (m_size >= 9) {
      hab += 1;
      worst = true;
   }
   // atmosphere
   switch (m_atmosphere) {
      case 0:
      case 1:
      case 10:
         hab -= 8;
         break;
      case 2:
      case 14:
         hab -= 4;
         break;
      case 3:
      case 13:
         hab -= 3;
         break;
      case 4:
      case 9:
         hab -= 2;
         break;
      case 5:
      case 7:
      case 8:
         hab -= 1;
         break;
      case 11:
         hab -= 10;
         break;
      case 12:
      case 15:
      case 16:
      case 17:
         hab -= 12;
         break;
      default:
         break;
   }
   // Low O2 taint
   if (m_atm.taint == 1) {
      for (auto& t : m_taints) {
         if (t->m_type == 20) {
            hab -= 2;
         }
      }
   }
   // hydro
   if (m_hydro == 0) {
      hab -= 4;
   }
   else if (m_hydro <= 3) {
      hab -= 2;
   }
   else if (m_hydro == 9) {
      hab -= 1;
   }
   else if (m_hydro == 10) {
      hab -= 2;
   }
   // tidal lock
   if (m_tidalLock == 1) {
      hab -= 2;
   }
   // temperature
   if (m_max_temp > 323.f) {
      hab -= 2;
   }
   else if (m_max_temp < 279.f) {
      hab -= 2;
   }
   if (m_temp > 323.f) {
      hab -= 4;
   }
   else if (m_temp >= 304.f) {
      hab -= 2;
   }
   else if (m_temp < 273.f) {
      hab -= 2;
   }
   if (m_min_temp < 200.f) {
      hab -= 2;
   }
   // gravity
   if (m_grav < 0.2f || (worst && m_grav < 0.4f)) {
      hab -= 4;
   }
   else if (m_grav < 0.4f || (worst && m_grav < 0.7f)) {
      hab -= 2;
   }
   else if (m_grav < 0.7f || (worst && m_grav < 0.9f)) {
      hab -= 1;
   }
   else if (m_grav > 2.f || (worst && m_grav > 1.4f)) {
      hab -= 6;
   }
   else if (m_grav > 1.4f || (worst && m_grav > 1.1f)) {
      hab -= 3;
   }
   else if (m_grav > 1.1f || (worst && m_grav > 0.9f)) {
      hab -= 1;
   }
   else if (m_grav > 0.9f || worst) {
      hab += 0;
   }
   else {
      hab += 1;
   }
   m_habitability = std::max(0, hab);
   if (m_habitability == 0) {
      CheckTech(8);
   }
   else if (m_habitability<3) {
      CheckTech(5);
   }
   else if (m_habitability<8) {
      CheckTech(3);
   }
}

void Terrestrial::BaseBiology()
{
   int dm = 0;
   switch (m_atmosphere) {
      case 0:
         dm -= 6;
         break;
      case 1:
         dm -= 4;
         break;
      case 2:
      case 3:
      case 14:
         dm -= 3;
         break;
      case 4:
      case 5:
         dm -= 2;
         break;
      case 6:
      case 7:
         dm += 0;
         break;
      case 8:
      case 9:
      case 13:
         dm += 2;
         break;
      case 10:
         dm -= 3;
         break;
      case 11:
         dm -= 5;
         break;
      case 12:
         dm -= 7;
         break;
      default:
         dm -= 5;
         break;
   }
   int adm = dm; // atmosphere dm

   // turn off life check if outside habitable zone
   float rat = std::abs(m_orbit->HZCODelta());
   if (rat > 1.f) {
      if (dice::D2() != 12) {
         dm -= 20;
      }
   }
   // if world is barren make extra check
   if (m_atmosphere == 0 && m_hydro == 0) {
      if (dice::D2() < 12) {
         dm -= 20;
      }
   }

   switch (m_hydro) {
      case 0:
         dm -= 4;
         break;
      case 1:
      case 2:
      case 3:
         dm -= 2;
         break;
      case 4:
      case 5:
         dm += 0;
         break;
      case 6:
      case 7:
      case 8:
         dm += 1;
         break;
      default:
         dm += 2;
         break;
   }

   float age = m_ss->Primary()->Age();
   if (age < 0.2f) {
      dm -= 6;
   }
   else if (age < 1.f) {
      dm -= 2;
   }
   else if (age > 4.f) {
      dm += 1;
   }

   if (m_max_temp > 353.f) {
      dm -= 2;
   }
   else if (m_max_temp < 273.f) {
      dm -= 4;
   }
   if (m_temp > 353.f) {
      dm -= 4;
   }
   else if (m_temp < 273.f) {
      dm -= 2;
   }
   else if (m_temp >= 279.f && m_temp <= 303.f) {
      dm += 2;
   }

   dm = std::max(-12, std::min(4, dm));
   m_bio_mass = std::max(0, dice::D2() + dm); // 0 - 16

   // SC 2 - Exotic Biology
   if (m_atmosphere < 3 || m_atmosphere >= 15 || (m_atmosphere >= 10 && m_atmosphere <= 12)) {
      if (m_bio_mass > 0) {
         m_bio_mass += (-adm - 1);
      }
   }

   // SC 1 - Bio taint
   if (m_atm.taint == 1) {
      for (auto& t : m_taints) {
         if (t->m_type == 11) { // B -Bio
            m_bio_mass = std::max((unsigned short)1, m_bio_mass);
         }
      }
   }
   dm = std::min((unsigned short)9, m_bio_mass)-7;
   if (m_atmosphere < 4 || m_atmosphere>9) {
      dm -= 2;
   }
   if (m_atm.taint == 1) {
      for (auto& t : m_taints) {
         if (t->m_type == 20) { // L - Low
            dm -= 2;
         }
      }
   }
   if (age <= 1.f) {
      dm -= 10;
   }
   else if (age <= 2.f) {
      dm -= 8;
   }
   else if (age <= 3.f) {
      dm -= 4;
   }
   else if (age <= 4.f) {
      dm -= 2;
   }
   m_bio_complex = std::max(1, dice::D2() + dm); // 1 - 14
   if (m_bio_mass == 0) {
      m_bio_complex = 0;
   }

   if (m_bio_complex >= 8) {
      m_bio_L_sophont = (dice::D2() + std::min((unsigned short)9, m_bio_complex) >= 20);
      m_bio_E_sophont = (dice::D2() + std::min((unsigned short)9, m_bio_complex) + (age > 5.f ? 1 : 0) >= 20);
   }
   m_bio_diversity = std::max((short)0, (short)(dice::D2() - 7 + std::ceil((m_bio_mass + m_bio_complex) / 2.f))); // 0 - 20
   if (m_bio_mass == 0) {
      m_bio_diversity = 0;
   }

   dm = 0;
   switch (m_atmosphere) {
      case 0:
      case 1:
      case 11:
      case 16:
      case 17:
         dm -= 8;
         break;
      case 2:
      case 4:
      case 7:
      case 9:
         dm +=0;
         break;
      case 3:
      case 5:
      case 8:
         dm += 1;
         break;
      case 6:
         dm += 2;
         break;
      case 10:
      case 15:
         dm -= 6;
         break;
      case 12:
         dm -= 10;
         break;
      case 13:
      case 14:
         dm -= 1;
         break;
      default:
         dm += 0;
         break;
   }
   if (m_atm.taint == 1) {
      dm -= 2;
   }
   if (age > 8.f) {
      dm -= 2;
   }
   m_bio_compatibility = std::max(0, (int)std::floor(dice::D2() - m_bio_complex * 0.5f + dm)); // 0 - 14
   if (m_bio_mass == 0) {
      m_bio_compatibility = 0;
   }
   m_bio_value = (m_bio_L_sophont ? 10.f : 0.f) + (float)std::pow(m_bio_mass*m_bio_complex*m_bio_diversity*m_bio_compatibility, 0.25f);
}

void Terrestrial::GenBioProfile(TCHAR* buff, int len) const
{
   swprintf_s(buff, len, L"%s%s%s%s%s", (m_bio_L_sophont ? L"*" : L""), eHex[m_bio_mass], eHex[m_bio_complex], eHex[m_bio_diversity], eHex[m_bio_compatibility]);
}

void Terrestrial::Save(std::ofstream& output) const
{
   Body::Save(output);
   Planet::Save(output);
   Body::StarIO::WriteData(output, m_o2);
   Body::StarIO::WriteData(output, m_sub);
   Body::StarIO::WriteData(output, m_hazard);
   Body::StarIO::WriteData(output, m_hydro_dist);
   Body::StarIO::WriteData(output, m_HydroExact);
   Body::StarIO::WriteData(output, m_min_temp);
   Body::StarIO::WriteData(output, m_max_temp);
   Body::StarIO::WriteData(output, m_bio_mass);
   Body::StarIO::WriteData(output, m_bio_complex);
   Body::StarIO::WriteData(output, m_bio_L_sophont);
   Body::StarIO::WriteData(output, m_bio_E_sophont);
   Body::StarIO::WriteData(output, m_bio_diversity);
   Body::StarIO::WriteData(output, m_bio_compatibility);
   Body::StarIO::WriteData(output, m_refuel);
   Body::StarIO::WriteData(output, m_atm);
#if 0
   std::vector<Taint*> m_taints;
#endif
}

Terrestrial::Terrestrial(SolarSystem* ss, OrbitCenter* orbit, std::ifstream& input)
   : Body(ss, orbit, input), Planet(this, input)
{
   StarIO::ReadData(input, m_o2);
   StarIO::ReadData(input, m_sub);
   StarIO::ReadData(input, m_hazard);
   StarIO::ReadData(input, m_hydro_dist);
   StarIO::ReadData(input, m_HydroExact);
   StarIO::ReadData(input, m_min_temp);
   StarIO::ReadData(input, m_max_temp);
   StarIO::ReadData(input, m_bio_mass);
   StarIO::ReadData(input, m_bio_complex);
   StarIO::ReadData(input, m_bio_L_sophont);
   StarIO::ReadData(input, m_bio_E_sophont);
   StarIO::ReadData(input, m_bio_diversity);
   StarIO::ReadData(input, m_bio_compatibility);
   StarIO::ReadData(input, m_refuel);
   StarIO::ReadData(input, m_atm);
}

void Terrestrial::BaseResource()
{
   int dm = -7;
   if (m_size < 16) {
      dm += (int)m_size;
   }
   if (m_density > 1.12f) {
      dm += 2;
   }
   else if (m_density < 0.5f) {
      dm -= 2;
   }
   if (m_bio_mass >= 3) {
      dm += 2;
   }
   if (m_bio_diversity >= 11) {
      dm += 2;
   }
   else if (m_bio_diversity >= 8) {
      dm += 1;
   }
   if (m_bio_compatibility <= 3 && m_bio_mass > 0) {
      dm -= 1;
   }
   else if (m_bio_compatibility >= 8) {
      dm += 2;
   }
   m_resource = std::max(2, std::min(12, dm + dice::D2()));
}

void Terrestrial::BaseValue()
{
   m_refuel = 0;
   if (m_orbit->CenterType() == Orbit::Body && m_orbit->PrimaryBody()->BType() == BTGas) {
      const Body* gg = m_orbit->PrimaryBody();
      if (gg->AtmosphereNo() == 26) { //S
         m_refuel += 3;
      }
      else if (gg->AtmosphereNo() == 21) { // M
         m_refuel += 2;
      }
      else if (gg->AtmosphereNo() == 20) { //L
         m_refuel += 1;
      }
   }
   if (m_temp > 273.f && m_hydro>0) {
      m_refuel += 1;
   }
   if (m_hydro == 0) {
      m_refuel += 0;
   }
   else if (m_hydro < 3) {
      m_refuel += 1;
   }
   else if (m_hydro < 9) {
      m_refuel += 2;
   }
   else {
      m_refuel += 1;
   }

   m_value = m_habitability * 2.5f + ((m_bio_L_sophont && m_bio_compatibility>3) ? m_resource * 1.5f : 0.f) + m_resource + m_refuel;// max = 25 + 18 + 12 + 6 = 61
}

void Terrestrial::GenValueProfile(TCHAR* buff, int len) const
{
   swprintf_s(buff, len, L"%s-%s-%s-%s-%s-%.1f", eHex[m_habitability], (m_bio_L_sophont ? eHex[10] : eHex[0]), eHex[m_resource], eHex[m_refuel], eHex[m_min_tech], m_value);
}

