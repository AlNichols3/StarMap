#include "Body.h"
#include "Dice.h"
#include "Star.h"
#include "OrbitCenter.h"
#include "Belt.h"
#include "GasGiant.h"
#include "Terrestrial.h"

#include <map>

std::map<const BodyType, const TCHAR*> type_names = { { BTStar, L"Star" }, { BTGas, L"Gas Giant" }, { BTRock, L"Earthlike" }, { BTBelt, L"Planetary Belt" }, { BTEmpty, L"Empty" } };
//                                         0     1     2     3     4     5     6     7     8     9    10    11    12    13    14    15    16    17    18    19    20    21    22    23    24    25    26    27    28    29    30    31    32    33    34    35    36    37    38    39
std::vector<const TCHAR*> Body::eHex = { L"0", L"1", L"2", L"3", L"4", L"5", L"6", L"7", L"8", L"9", L"A", L"B", L"C", L"D", L"E", L"F", L"G", L"H", L"J", L"K", L"L", L"M", L"N", L"P", L"Q", L"R", L"S", L"T", L"U", L"V", L"W", L"X", L"Y", L"Z", L"*", L"?", L"+", L"-", L"I", L"O" };

Body::Body(const TCHAR* name, SolarSystem* ss, const TCHAR* des, OrbitCenter* orbit, BodyType bt)
   : m_ss(ss)
   , m_orbit(orbit)
   , m_bt(bt)
{
   if (bt != BTStar) {
      SetTemperature(279.f * (float)pow(orbit->T4()*(1-m_albedo)*(1+m_green), 0.25f));
   }
   swprintf(m_name, 100, L"%s %s", name, des);
   swprintf(m_des, 8, L"%s", des);
}

Body::Body(const TCHAR* name, SolarSystem* ss)
   : m_ss(ss)
   , m_bt(BodyType::BTStar)
   , m_orbit(nullptr)
{
   m_temp = 0.f;
   swprintf(m_name, 100, L"%s", name);
}

Body::~Body() {
   for (auto& o : m_orbits) {
      delete o;
   }
   if (m_civ != nullptr) {
      delete m_civ;
   }
}

void Body::GenCharacteristics(TCHAR* buffer, int len) const
{
   swprintf(buffer, len, L"%s", type_names[m_bt]);
}

void Body::GenTempProfile(TCHAR* buffer, int len) const
{
   swprintf(buffer, len, L"%.f K", Temperature());
}

void Body::GenPopulationProfile(TCHAR* buffer, int len) const
{
   if (m_civ == nullptr) {
      swprintf(buffer, len, L"0-0.0-0-0-0");
   }
   else {
      m_civ->GenPopulationProfile(buffer, len);
   }
}

void Body::GenPortProfile(TCHAR* buffer, int len) const
{
   if (m_civ == nullptr) {
      swprintf(buffer, len, L"X-HN:DN:-5");
   }
   else {
      m_civ->GenPortProfile(buffer, len);
   }
}

void Body::GenRelationProfile(TCHAR* buffer, int len, int which) const
{
   if (m_civ == nullptr) {
      swprintf(buffer, len, L"");
   }
   else {
      m_civ->GenRelationProfile(buffer, len, which);
   }
}

void Body::GenGovProfile(TCHAR* buffer, int len, int which) const
{
   if (m_civ == nullptr) {
      swprintf(buffer, len, L"0-0.0-0-0-0");
   }
   else {
      m_civ->GenGovProfile(buffer, len, which);
   }
}

void Body::GenLawProfile(TCHAR* buffer, int len, int which) const
{
   if (m_civ == nullptr) {
      swprintf(buffer, len, L"0-0.0-0-0-0");
   }
   else {
      m_civ->GenLawProfile(buffer, len, which);
   }
}

void Body::GenTechProfile(TCHAR* buffer, int len, int which) const
{
   if (m_civ == nullptr) {
      swprintf(buffer, len, L"0-0-00000-0000-00-0");
   }
   else {
      m_civ->GenTechProfile(buffer, len, which);
   }
}

void Body::GenCultureProfile(TCHAR* buffer, int len, int which) const
{
   if (m_civ == nullptr) {
      swprintf(buffer, len, L"0000-0000");
   }
   else {
      m_civ->GenCultureProfile(buffer, len, which);
   }
}

void Body::GenEconomyProfile(TCHAR* buffer, int len, int which) const
{
   TCHAR tmp[100];
   if (m_civ == nullptr) {
      swprintf(buffer, len, L"%s", TradeCodeString());
   }
   else {
      m_civ->GenEconProfile(tmp, 100, which);
      swprintf(buffer, len, L"%s, %s", TradeCodeString(), tmp);
   }
}

