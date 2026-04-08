#include "Star.h"
#include "OrbitCenter.h"
#include "Dice.h"

static SType type_table[] = { SType::Special, SType::M, SType::M, SType::M, SType::M, SType::K, SType::K, SType::G, SType::G, SType::F, SType::Hot };
static SType hot_table[]     = { SType::A, SType::A, SType::A, SType::A, SType::A, SType::A, SType::A, SType::A, SType::B, SType::B, SType::O };
static SClass special_table[] = { SClass::VI, SClass::VI, SClass::VI, SClass::VI, SClass::IV, SClass::IV, SClass::IV, SClass::III, SClass::III, SClass::Giants, SClass::Giants };
static SClass unusual_table[] = { SClass::Peculiar, SClass::VI, SClass::IV, SClass::BD, SClass::BD, SClass::BD, SClass::BD, SClass::D, SClass::D, SClass::III, SClass::Giants };
static SClass giant_table[]   = { SClass::III, SClass::III, SClass::III, SClass::III, SClass::III, SClass::III, SClass::III, SClass::II, SClass::II, SClass::Ib, SClass::Ia };
static SClass peculiar_table[] = { SClass::BH, SClass::PSR, SClass::NS, SClass::N, SClass::N, SClass::Proto, SClass::Proto, SClass::Proto, SClass::SC, SClass::SC, SClass::Anomaly, SClass::Anomaly };
static std::vector < std::wstring > type = { L"O", L"B", L"A", L"F", L"G", L"K", L"M" };

static const SecOp sec_op_table[]  = { SecOp::SOOther, SecOp::SOOther, SecOp::SORandom, SecOp::SORandom, SecOp::SORandom, SecOp::SOLesser, SecOp::SOLesser, SecOp::SOSibling, SecOp::SOSibling, SecOp::SOTwin, SecOp::SOTwin };
static const SecOp comp_op_table[] = { SecOp::SOOther, SecOp::SOOther, SecOp::SORandom, SecOp::SORandom, SecOp::SOLesser, SecOp::SOLesser, SecOp::SOSibling, SecOp::SOSibling, SecOp::SOTwin, SecOp::SOTwin, SecOp::SOTwin };
static const SecOp post_op_table[] = { SecOp::SOOther, SecOp::SOOther, SecOp::SORandom, SecOp::SORandom, SecOp::SORandom, SecOp::SORandom, SecOp::SORandom, SecOp::SOLesser, SecOp::SOLesser, SecOp::SOTwin, SecOp::SOTwin };

static const SClass other_table[] = { SClass::D, SClass::D, SClass::D, SClass::D, SClass::D, SClass::D, SClass::BD, SClass::BD, SClass::BD, SClass::BD, SClass::BD };

static float temperature_table[] = { 50000.f, 40000.f, 30000.f, 15000.f, 10000.f, 8000.f, 7500.f, 6500.f, 6000.f, 5600.f, 5200.f, 4400.f, 3700.f, 3000.f, 2400.f } ;

static float  CIa_mass_table[] = { 200.f, 80.f, 60.f, 30.f, 20.f, 15.f, 13.f, 12.f, 12.f, 13.f, 14.f, 18.f, 20.f, 25.f, 30.f };
static float  CIb_mass_table[] = { 150.f, 60.f, 40.f, 25.f, 15.f, 13.f, 12.f, 10.f, 10.f, 11.f, 12.f, 13.f, 15.f, 20.f, 25.f };
static float  CII_mass_table[] = { 130.f, 40.f, 30.f, 20.f, 14.f, 11.f, 10.f, 8.f, 8.f, 10.f, 10.f, 12.f, 14.f, 16.f, 18.f };
static float CIII_mass_table[] = { 110.f, 20.f, 20.f, 10.f, 8.f, 6.f, 4.f, 3.f, 2.5f, 2.4f, 1.1f, 1.5f, 1.8f, 2.4f, 8.f };
static float  CIV_mass_table[] = { 0.f, 0.f, 20.f, 10.f, 4.f, 2.3f, 2.f, 1.5f, 1.7f, 1.2f, 1.5f, 1.8f, 0.f, 0.f, 0.f };
static float   CV_mass_table[] = { 90.f, 60.f, 18.f, 5.f, 2.2f, 1.8f, 1.5f, 1.3f, 1.1f, 0.9f, 0.8f, 0.7f, 0.5f, 0.16f, 0.08f };
static float  CVI_mass_table[] = { 2.f, 1.5f, 0.5f, 0.4f, 0.f, 0.f, 0.f, 0.f, 0.8f, 0.7f, 0.6f, 0.5f, 0.4f, 0.12f, 0.075f };

