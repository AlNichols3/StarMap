#include "SolarSystem.h"
#include "OrbitCenter.h"
#include "Body.h"
#include "Star.h"
#include "Dice.h"

static float orbit_table[] = { 0.f, 0.4f, 0.7f, 1.0f, 1.6f, 2.8f, 5.2f, 10.f, 20.f, 40.f, 77.f, 154.f, 308.f, 615.f, 1230.f, 2500.f, 4900.f, 9800.f, 19500.f, 39500.f, 78700.f };

OrbitCenter::OrbitCenter(const TCHAR *name, Star* star)
   : m_ss(star->GetSS())
   , m_p_type(Orbit::CenterType::Empty)
   , m_o_type(BodyType::BTStar)
   , m_ot(OrbitType::Standard)
   , m_orbit(0.f)
   , m_r_AU(0.f)
   , m_e(0.f)
   , m_mass(star->Mass())
   , m_luminosity(star->Luminosity())
   , m_t4(0.f)
   , m_spread(0.f)
   // , m_per(0.)

{
   swprintf_s(m_name, 10, L"%s", name);
   m_primary.star = nullptr;
   m_other.star = star;
   m_mao = OrbitCenter::ToOrbitNo(0.02f * star->Radius());
   m_hzco = OrbitCenter::ToOrbitNo(sqrt(m_luminosity));
}

OrbitCenter::OrbitCenter(const TCHAR* name, OrbitCenter* center, float radiusON, OrbitType ot)
   : m_ss(center->m_ss)
   , m_p_type(Orbit::CenterType::Center)
   , m_o_type(BodyType::BTEmpty)
   , m_ot(ot)
   , m_orbit(radiusON)
   , m_r_AU(ToAU(radiusON))
   , m_e(0.)
   , m_mass(center->Mass())
   , m_luminosity(center->Luminosity())
   , m_t4(center->Luminosity() / (RadiusAU() * RadiusAU()))
   // , m_per(0.)
   , m_mao(-1.f)
   , m_hzco(-1.f)
   , m_spread(center->Spread())
{
   swprintf_s(m_name, 20, L"%s", name);
   m_primary.center = center;
   m_other.center = nullptr;
}

//
// This one is used for moons
//
OrbitCenter::OrbitCenter(const TCHAR* name, Body* center, float radiusPD, OrbitType ot)
   : m_ss(center->GetSS())
   , m_p_type(Orbit::CenterType::Body)
   , m_o_type(BodyType::BTEmpty)
   , m_ot(ot)
   , m_orbit(radiusPD)
   , m_r_AU(ToAU(radiusPD))
   , m_e(0.)
   , m_mass(center->MassSol())
   , m_luminosity(0.f)
   , m_t4(pow(center->Temperature()/273.f, 4.f))
   // , m_per(0.)
   , m_mao(-1.f)
   , m_hzco(-1.f)
   , m_spread(0.)
{
   swprintf_s(m_name, 20, L"%s", name);
   m_primary.body = center;
   m_other.body = nullptr;
}

OrbitCenter::~OrbitCenter()
{
   switch (m_o_type) {
      case BTCenter:
         delete m_other.center;
         break;
      case BTBelt:
      case BTGas:
      case BTRock:
      case BTStar:
         delete m_other.body;
         break;
   }
   switch (m_o_type) {
      case BTStar:
      case BTCenter:
         switch (m_p_type) {
            case Orbit::Center: // another center
               delete m_primary.center;
               break;
            case Orbit::Body: // an actual object
            case Orbit::Star: // a star
            case Orbit::Empty:
               break;
         }
         break;
      case BTGas:
      case BTRock:
      case BTBelt:
      case BTEmpty:
         break;
   }
}

//
// This one is used by companion stars
//
void OrbitCenter::PlaceStar(Star* star)
{
   if (m_o_type != BodyType::BTEmpty) {
      // Add error message
   }
   else {
      m_o_type = BodyType::BTStar;
      m_other.star = star;
      m_mass += star->Mass();
      m_luminosity += star->Luminosity();
      m_e = BaseEccentricity();
      // mao calc
      m_mao = std::min(0.5f + m_e, 3.f * (1 + m_e) * m_orbit);
      float maoAUs = 0.02f * star->Radius();
      float maoAUp = 0.02f * PrimaryStar()->Radius();
      float maoAU = OrbitCenter::ToOrbitNo(std::max(maoAUp, maoAUs));
      if (maoAU > 0.2f) {
         m_mao += maoAU;
      }
      m_hzco = OrbitCenter::ToOrbitNo(sqrt(m_luminosity));
   }
}