void Body::GenMilitaryProfile(TCHAR* buffer, int len, int which) const
{
   if (m_civ == nullptr) {
      swprintf(buffer, len, L"00000-000");
   }
   else {
      m_civ->GenMilitaryProfile(buffer, 100, which);
   }
}

void Body::GenTradeCodes()
{
   m_trade_code = TRADE_CODE_NONE;
   m_TradeCode = L"";
   int uwp_s = SizeNo();
   int uwp_a = AtmosphereNo();
   int uwp_h = HydroNo();
   int uwp_p = PopulationNo();
   int uwp_g = GovernmentNo();
   int uwp_l = LawNo();
   int uwp_t = TechNo();

   if (uwp_a >= 4 && uwp_a <= 9 && 4 <= uwp_h && uwp_h <= 8 && 5 <= uwp_p && uwp_p <= 7) {
      if (m_trade_code != TRADE_CODE_NONE) {
         m_TradeCode += L" ";
      }
      m_trade_code += TRADE_CODE_AGRICULTURAL;
      m_TradeCode += L"Ag";
   }
   if (uwp_a == 0) {
      if (uwp_s == 0 && uwp_h == 0) {
         if (m_trade_code != TRADE_CODE_NONE) {
            m_TradeCode += L" ";
         }
         m_trade_code += TRADE_CODE_ASTEROID;
         m_TradeCode += L"As";
      }
      if (m_trade_code != TRADE_CODE_NONE) {
         m_TradeCode += L" ";
      }
      m_trade_code += TRADE_CODE_VACUUM;
      m_TradeCode += L"Va";
   }
   if (uwp_p == 0 && uwp_g == 0 && uwp_l == 0) {
      if (m_trade_code != TRADE_CODE_NONE) {
         m_TradeCode += L" ";
      }
      m_trade_code += TRADE_CODE_BARREN;
      m_TradeCode += L"Ba";
   }
   if (2<=uwp_a && uwp_a<=9 && uwp_h==0) {
      if (m_trade_code != TRADE_CODE_NONE) {
         m_TradeCode += L" ";
      }
      m_trade_code += TRADE_CODE_DESERT;
      m_TradeCode += L"De";
   }
   if (((10<=uwp_a && uwp_a<=12) || 15<=uwp_a) && 1<= uwp_h) {
      if (m_trade_code != TRADE_CODE_NONE) {
         m_TradeCode += L" ";
      }
      m_trade_code += TRADE_CODE_FLUID_OCEANS;
      m_TradeCode += L"Fl";
   }
   if (6<=uwp_s && uwp_s<=8 &&(uwp_a == 5 || uwp_a == 6 || uwp_a ==8) && 5<=uwp_h && uwp_h<=7) {
      if (m_trade_code != TRADE_CODE_NONE) {
         m_TradeCode += L" ";
      }
      m_trade_code += TRADE_CODE_GARDEN;
      m_TradeCode += L"Ga";
   }
   if (uwp_p>=9) {
      if (m_trade_code != TRADE_CODE_NONE) {
         m_TradeCode += L" ";
      }
      m_trade_code += TRADE_CODE_HIGH_POPULATION;
      m_TradeCode += L"Hi";
      if (uwp_a<=2 || uwp_a == 4 || uwp_a == 7 || (9<= uwp_a && uwp_a<=12)) {
         if (m_trade_code != TRADE_CODE_NONE) {
            m_TradeCode += L" ";
         }
         m_trade_code += TRADE_CODE_INDUSTRIAL;
         m_TradeCode += L"In";
      }
   }
   if (uwp_t>=12) {
      if (m_trade_code != TRADE_CODE_NONE) {
         m_TradeCode += L" ";
      }
      m_trade_code += TRADE_CODE_HIGH_TECH;
      m_TradeCode += L"Ht";
   }
   if (uwp_a<=1 && uwp_h>=1) {
      if (m_trade_code != TRADE_CODE_NONE) {
         m_TradeCode += L" ";
      }
      m_trade_code += TRADE_CODE_ICE_CAPPED;
      m_TradeCode += L"Ic";
   }
   if (1<=uwp_p && uwp_p<=3) {
      if (m_trade_code != TRADE_CODE_NONE) {
         m_TradeCode += L" ";
      }
      m_trade_code += TRADE_CODE_LOW_POPULATION;
      m_TradeCode += L"Lo";
   }
   if (1<=uwp_p && uwp_t<=5) {
      if (m_trade_code != TRADE_CODE_NONE) {
         m_TradeCode += L" ";
      }
      m_trade_code += TRADE_CODE_LOW_TECH;
      m_TradeCode += L"Lt";
   }
   if (uwp_a<=3 && uwp_h<=3 && 6<= uwp_p) {
      if (m_trade_code != TRADE_CODE_NONE) {
         m_TradeCode += L" ";
      }
      m_trade_code += TRADE_CODE_NON_AGRICULTURAL;
      m_TradeCode += L"Na";
   }
   if (4<=uwp_p && uwp_p<6) {
      if (m_trade_code != TRADE_CODE_NONE) {
         m_TradeCode += L" ";
      }
      m_trade_code += TRADE_CODE_NON_INDUSTRIAL;
      m_TradeCode += L"Ni";
   }
   if (2<=uwp_a && uwp_a<=5 && uwp_h<=3) {
      if (m_trade_code != TRADE_CODE_NONE) {
         m_TradeCode += L" ";
      }
      m_trade_code += TRADE_CODE_POOR;
      m_TradeCode += L"Po";
   }
   if ((uwp_a == 6 || uwp_a == 8) && 6<=uwp_p && uwp_p<=8 && 4<= uwp_g && uwp_g<=9) {
      if (m_trade_code != TRADE_CODE_NONE) {
         m_TradeCode += L" ";
      }
      m_trade_code += TRADE_CODE_RICH;
      m_TradeCode += L"Ri";
   }
   if (((2<=uwp_a && uwp_a<=9) || uwp_a == 13 || uwp_a == 14) && uwp_h==10) {
      if (m_trade_code != TRADE_CODE_NONE) {
         m_TradeCode += L" ";
      }
      m_trade_code += TRADE_CODE_WATERWORLD;
      m_TradeCode += L"Wa";
   }
   if (m_temp<=222.f) {
      if (m_trade_code != TRADE_CODE_NONE) {
         m_TradeCode += L" ";
      }
      m_trade_code += TRADE_CODE_FROZEN;
      m_TradeCode += L"Fr";
   }
   else if (m_temp <=273.f) {
      if (m_trade_code != TRADE_CODE_NONE) {
         m_TradeCode += L" ";
      }
      m_trade_code += TRADE_CODE_COLD;
      m_TradeCode += L"Co";
   }
   else if (m_temp >= 354.f) {
      if (m_trade_code != TRADE_CODE_NONE) {
         m_TradeCode += L" ";
      }
      m_trade_code += TRADE_CODE_BOILING;
      m_TradeCode += L"Bo";
   }
   else if (m_temp >=304.f) {
      if (m_trade_code != TRADE_CODE_NONE) {
         m_TradeCode += L" ";
      }
      m_trade_code += TRADE_CODE_HOT;
      m_TradeCode += L"Ho";
   }
}