static float  CIa_diam_table[] = { 25.0f, 22.0f, 20.f, 60.f, 120.f, 180.f, 210.f, 280.f, 330.f, 360.f, 420.f, 600.f, 900.f, 1200.f, 1800.f };
static float  CIb_diam_table[] = { 24.0f, 20.0f, 14.f, 25.f, 50.f, 75.f, 85.f, 115.f, 135.f, 150.f, 180.f, 260.f, 380.f, 600.f, 800.f };
static float  CII_diam_table[] = { 22.0f, 18.0f, 12.f, 14.f, 30.f, 45.f, 50.f, 66.f, 77.f, 90.f, 110.f, 160.f, 230.f, 350.f, 500.f };
static float CIII_diam_table[] = { 21.0f, 15.0f, 10.f, 6.f, 5.f, 5.f, 5.f, 5.f, 10.f, 15.f, 20.f, 40.f, 60.f, 100.f, 200.f };
static float  CIV_diam_table[] = { 0.0f, 0.0f, 8.f, 5.f, 4.f, 3.f, 3.f, 2.f, 3.f, 4.f, 6.f, 8.f, 0.f, 0.f, 0.f };
static float   CV_diam_table[] = { 20.0f, 12.0f, 7.f, 3.5f, 2.2f, 2.f, 1.7f, 1.5f, 1.1f, 0.95f, 0.9f, 0.8f, 0.7f, 0.2f, 0.1f };
static float  CVI_diam_table[] = { 0.18f, 0.18f, 0.2f, 0.5f, 0.0f, 0.0f, 0.0f, 0.0f, 0.8f, 0.7f, 0.6f, 0.5f, 0.4f, 0.1f, 0.08f };

static int mass_temp_step[] =  { 0, 5, 10, 15, 20, 25, 30, 35, 40, 45, 50, 55, 60, 65, 69 };

static std::vector < std::wstring > class_name = { L"Ia", L"Ib", L"II", L"III", L"IV", L"V", L"VI", L"BD", L"N", L"Proto", L"Prim", L"SC", L"D", L"BH", L"PSR", L"NS", L"Anomaly" };

Star::Star(const TCHAR* name, SolarSystem* ss, int tdm)
   : Body(name, ss)
{
   BaseType(0, false);
   m_temp = BaseTemperature();
   m_mass = BaseMass();
   m_diameter = BaseDiameter();
   BaseCharacter();
   swprintf(m_des, 8, L"A");
}