//
// This one is used by Secondary Stars - so might have planets
//

void OrbitCenter::PlaceCenter(OrbitCenter* other)
{
   if (m_o_type != BodyType::BTEmpty) {
      // Add error message
   }
   else {
      m_o_type = BodyType::BTCenter;
      m_other.center = other;
      m_e = BaseEccentricity();
      m_mass += other->Mass();
      m_luminosity += other->Luminosity();
      float exclude = 1.f;
      if (other->MAO() > 0.2f) {
         exclude += other->MAO();
      }
      if (other->Eccentricity() > 0.2f) {
         exclude += 1.f;
      }
      if (other->Eccentricity() > 0.5f) {
         exclude += 1.f;
      }
      m_mao = m_orbit + exclude;
      m_primary.center->m_mxo = std::min(m_orbit - exclude, m_primary.center->m_mxo);
      float other_e = 2.f + exclude;
      OrbitCenter* closer = m_primary.center->m_other.center;
      if (closer != nullptr) {
         float closer_e = 3.f;
         if (closer->Eccentricity() > 0.2f) {
            closer_e += 1.f;
         }
         if (closer->Eccentricity() > 0.5f) {
            closer_e += 1.f;
         }
         bool touch_closer = false;
         if (m_orbit < 5.51f) {    // close
            // nothing closer than close does anything
         }
         else if (m_orbit < 11.51f) {    // near
            if (closer->OrbitNo() >= 0.5f) {
               touch_closer = true;
            }
         }
         else {    // far
            if (closer->OrbitNo() >= 5.51f) {
               touch_closer = true;
            }
         }
         if (touch_closer) {
            other_e = std::max(other_e, closer_e) + 1.f;
            closer->m_mxo = std::max(std::min(closer->m_orbit - other_e, closer->m_mxo), closer->m_mao);
         }
      }
      other->m_mxo = std::max(std::min(m_orbit - other_e, other->m_mxo), other->m_mao);
      other->m_t4 += m_t4;
      m_hzco = OrbitCenter::ToOrbitNo(sqrt(m_luminosity));
   }
}

void OrbitCenter::PlaceBody(Body* body, BodyType bt)
{
   // These need to be pre defined
   if (m_o_type != bt) {
      // Add error message
   }
   else {
      m_other.body = body;
      m_e = BaseEccentricity();
   }
}

float OrbitCenter::ToAU(float orb)
{
   int morb = (int)floor(orb);
   float delta = orbit_table[morb + 1] - orbit_table[morb];
   return orbit_table[morb] + (orb - morb) * delta;
}

float OrbitCenter::ToOrbitNo(float au) {
   int len = sizeof(orbit_table) / sizeof(float);
   int omin = 0;
   int omax = len;
   while ((omax - omin) > 1) {
      int omid = (omin + omax) / 2;
      float aumid = orbit_table[omid];
      if (au > aumid) {
         omin = omid;
      }
      else if (au < aumid) {
         omax = omid;
      }
      else {
         return (float)omid;
      }
   }
   return omin + (au - orbit_table[omin]) / (orbit_table[omax] - orbit_table[omin]);
}

float OrbitCenter::BaseEccentricity(int dm)
{
   float ecc = 0.;
   Star* ssprim = nullptr;
   if (m_ss->Stars() > 0) {
      ssprim = m_ss->Primary();
   }
   // eccentricity
   if (m_o_type == BodyType::BTStar) {
      dm += 2;
   }
   if (m_ss->Primary()->Class() == SClass::Prim) {
      dm += 1;
   }
   // For every star the object orbits beyond the first
   dm -= 1;    // Next assumes 1
   dm += StarCount();
   if (m_r_AU <= 1.0 && ssprim->Age() > 1.f) {
      --dm;
   }
   if (m_o_type == BodyType::BTBelt) {
      ++dm;
   }
   switch (m_ot) {
      case OrbitType::Random:
      case OrbitType::Inclined:
      case OrbitType::Retrograde:
         dm += 2;
         break;
      case OrbitType::Eccentric:
         dm += 5;
         break;
      default:
         break;
   }
   if (m_ot == OrbitType::Random) {
      dm += 2;
   }
   int dd = std::min(12, std::max(2, dice::D2() + dm));
   switch (dd) {
      case 2:
      case 3:
      case 4:
      case 5:
         ecc = 0.001f * (dice::D1() - 1);
         break;
      case 6:
      case 7:
         ecc = 0.005f * dice::D1();
         break;
      case 8:
      case 9:
         ecc = 0.03f + 0.01f * dice::D1();
         break;
      case 10:
         ecc = 0.05f * (1 + dice::D1());
         break;
      case 11:
         ecc = 0.05f * (1 + dice::D2());
         break;
      case 12:
         ecc = 0.05f * (6 + dice::D2());
         break;
   }
   return ecc;
}