void Body::Complete()
{
   if (m_civ != nullptr) {
      m_civ->PopulationDetail();
      m_civ->GovernmentDetail();
   }
}

void Body::BaseOrbLimits()
{
   switch (m_bt) {
      case BTGas:
      case BTRock:
         {
            float hillSphereAU = (1.f - m_orbit->Eccentricity()) * std::pow(MassSol() / (3.f*m_orbit->Mass()), 1.f / 3.f);
            m_hillSphere = hillSphereAU * 149597870.9f / (2.f*RadiusKM());
            m_rocheLimit = 1.537f * 2.f * RadiusKM();
         }
         break;
      default:
         break;
   }
}

Body* Body::BestBody()
{
   Body* bestBody = this;
   for (auto& o : m_orbits) {
      Body* other = o->OrbitalBody()->BestBody();
      if (bestBody->m_value < other->m_value) {
         bestBody = other;
      }
   }
   return bestBody;
}

float Body::ResourceValue() const
{
   float value = (float)std::pow(2.f, m_resource)-4.f;
   for (auto& o : m_orbits) {
      value += o->OrbitalBody()->ResourceValue();
   }
   return value;
}

float Body::HabitabilityValue() const
{
   float value = (float)std::pow(2.f, m_habitability)-1.f;
   for (auto& o : m_orbits) {
      value += o->OrbitalBody()->HabitabilityValue();
   }
   return value;
}

float Body::BiologicalValue() const
{
   float value = std::pow(2.f, m_bio_value)-1.f;
   for (auto& o : m_orbits) {
      value += o->OrbitalBody()->BiologicalValue();
   }
   return value;
}

void Body::FindImportant(std::vector<const Body*> &important) const
{
   bool me = false;
   for (auto& o : m_orbits) {
      o->OrbitalBody()->FindImportant(important);
   }
   if (m_habitability >= 9) {
      me = true;
   }
   if (m_bio_value >= 9.f) {
      me = true;
   }
   if (m_resource >= 9) {
      me = true;
   }
   if (me) {
      important.push_back(this);
   }
}