Star::Star(const TCHAR* name, SolarSystem* ss, const TCHAR* des, NPType npType, OrbitCenter* orbit)
   : Body(name, ss, des, orbit, BodyType::BTStar)
{
   Star* primary = ss->Primary();
   SecOp secType = sec_op_table[0];
   int tdm = 0;
   if (primary->Class() == SClass::IV || primary->Class() == SClass::III) {
      tdm = -1;
   }
   unsigned char dd = std::min(10, std::max(0, dice::D2() - 2 + tdm));
   switch (npType) {
      case NPType::Secondary:
         secType = sec_op_table[dd];
         break;
      case NPType::Companion:
         secType = comp_op_table[dd];
         break;
      case NPType::PostStellar:
         secType = post_op_table[dd];
         break;
   }
   if (secType == SecOp::SORandom) {
      BaseType(tdm, true);
      m_temp = BaseTemperature();
      m_mass = BaseMass();
      m_diameter = BaseDiameter();
      if (m_type < primary->m_type) {
         secType = SecOp::SOLesser;
      }
      else if (m_type == primary->m_type) {
         if (m_sub > primary->m_sub) {
            secType = SecOp::SOLesser;
         }
      }
#if 0
      if (m_class > primary->m_class) {
         secType == SecOp::Lesser;
      }
      else if (m_class == primary->m_class) {
      }
#endif
   }

   if (secType == SecOp::SOLesser) {
      m_class = primary->Class();
      m_sub = dice::D10_1() - 1;
      if (primary->Type() == SType::M) {
         m_type = SType::M;
         if (m_sub <= primary->Sub()) {
            m_class = SClass::BD;
         }
      }
      else {
         m_type = static_cast<SType>(static_cast<char>(primary->Type()) + 1);
      }
      if (m_class == SClass::IV) {
         int ht = (m_type) * 10 + m_sub;
         int mx = (SType::K) *10 + 4;
         if (ht > mx) {
            m_class = SClass::V;
         }
      }
      if (m_class == SClass::VI && m_type > SType::B && m_type < SType::G) {
         m_type = SType::G;
      }
      m_temp = BaseTemperature();
      m_mass = BaseMass();
      m_diameter = BaseDiameter();
   }
   else if (secType == SecOp::SOSibling) {
      m_class = primary->Class();
      m_type = primary->Type();
      m_sub = primary->Sub() + dice::D1();
      if (m_sub > 9) {
         if (primary->Type() < 6) {
            m_sub -= 10;
            m_type = static_cast<SType>(static_cast<char>(primary->Type()) + 1);
         }
         else {
            m_sub = 9;
         }
      }
      if (m_class == SClass::IV) {
         int ht = (m_type) * 10 + m_sub;
         int mx = (SType::K) *10 + 4;
         if (ht > mx) {
            m_class = SClass::V;
         }
      }
      if (m_class == SClass::VI && m_type > SType::B && m_type < SType::G) {
         m_type = SType::G;
      }
      m_temp = BaseTemperature();
      m_mass = BaseMass();
      m_diameter = BaseDiameter();
   }
   else if (secType == SecOp::SOTwin) {
      m_class = primary->Class();
      m_type = primary->Type();
      m_sub = primary->Sub();
      m_temp = BaseTemperature();
      m_mass = primary->Mass() * (1.f - 0.1f * dice::D1());
      m_diameter = primary->Radius() * 2.f * (1.f - 0.1f * dice::D1());
   }
   else if (secType == SecOp::SOOther) {
      unsigned char dd = std::min(10, std::max(0, dice::D2() - 2));
      m_class = other_table[dd];
      m_temp = BaseTemperature();
      m_mass = BaseMass();
      m_diameter = BaseDiameter();
   }
   if (m_class == SClass::IV && m_type == SType::K && m_sub > 4) {
      m_sub -= 5;
   }
   BaseCharacter();
   r_to_km = 675700.f; // Solar Diameters
   m_to_sol = 1.f;
}

void Star::BaseType(int tdm, bool peculiar)
{
   m_class = SClass::V;
   unsigned char dd = std::min(10, std::max(0, dice::D2() - 2 - tdm));
   SType tt = type_table[dd];
   if (tt == SType::Special) { // use special table
      dd = std::min(10, std::max(0, dice::D2() - 2));
      SClass cc;
      if (peculiar) {
         cc = unusual_table[dd];
      }
      else {
         cc = special_table[dd];
      }
      if (cc == SClass::Giants) { // use giant table
         dd = std::min(10, std::max(0, dice::D2() - 2));
         cc = giant_table[dd];
      }
      else if (cc == SClass::Peculiar) {
         dd = std::min(10, std::max(0, dice::D2() - 2));
         cc = peculiar_table[dd];
      }
      m_class = cc;
      m_type = FindType(m_class);
   }
   else if (tt == SType::Hot) { // use hot table
      dd = std::min(10, std::max(0, dice::D2() - 2));
      m_type = hot_table[dd];
   }
   else {
      m_type = tt;
   }
   m_sub = dice::D10_1() - 1;
   if (m_class == SClass::IV && m_type == SType::K && m_sub > 4) {
      m_sub -= 5;
   }
}

void Star::BaseCharacter()
{
   m_luminosity = pow(m_diameter, 2.f) * pow(m_temp / 5772.f, 4.f);


   m_life = 10.f / pow(m_mass, 2.5f);
   if (m_class == SClass::IV) {
      float sgls = m_life / (4.f + m_mass);
      m_age = m_life + sgls * dice::D100_1() / 100.f;
      m_life += sgls;
   }
   else if (m_class == SClass::III) {
      float sgls = m_life / (4.f + m_mass);
      float gls = m_life / (10.f * pow(m_mass, 3.f));
      m_age = m_life + sgls + gls * dice::D100_1() / 100.f;
      m_life += sgls + gls;
   }
   else { // Class V
      int d1 = dice::D1();
      int d2 = dice::D3_1();
      int d3 = dice::D10_1();
      int d4 = dice::D10_1();
      if (m_mass < 0.9f) {
         m_age = std::max(0.01f, d1 * 2.f + d2 - 2.f + (d3 - 1) * 0.1f + (d4 - 1) * 0.01f);
      }
      else {
         float minage = 0.01f;
         if (m_mass > 4.7f) {
            minage = 0.f;
         }
         m_age = std::max(minage, m_life * (dice::D100_1() * 0.01f));
      }
      if (m_age < 0.1f) {
         m_class = SClass::Prim;
      }
   }
}