Star* OrbitCenter::PrimaryStar()
{
   switch (m_p_type) {
      case Orbit::CenterType::Star:
         return m_primary.star;
      case Orbit::CenterType::Center:
         return m_primary.center->PrimaryStar();
      case Orbit::CenterType::Body:
         return m_ss->Primary();
      case Orbit::CenterType::Empty:
         if (m_o_type == BodyType::BTStar) {
            return m_other.star;
         }
         return nullptr;
      default:
         return nullptr;
   }
}

Body* OrbitCenter::PrimaryBody() const
{
   switch (m_p_type) {
      case Orbit::Star:
         return m_primary.star;
      case Orbit::Center:
         return m_primary.center->PrimaryBody();
      case Orbit::Body:
         return m_primary.body;
      case Orbit::Empty:
         return m_other.body;
      default:
         return nullptr;
   }
}

Body* OrbitCenter::OrbitalBody() const
{
   switch (m_o_type) {
      case BTStar:
         return m_other.star;
      case BTCenter:
         return m_other.center->PrimaryBody();
      default:
         return m_other.body;
   }
}

int OrbitCenter::StarCount()
{
   int count = 0;
   switch (m_p_type) {
      case Orbit::Star:
         ++count;
         break;
      case Orbit::Center:
         count += m_primary.center->StarCount();
         break;
      default:
         break;
   }
   switch (m_o_type) {
      case BTStar:
         ++count;
         break;
      case BTCenter:
         count += m_other.center->StarCount();
         break;
      default:
         break;
   }
   return count;
}

void OrbitCenter::Save(std::ofstream& output) const
{
   WriteData(output, m_name);
   WriteData(output, m_p_type);
   WriteData(output, m_o_type);
   WriteData(output, m_ot);
   WriteData(output, m_orbit);
   WriteData(output, m_r_AU);
   WriteData(output, m_e);
   WriteData(output, m_mass);
   WriteData(output, m_luminosity);
   WriteData(output, m_t4);
   WriteData(output, m_mao);
   WriteData(output, m_hzco);
   WriteData(output, m_mxo);
   WriteData(output, m_spread);
   WriteData(output, m_sbo);
   WriteData(output, m_sbon);

   switch (m_o_type) {
      case BTStar:
      case BTCenter:
         switch (m_p_type) {
            case Orbit::Center:    // another center
               m_primary.center->Save(output);
               break;
            case Orbit::Body:    // an actual object
            case Orbit::Star:    // a star
            case Orbit::Empty:
               break;
         }
         break;
      case BTGas:
      case BTRock:
      case BTBelt:
      case BTEmpty:
         break;
   }
   switch (m_o_type) {
      case BTStar:
         m_other.star->Save(output);
         break;
      case BTGas:
      case BTRock:
      case BTBelt:
         m_other.body->Save(output);
         break;
      case BTCenter:
         m_other.center->Save(output);
         break;
      case BTEmpty:
         break;
   }
#if 0
   SolarSystem* m_ss;
#endif
}

OrbitCenter::OrbitCenter(SolarSystem* ss, OrbitCenter *orbit, std::ifstream& input)
   : m_ss(ss)
{
   StarIO::ReadData(input, m_name);
   StarIO::ReadData(input, m_p_type);
   StarIO::ReadData(input, m_o_type);
   StarIO::ReadData(input, m_ot);
   StarIO::ReadData(input, m_orbit);
   StarIO::ReadData(input, m_r_AU);
   StarIO::ReadData(input, m_e);
   StarIO::ReadData(input, m_mass);
   StarIO::ReadData(input, m_luminosity);
   StarIO::ReadData(input, m_t4);
   StarIO::ReadData(input, m_mao);
   StarIO::ReadData(input, m_hzco);
   StarIO::ReadData(input, m_mxo);
   StarIO::ReadData(input, m_spread);
   StarIO::ReadData(input, m_sbo);
   StarIO::ReadData(input, m_sbon);
   switch (m_o_type) {
      case BTStar:
      case BTCenter:
         switch (m_p_type) {
            case Orbit::Center:    // another center
               m_primary.center = new OrbitCenter(ss, orbit, input);
               break;
            case Orbit::Body:    // an actual object
            case Orbit::Star:    // a star
            case Orbit::Empty:
               break;
         }
         break;
      case BTGas:
      case BTRock:
      case BTBelt:
         if (m_p_type == Orbit::Center) {
            m_primary.center = orbit;
         }
         else {
            m_primary.body = orbit->m_other.body;
         }
         break;
      case BTEmpty:
         break;
   }
   switch (m_o_type) {
      case BTStar:
         m_other.star = (Star*)Body::Factory(ss, this, input);
         break;
      case BTGas:
      case BTRock:
      case BTBelt:
         m_other.body = Body::Factory(ss, this, input);
         break;
      case BTCenter:
         m_other.center = new OrbitCenter(ss, orbit, input);
         break;
      case BTEmpty:
         break;
   }
}