void Body::Save(std::ofstream& output) const
{
   WriteData(output, m_bt);

   WriteData(output, m_diameter);
   WriteData(output, m_density);
   WriteData(output, m_mass);
   WriteData(output, m_grav);
   WriteData(output, m_pressure);
   WriteData(output, m_temp);
   WriteData(output, m_hillSphere);
   WriteData(output, m_rocheLimit);
   WriteData(output, r_to_km);
   WriteData(output, m_to_sol);
   WriteData(output, m_albedo);
   WriteData(output, m_green);
   WriteData(output, m_value);
   WriteData(output, m_bio_value);
   WriteData(output, m_name);
   WriteData(output, m_des);
   WriteData(output, m_UWP);
   WriteData(output, m_bt);
   WriteData(output, m_size);
   WriteData(output, m_atmosphere);
   WriteData(output, m_hydro);
   WriteData(output, m_habitability);
   WriteData(output, m_resource);
   WriteData(output, m_min_tech);
   unsigned char nBody = (unsigned char)m_orbits.size();
   WriteData(output, nBody);
   for (auto& o : m_orbits) {
      o->Save(output);
   }
   unsigned char hasCiv = 0;
   if (m_civ != nullptr) {
      WriteData(output, hasCiv);
      m_civ->Save(output);
   }
   else {
      hasCiv = 1;
      WriteData(output, hasCiv);
   }
   // Will be passed into constructor
   // SolarSystem* m_ss;
   // OrbitCenter* m_orbit;
}

Body::Body(SolarSystem* ss, OrbitCenter* orbit, std::ifstream & input)
   : m_ss(ss)
   , m_orbit(orbit)
{
   StarIO::ReadData(input, m_diameter);
   StarIO::ReadData(input, m_density);
   StarIO::ReadData(input, m_mass);
   StarIO::ReadData(input, m_grav);
   StarIO::ReadData(input, m_pressure);
   StarIO::ReadData(input, m_temp);
   StarIO::ReadData(input, m_hillSphere);
   StarIO::ReadData(input, m_rocheLimit);
   StarIO::ReadData(input, r_to_km);
   StarIO::ReadData(input, m_to_sol);
   StarIO::ReadData(input, m_albedo);
   StarIO::ReadData(input, m_green);
   StarIO::ReadData(input, m_value);
   StarIO::ReadData(input, m_bio_value);
   StarIO::ReadData(input, m_name);
   StarIO::ReadData(input, m_des);
   StarIO::ReadData(input, m_UWP);
   StarIO::ReadData(input, m_bt);
   StarIO::ReadData(input, m_size);
   StarIO::ReadData(input, m_atmosphere);
   StarIO::ReadData(input, m_hydro);
   StarIO::ReadData(input, m_habitability);
   StarIO::ReadData(input, m_resource);
   StarIO::ReadData(input, m_min_tech);
   unsigned char nBody;
   StarIO::ReadData(input, nBody);
   orbit->OrbitalBody(this, m_bt);
   for (int i = 0; i < nBody; ++i) {
      m_orbits.push_back(new OrbitCenter(ss, orbit, input));
   }
   unsigned char hasCiv;
   StarIO::ReadData(input, hasCiv);
   if (hasCiv==1) {
      m_civ = new Civilization(this, input);
      SetUWP();
      Complete();
   }
}

Body* Body::Factory(SolarSystem* ss, OrbitCenter* orbit, std::ifstream& input)
{
   BodyType b;
   StarIO::ReadData(input, b);
   switch (b) {
      case BodyType::BTBelt:
         return new Belt(ss, orbit, input);
         break;
      case BodyType::BTGas:
         return new GasGiant(ss, orbit, input);
         break;
      case BodyType::BTRock:
         return new Terrestrial(ss, orbit, input);
         break;
      case BodyType::BTStar:
         return new Star(ss, orbit, input);
         break;
      default:
         break;
   }

   return nullptr;
}

float Body::HZCODelta() const {
   if (m_orbit != nullptr) {
      return m_orbit->HZCODelta();
   }
   else {
      return 0.f;
   }
}

float Body::HZCORatio() const {
   if (m_orbit != nullptr) {
      return m_orbit->HZCORatio();
   }
   else {
      return 0.f;
   }
}

float Body::HZCORatioAU() const {
   if (m_orbit != nullptr) {
      return m_orbit->HZCORatioAU();
   }
   else {
      return 0.f;
   }
}

void Body::AddCiv(CivInit type)
{
   if (m_civ == nullptr) {
      m_civ = new Civilization(type, this);
      SetUWP();
      Complete();
   }
}