void Star::GenCharacteristics(TCHAR* buff, int len) const
{
   swprintf_s(buff, len, L"%s-%s%d", class_name[m_class].c_str(), type[m_type].c_str(), m_sub);
}

int Star::SecondaryModifier() const
{
   int sdm = 0;
   switch (m_class) {
      case SClass::Ia:
      case SClass::Ib:
      case SClass::II:
      case SClass::III:
      case SClass::IV:
         sdm = 1;
         break;
      case SClass::V:
      case SClass::VI:
         if (static_cast<int>(m_type) <= 3) {
            sdm = 1;
         }
         break;
      case SClass::BD:
      case SClass::D:
      case SClass::PSR:
      case SClass::NS:
      case SClass::BH:
         sdm = -1;
         break;
   }
   return sdm;
}

float Star::BaseMass() const
{
   int offset = 0;
   float* mass_table = CVI_mass_table;
   switch (m_class) {
      case SClass::Ia:
         mass_table = CIa_mass_table;
         break;
      case SClass::Ib:
         mass_table = CIb_mass_table;
         break;
      case SClass::II:
         mass_table = CII_mass_table;
         break;
      case SClass::III:
         mass_table = CIII_mass_table;
         break;
      case SClass::IV:
         mass_table = CIV_mass_table;
         break;
      case SClass::V:
         mass_table = CV_mass_table;
         break;
      case SClass::VI:
         mass_table = CVI_mass_table;
         break;
      case SClass::BD:
         return 0.08f;
      case SClass::D:
         return 0.6f;
      case SClass::N:
         return 1.f + dice::D1() * 0.1f;
      default:
         mass_table = CVI_mass_table;
         if (m_type > 1 && m_type < 4) {
            offset = 4 - m_type;
         }
   }
   int ht = (m_type+offset) * 10 + m_sub;
   int min = 0;
   int max = 14;
   if (mass_temp_step[14] == ht) {
      return mass_table[14];
   }
   while (max - min > 1) {
      int mid = (min + max) / 2;
      if (mass_temp_step[mid] == ht) {
         return mass_table[mid];
      }
      else if (mass_temp_step[mid] < ht) {
         min = mid;
      }
      else if (mass_temp_step[mid] > ht) {
         max = mid;
      }
   }
   float base = (mass_table[min] * (mass_temp_step[max] - ht) + mass_table[max] * (ht - mass_temp_step[min])) / (mass_temp_step[max] - mass_temp_step[min]);
   return base * (1.f + 0.04f * (dice::D2() - 7));
}

float Star::BaseDiameter() const
{
   float* diam_table = CVI_diam_table;
   switch (m_class) {
      case SClass::Ia:
         diam_table = CIa_diam_table;
         break;
      case SClass::Ib:
         diam_table = CIb_diam_table;
         break;
      case SClass::II:
         diam_table = CII_diam_table;
         break;
      case SClass::III:
         diam_table = CIII_diam_table;
         break;
      case SClass::IV:
         diam_table = CIV_diam_table;
         break;
      case SClass::V:
         diam_table = CV_diam_table;
         break;
      case SClass::VI:
         diam_table = CVI_diam_table;
         break;
      case SClass::BD:
         return 0.1f;
      case SClass::D:
         return 0.017f;
      case SClass::N:
         return 0.000015f;
      default:
         diam_table = CVI_diam_table;
   }
   int ht = (m_type) * 10 + m_sub;
   int min = 0;
   int max = 14;
   if (mass_temp_step[14] == ht) {
      return diam_table[14];
   }
   while (max - min > 1) {
      int mid = (min + max) / 2;
      if (mass_temp_step[mid] == ht) {
         return diam_table[mid];
      }
      else if (mass_temp_step[mid] < ht) {
         min = mid;
      }
      else if (mass_temp_step[mid] > ht) {
         max = mid;
      }
   }
   float base = (diam_table[min] * (mass_temp_step[max] - ht) + diam_table[max] * (ht - mass_temp_step[min])) / (mass_temp_step[max] - mass_temp_step[min]);
   return base * (1.f + 0.04f * (dice::D2() - 7));
}

