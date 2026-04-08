#include "Planet.h"
#include "Dice.h"
#include "OrbitCenter.h"
#include "SolarSystem.h"
#include "Star.h"


Planet::Planet(Body* body)
   : m_body(body)
   , m_siderial_day(0.f)
   , m_solar_day(0.f)
{
   m_tilt = 1.f;
}

int Planet::BaseNumMoons()
{
   int dmpd = 0;

   if (m_body->OrbitNo() < 1.f) {
      ++dmpd;
   }
   if (m_body->OrbitNo() < m_body->m_orbit->MAO() + 0.15f) {
      ++dmpd;
   }
   if (m_body->OrbitNo() > m_body->m_orbit->MXO() - 0.15f) {
      ++dmpd;
   }
   if (m_body->m_size < s1) {
      return 0;
   }
   else if (m_body->m_size < s3) {
      return std::max(0, dice::D1() - 5 - dmpd);
   }
   else if (m_body->m_size < sA) {
      return std::max(0, dice::D2() - 8 - 2 * dmpd);
   }
   else if (m_body->m_size < sG) {
      return std::max(0, dice::D2() - 6 - 2 * dmpd);
   }
   else if (m_body->m_atmosphere == 26) { // eHex = S
      return std::max(0, dice::D3() - 7 - 3 * dmpd);
   }
   else { // other gas giants
      return std::max(0, dice::D4() - 6 - 4 * dmpd);
   }
}

void WriteHMS(TCHAR* out, float time) {
   int hour = (int)std::floor(time);
   float rem = (time - hour) * 60.f;
   int min = (int)std::floor(rem);
   rem = (rem - min) * 60.f;
   int sec = (int)std::floor(rem);
   swprintf_s(out, 50, L"%d:%02d:%02d", hour, min, sec);
}

void Planet::BaseDay()
{
   int mult = 4;
   int roll = 5;
   if (m_body->m_size == sS || m_body->m_size == s0) {
      mult = 2;
   }
   m_siderial_day = 0;
   while (roll >= 5) {
      int result = (dice::D2() - 2) * mult + dice::D1() + (int)std::floor(m_body->m_orbit->PrimaryStar()->Age() * 0.5f);
      if (result > 40) {
         roll = dice::D1();
      }
      else {
         roll = 0;
      }
      m_siderial_day += result;
   }
   m_siderial_day += dice::DN0(3600) / 3600.f;

   // tilt
   int dd = dice::D2();
   switch (dd) {
      case 2:
      case 3:
      case 4:
         m_tilt = (dice::D1() - 1) * 0.02f;
         break;
      case 5:
         m_tilt = dice::D1() * 0.2f;
         break;
      case 6:
         m_tilt = dice::D1();
         break;
      case 7:
         m_tilt = 6.f + dice::D1();
         break;
      case 8:
      case 9:
         m_tilt = 5.f + dice::D1() * 5.f;
         break;
      case 10:
      case 11:
      case 12:
      {
         dd = dice::D1();
         switch (dd) {
            case 1:
            case 2:
               m_tilt = 10.f + dice::D1() * 10.f;
               break;
            case 3:
               m_tilt = 30.f + dice::D1() * 10.f;
               break;
            case 4:
               m_tilt = 90.f + dice::D1() * dice::D1();
               break;
            case 5:
               m_tilt = 180.f - dice::D1() * dice::D1();
               break;
            case 6:
               m_tilt = 120.f + dice::D1() * 10.f;
               break;
         }
      }
      break;
   }
   AdjustDay();
   float year;
   if (m_body->m_orbit->CenterType() == Orbit::Body) {
      const Body* center = m_body->m_orbit->PrimaryBody();
      year = center->m_orbit->PeriodHr();
   }
   else {
      year = m_body->m_orbit->PeriodHr();
   }
   m_days_year = (year / m_siderial_day) - 1.f;
   if (m_days_year > 0.01f) {
      m_solar_day = year / m_days_year;
   }
   else {
      m_solar_day = 0.f;
   }
   if (m_siderial_day > 8766.f) {
      swprintf_s(m_dayProfile, 50, L"%.2fy-%.2fy-%.1f", m_siderial_day/ 8766.f, m_solar_day / 8766.f, m_tilt);
   }
   else {
      TCHAR tmpS[50];
      WriteHMS(tmpS, m_siderial_day);
      TCHAR tmpO[50];
      WriteHMS(tmpO, m_solar_day);
      swprintf_s(m_dayProfile, 50, L"%s-%s-%.f", tmpS, tmpO, m_tilt);
   }
}