Star* OrbitCenter::OrbitalStar()
{
   switch (m_o_type) {
      case BTStar:
         return m_other.star;
         break;
      case BTCenter:
         return m_other.center->PrimaryStar();
      case BTEmpty:
         break;
      default:
         return nullptr;
   }
   // not in other
   switch (m_p_type) {
      case Orbit::Star:
         return m_primary.star;
      case Orbit::Center:
         return m_primary.center->PrimaryStar();
      default:
         return nullptr;
   }
}

float OrbitCenter::RadiusPD() const
{
   const Body* prim = PrimaryBody();
   return RadiusKM() * 0.5f / prim->RadiusKM();
}

float OrbitCenter::BaselineOrbitNumber(int world_count, int sbon)
{
   m_sbon = sbon;
   m_sbo = m_hzco;
   if (sbon < 1) {
      float mm = std::max(m_mao, m_hzco);
      if (mm >= 1.f) {
         m_sbo += -sbon + world_count + (dice::D2() - 2) / 10.f;
      }
      else {
         m_sbo = mm - sbon / 10.f + (dice::D1() - 2) / 100.f;
      }
   }
   else if (sbon > world_count) {
      float mm = m_hzco - sbon + world_count;
      if (mm >= 1.f) {
         m_sbo += -sbon + world_count + (dice::D2() - 7) / 10.f;
      }
      else {
         m_sbo += -(sbon - world_count + (dice::D2() - 7) / 5.f) / 10.f;
      }
      if (m_sbo < m_mao + world_count * 0.01f) {
         m_sbo = std::max(m_hzco - 0.01f, m_mao + world_count * 0.01f);
      }
   }
   else {
      if (m_hzco < 1.0f) {
         m_sbo += (dice::D2() - 7) * 0.01f;
      }
      else {
         m_sbo += (dice::D2() - 7) * 0.1f;
      }
   }
   while (m_sbo < m_mao) {
      if (m_hzco < 1.0f) {
         m_sbo += std::abs(dice::D2() - 7) * 0.01f;
      }
      else {
         m_sbo += std::abs(dice::D2() - 7) * 0.1f;
      }
   }
   return m_sbo;
}

float OrbitCenter::HZCODelta()
{
   if (m_p_type == Orbit::CenterType::Center) {
#if 0
      float hzco = PrimaryOrbit()->HZCO();
      float orbNo = OrbitNo();
      return orbNo - hzco;
#else
      // R = 1.5^orbNo
      // H = 1.5*hzco
      // R/H = 1.5^(orbNo-hzco)
      // ln(R/H) = (orbNo-hzco)*ln(1.5)
      float rat = HZCORatioAU();
      return std::log(rat) / std::log(1.5f);
#endif
   }
   else if (m_p_type == Orbit::CenterType::Body) {
      const Body* bd = PrimaryBody();
      return bd->HZCODelta();
   }
   else {
      return 0.;
   }
}

float OrbitCenter::HZCORatio()
{
   if (m_p_type == Orbit::CenterType::Center) {
      float hzco = PrimaryOrbit()->HZCO();
      float orbNo = OrbitNo();
      return orbNo / hzco;
   }
   else if (m_p_type == Orbit::CenterType::Body) {
      const Body* bd = PrimaryBody();
      return bd->HZCORatio();
   }
   else {
      return 0.;
   }
}

float OrbitCenter::HZCORatioAU()
{
   if (m_p_type == Orbit::CenterType::Center) {
      float hzco = ToAU(PrimaryOrbit()->HZCO());
      float orbNo = ToAU(OrbitNo());
      return orbNo / hzco;
   }
   else if (m_p_type == Orbit::CenterType::Body) {
      const Body* bd = PrimaryBody();
      return bd->HZCORatioAU();
   }
   else {
      return 0.;
   }
}