void Star::Save(std::ofstream& output) const
{
   Body::Save(output);
   WriteData(output, m_class);
   WriteData(output, m_type);
   WriteData(output, m_sub);
   WriteData(output, m_luminosity);
   WriteData(output, m_age);
   WriteData(output, m_life);
}

Star::Star(SolarSystem* ss, OrbitCenter* orbit, std::ifstream& input) : Body(ss, orbit, input)
{
   StarIO::ReadData(input, m_class);
   StarIO::ReadData(input, m_type);
   StarIO::ReadData(input, m_sub);
   StarIO::ReadData(input, m_luminosity);
   StarIO::ReadData(input, m_age);
   StarIO::ReadData(input, m_life);
}

float Star::BaseTemperature() const
{
   switch (m_class) {
      case SClass::Ia:
      case SClass::Ib:
      case SClass::II:
      case SClass::III:
      case SClass::IV:
      case SClass::V:
      case SClass::VI:
      {
         int ht = (m_type) * 10 + m_sub;
         int min = 0;
         int max = 14;
         if (mass_temp_step[14] == ht) {
            return temperature_table[14];
         }
         while (max - min > 1) {
            int mid = (min + max) / 2;
            if (mass_temp_step[mid] == ht) {
               return temperature_table[mid];
            }
            else if (mass_temp_step[mid] < ht) {
               min = mid;
            }
            else if (mass_temp_step[mid] > ht) {
               max = mid;
            }
         }
         return (temperature_table[min] * (mass_temp_step[max] - ht) + temperature_table[max] * (ht - mass_temp_step[min])) / (mass_temp_step[max] - mass_temp_step[min]);
      }
      case SClass::BD:
         return 2400.f;
      case SClass::D: // White Dwarf
      case SClass::N:
         return 5500.f;
         break;
      default:
         return 0.f;
   }
}

COLORREF Star::Color() const
{
   float temp = BaseTemperature();
   temp /= 100;
   int Red = 0;
   int Green = 0;
   int Blue = 0;
   if (temp < 66.f) {
      Red = 255;
      Green = (int)(99.4708025861f * log(temp) - 161.1195681661f);
      Green = std::max(0, std::min(255, Green));
      if (temp < 19.f) {
         Blue = 0;
      }
      else {
         Blue = (int)(138.5177312231f * log(temp - 10.f) - 305.0447927307f);
         Blue = std::max(0, std::min(255, Blue));
      }
   }
   else {
      Red = (int)(329.698727446f * std::pow(temp - 60.f, -0.1332047592f));
      Red = std::max(0, std::min(255, Red));
      Green = (int)(288.1221695283f * std::pow(temp - 60.f, -0.0755148492f));
      Green = std::max(0, std::min(255, Green));
      Blue = 255;
   }
   return RGB(Red, Green, Blue);
}

void Star::BaseSize(int)
{
   m_size = s0;
}

void Star::BaseAtmosphere()
{
   m_atmosphere = 0;
}

void Star::BaseHydro()
{
   m_hydro = 0;
}

void Star::GenSizeProfile(TCHAR* buff, int len) const
{
   swprintf_s(buff, len, L"Star");
}

void Star::GenAtmProfile(TCHAR* buff, int len) const
{
   swprintf_s(buff, len, L"Star");
}

void Star::GenHydroProfile(TCHAR* buff, int len) const
{
   swprintf_s(buff, len, L"Star");
}

SType Star::FindType(SClass sClass) const
{
   unsigned char dd = std::min(10, std::max(0, dice::D2() - 1));
   int hotMax = 10;
   SType tt;

   if (sClass == SClass::IV) {
      if (dd < 5) {
         dd += 5;
      }
      hotMax = 9;
   }
   tt = type_table[dd];

   if (tt == SType::Hot) {
      dd = std::min(hotMax, std::max(0, dice::D2() - 2));
      tt = hot_table[dd];
   }

   if (sClass == SClass::VI) {
      if (tt == SType::F) {
         tt = SType::G;
      }
      else if (tt == SType::A) {
         tt = SType::B;
      }
   }

   return tt;
}