void Planet::Save(std::ofstream& output) const
{
   WriteData(output, m_siderial_day);
   WriteData(output, m_days_year);
   WriteData(output, m_solar_day);
   WriteData(output, m_tilt);
   WriteData(output, m_tidalLock);
#if 0
   Body* m_body;
   TCHAR m_dayProfile[50];
#endif
}

Planet::Planet(Body * body, std::ifstream& input)
{
   StarIO::ReadData(input, m_siderial_day);
   StarIO::ReadData(input, m_days_year);
   StarIO::ReadData(input, m_solar_day);
   StarIO::ReadData(input, m_tilt);
   StarIO::ReadData(input, m_tidalLock);
}

int Planet::GeneralLockDMs()
{
   // following apply to all planets
   int dm = 0;
   OrbitCenter* orbit = m_body->m_orbit;
   if (m_body->m_size < TSize::sR) {
      dm += (int)std::ceil( (int)(m_body->m_size)/3.f);
   }
   if (orbit->Eccentricity() > 0.1f) {
      dm -= (int)std::floor(orbit->Eccentricity() * 10.f);
   }
   float atilt = std::abs(m_tilt);
   if (atilt > 30.f) {
      dm -= 2;
      if (atilt > 60.f) {
         dm -= 4;
         if (atilt > 80.f) {
            dm -= 4;
         }
      }
   }
   if (m_body->m_pressure > 2.5f) {
      dm -= 2;
   }
   float age = m_body->m_ss->Primary()->Age();
   if (age < 1.f) {
      dm -= 2;
   }
   else if (age > 10.f) {
      dm += 4;
   }
   else if (age > 5.f) {
      dm += 2;
   }
   return dm;
}

int Planet::PlanetToSolarLockDMs()
{
   int dm = -4;
   OrbitCenter* orbit = m_body->m_orbit;
   if (orbit->OrbitNo() < 1.f) {
      dm += 4 + (int)std::floor((10 * (1 - orbit->OrbitNo())));
   }
   else if (orbit->OrbitNo() < 2.f) {
      dm += 4;
   }
   else if (orbit->OrbitNo() < 3.f) {
      dm += 1;
   }
   else {
      dm -= (int)std::floor(orbit->OrbitNo()) * 2;
   }

   float cmass = 0.f;
   if (orbit->CenterType() == Orbit::Star) {
      cmass = orbit->PrimaryStar()->Mass();
   }
   else if (orbit->CenterType() == Orbit::Center) {
      cmass = orbit->PrimaryOrbit()->Mass();
   }
   if (cmass < 0.5f) {
      dm -= 2;
   }
   else if (cmass < 1.f) {
      dm -= 1;
   }
   else if (cmass > 5.f) {
      dm += 2;
   }
   else if (cmass > 2.f) {
      dm += 1;
   }

   if (orbit->StarCount() > 1) {
      dm -= orbit->StarCount();
   }

   int lmc = LargeMoonSizeSum();
   if (lmc > 0) {
      dm -= lmc;
   }
   return dm;
}

int Planet::MoonToPlanetLockDMs()
{
   OrbitCenter* orbit = m_body->m_orbit;
   const Body* center = orbit->PrimaryBody();
   int dm = 6;
   float pd = orbit->RadiusPD();
   if (pd > 20.f) {
      dm -= (int)std::floor(pd / 20.f);
   }
   if (orbit->Period() < 0.f) {
      dm -= 2;
   }
   float mass = center->m_mass;
   if (mass > 1000.f) {
      dm += 8;
   }
   else if (mass > 100.f) {
      dm += 6;
   }
   else if (mass > 10.f) {
      dm += 4;
   }
   else if (mass > 1.f) {
      dm += 2;
   }
   return dm;
}

int Planet::PlanetToMoonLockDMs(const Body* moon)
{
   OrbitCenter* orbit = m_body->m_orbit;
   int dm = -10;
   if (moon->m_size != TSize::sR && moon->m_size != TSize::sS) {
      dm += (int)moon->m_size;
   }
   float radPD = moon->m_orbit->RadiusPD();
   if (radPD < 5.f) {
      dm += 5 + (int)std::ceil((5 - radPD) * 5);
   }
   else if (radPD < 10.f) {
      dm += 4;
   }
   else if (radPD < 20.f) {
      dm += 2;
   }
   else if (radPD < 40.f) {
      dm += 1;
   }
   else if (radPD > 60.f) {
      dm -= 6;
   }
   int smc = SignificantMoonCount();
   if (smc > 1) {
      dm -= 2 * (smc - 1);
   }
   return dm;
}

int Planet::LockRoll(int dm) {
   return std::max(2, std::min(12, dm + dice::D2()));
}

// Adjust day due to tidle lock effects
void Planet::AdjustDay()
{
   int roll;

   OrbitCenter* orbit = m_body->m_orbit;
   // lock to planet
   if (orbit->CenterType() == Orbit::CenterType::Body) {
      int dm = GeneralLockDMs() + MoonToPlanetLockDMs();
      roll = LockRoll(dm);
   }
   else { // lock to star(s) and/or moons
      int sDM = GeneralLockDMs() + PlanetToSolarLockDMs();
      int sRoll = LockRoll(sDM);
      int mDM = sDM-20;
      int mRoll = 2;
      OrbitCenter* mOrbit = nullptr;
      if (LockedMoons() && m_body->m_size<sG) {
         for (auto& o : m_body->m_orbits) {
            auto m = o->OrbitalBody();
            int mdm = GeneralLockDMs() + PlanetToMoonLockDMs(m);
            if (mdm > mDM) {
               mDM = mdm;
               mOrbit = m->m_orbit;
               mRoll = LockRoll(mDM);
            }
            else if (mdm == mDM) {
               int nRoll = LockRoll(mdm);
               if (nRoll > mRoll) {
                  mRoll = nRoll;
                  mOrbit = m->m_orbit;
               }
            }
         }
      }
      if (sDM > mDM) {
         roll = sRoll;
      }
      else if (mDM > sDM) {
         roll = mRoll;
      }
      else { // tied
         if (mRoll >= sRoll) {
            roll = mRoll;
            orbit = mOrbit;
         }
         else {
            roll = sRoll;
         }
      }
   }
   // Lock to Moon?

   if (roll == 12) {
      // check for lock break
      if (dice::D2() == 12) {
         roll = std::min(roll, (int)dice::D2());
      }
   }

   // Apply effect of roll - need roll and controlling orbit
   switch (roll) {
      case 2:
         break;
      case 3:
         m_siderial_day *= 1.5f;
         break;
      case 4:
         m_siderial_day *= 2.f;
         break;
      case 5:
         m_siderial_day *= 3.f;
         break;
      case 6:
         m_siderial_day *= 5.f;
         break;
      case 7:
         m_siderial_day += dice::D1() * 5 * 24;
         break;
      case 8:
         m_siderial_day += dice::D1() * 20 * 24;
         break;
      case 9:
         m_siderial_day += dice::D1() * 10 * 24;
         m_tilt = 180.f - m_tilt;
         break;
      case 10:
         m_siderial_day += dice::D1() * 50 * 24;
         m_tilt = 180.f - m_tilt;
         break;
      case 11: // 3:2 lock
         m_siderial_day = orbit->PeriodHr()/1.5f;
         m_tidalLock = 1;
         if (m_tilt > 3.f) {
            m_tilt = (dice::D2() - 2) * 0.1f;
         }
         break;
      case 12: // 1:1 lock
         m_siderial_day = orbit->PeriodHr();
         m_tidalLock = 1;
         if (m_tilt > 3.f) {
            m_tilt = (dice::D2() - 2) * 0.1f;
         }
         if (orbit->Eccentricity() > 0.1f) {
            float new_e = orbit->BaseEccentricity(-2);
            if (new_e < orbit->Eccentricity()) {
               orbit->Eccentricity(new_e);
            }
         }
         break;
   }
   if (m_siderial_day > orbit->PeriodHr() && m_tilt< 90.f) {
      m_siderial_day = orbit->PeriodHr();
      m_tidalLock = 1;
   }
}

int Planet::LargeMoonCount()
{
   int count = 0;
   for (auto& o : m_body->m_orbits) {
      auto b = o->OrbitalBody();
      if (TSize::s0 < b->m_size && b->m_size < sR) {
         ++count;
      }
   }
   return count;
}

int Planet::LargeMoonSizeSum()
{
   int count = 0;
   for (auto& o : m_body->m_orbits) {
      auto b = o->OrbitalBody();
      if (TSize::s0 < b->m_size && b->m_size < sR) {
         count += (int)b->m_size;
      }
   }
   return count;
}

int Planet::SignificantMoonCount()
{
   int count = 0;
   for (auto& o : m_body->m_orbits) {
      auto b = o->OrbitalBody();
      if (TSize::s0 < b->m_size && b->m_size < sR || b->m_size == sS) {
         ++count;
      }
   }
   return count;
}

bool Planet::LockedMoons()
{
   bool locked = false;
   for (auto& o : m_body->m_orbits) {
      const Planet* moon = dynamic_cast<const Planet*>(o->OrbitalBody());
      if (moon != nullptr) {
         if (moon->m_tidalLock > 0) {
            locked = true;
         }
      }
   }
   return locked;
}

