#include "StarMapWindow.h"
#include "SolarSystem.h"
#include "OrbitCenter.h"
#include "Body.h"
#include "Hex.h"
#include "Belt.h"
#include "Star.h"
#include "GasGiant.h"
#include "Terrestrial.h"
#include "Dice.h"

static std::vector<const TCHAR*> des_name = { L"A", L"B", L"C", L"D" };
static std::vector<const TCHAR*> planet_des = { L"I", L"II", L"III", L"IV", L"V", L"VI", L"VII", L"VIII", L"IX", L"X", L"XI", L"XII", L"XIII", L"XIV", L"XV", L"XVI", L"XVII", L"XVIII", L"XIX", L"XX" };

static int num_gas_giant[] = { 1, 1, 1, 2, 2, 3, 3, 4, 4, 4, 5, 6 };
static int num_belts[] = { 1, 1, 1, 1, 1, 2, 2, 2, 2, 2, 3 };

SolarSystem::SolarSystem(Hex* hex)
   : m_hex(hex)
{
   unsigned short dd;
   int second = 0;
   Star* primary = new Star(m_hex->Name(), this, 0);
   OrbitCenter* primaryOrbit = new OrbitCenter(des_name[0], primary);
   Star* star = nullptr;
   m_stars.push_back(primaryOrbit);
   primaryOrbit = CheckCompanion(primaryOrbit);
   sStruct[0] = primaryOrbit;
   m_maxorb = 1;
   if (sStruct[0]->CenterType() != Orbit::CenterType::Empty) {
      m_stars.push_back(primaryOrbit);
   }
   // Do we have secondary stars
   int sdm = primary->SecondaryModifier();
   // Close
   dd = std::min(12, std::max(0, dice::D2() + sdm));
   if (dd >= 10) {
      int orb = dice::D1() - 1;
      float forb = (float)orb;
      if (orb == 0) {
         forb = 0.5;
      }
      forb += (dice::D10_1() - 1) * 0.1f;
      float dist = OrbitCenter::ToAU(forb);
      if (dist > primary->Radius() * solradToAU) {
         ++second;
         primaryOrbit = AddSecondaryStar(primaryOrbit, second, forb);
         ++m_maxorb;
      }
   }

   // Near
   dd = std::min(12, std::max(0, dice::D2() + sdm));
   if (dd >= 10) {
      ++second;
      float forb = dice::D1() + 5 + (dice::D10_1() - 1) * 0.1f;
      primaryOrbit = AddSecondaryStar(primaryOrbit, second, forb);
      ++m_maxorb;
   }

   // Far
   dd = std::min(12, std::max(0, dice::D2() + sdm));
   if (dd >= 10) {
      ++second;
      float forb = dice::D1() + 11 + (dice::D10_1() - 1) * 0.1f;
      primaryOrbit = AddSecondaryStar(primaryOrbit, second, forb);
      ++m_maxorb;
   }
   //
   // Generate planets
   //
   // Gas Giants
   int giant_count = 0;
   if (dice::D1() >= 2) {
      sdm = 0;
      if (primary->Class() == SClass::V && m_stars.size() == 1) {
         sdm += 1;
      }
      if (primary->Class() == SClass::BD) {
         sdm -= 2;
      }
      if (primary->Class() >= SClass::D) {
         sdm -= 2;
      }
      for (auto s = m_stars.cbegin(); s != m_stars.end(); ++s) {
         if ((*s)->OrbitalStar()->Class() >= SClass::D) {
            sdm -= 1;
         }
      }
      if (m_stars.size() >= 4) {
         sdm -= 1;
      }
      dd = std::min(11, std::max(0, dice::D2() - 2 + sdm));
      giant_count = num_gas_giant[dd];
   }
   // Planetoid Belts
   int belt_count = 0;
   if (dice::D2() + (primary->Class() == SClass::Prim ? 4 : 0) >= 8) {
      sdm = 0;
      if (giant_count > 0) {
         sdm += 1;
      }
      if (primary->Class() == SClass::Proto) {
         sdm += 3;
      }
      if (primary->Class() == SClass::Prim) {
         sdm += 2;
      }
      if (primary->Class() >= SClass::D) {
         sdm += 1;
      }
      for (auto s = m_stars.cbegin(); s != m_stars.end(); ++s) {
         if ((*s)->OrbitalStar()->Class() >= SClass::D) {
            sdm += 1;
         }
      }
      if (m_stars.size() >= 2) {
         sdm += 1;
      }

      dd = std::min(10, std::max(0, dice::D2() - 2 + sdm));
      belt_count = num_belts[dd];
   }
   // Big Rocks - Terrestrial Planets
   int rock_count = dice::D2() - 2;
   for (auto s = m_stars.cbegin(); s != m_stars.end(); ++s) {
      if ((*s)->OrbitalStar()->Class() >= SClass::D) {
         rock_count -= 1;
      }
   }
   if (rock_count < 3) {
      rock_count = dice::D3_1() + 2;
   }
   else if (rock_count >= 3) {
      rock_count += dice::D3_1() - 1;
   }
   int world_count = giant_count + belt_count + rock_count;

   int sbo_dm = 0;  // System Baseline Orbit DM
   sbo_dm = BaselineNumberDMs(sStruct[0], world_count, (int)m_stars.size());
   int sbon = dice::D2() + sbo_dm;  // System baseline Orbit Number
   int empty_count = std::max(0, dice::D2() - 9);
   int anom_count = std::max(0, dice::D2() - 9);

   if (anom_count + rock_count > 12) {
      int delta = anom_count + rock_count - 12;
      rock_count -= delta;
      belt_count += delta;
   }

   std::vector<int> orbitlist;
   std::vector<OrbitCenter*> orbits;
   if (m_stars.size() == 1) { // Single Star
      float mao = primaryOrbit->MAO();
      float hzco = primaryOrbit->HZCO();

      float sbo = primaryOrbit->BaselineOrbitNumber(world_count, sbon);   // System Baseline Orbit
      float spread = (sbo - mao) / std::max(1, sbon);
      float altspread = primaryOrbit->MORange() / (world_count + empty_count + 1);
      spread = std::min(spread, altspread);
      primaryOrbit->Spread(spread);
      for (int i = 0; i < world_count + empty_count; ++i) {
         orbits.push_back(new OrbitCenter(primaryOrbit->Name(), primaryOrbit, mao + spread * (i + 1.f + (dice::D2() - 7) / 10.f)));
      }
      while (empty_count > 0) {
         dd = dice::DN0(world_count + empty_count);
         orbits.erase(orbits.begin() + dd);
         --empty_count;
      }
      for (int i = 0; i < world_count; ++i) {
         orbitlist.push_back(i);
      }
      for (int i = 0; i < anom_count; ++i) {
         orbitlist.push_back(i + world_count);
         float rad = dice::D2() - 2 + dice::D10_1() * 0.1f;
         while (rad < mao) {
            rad += dice::D1();
         }
         dd = dice::D2();
         switch (dd) {
            case 2:
            case 3:
            case 4:
            case 5:
            case 6:
            case 7:
               orbits.push_back(new OrbitCenter(primaryOrbit->Name(), primaryOrbit, rad, OrbitType::Random));
               break;
            case 8:
               orbits.push_back(new OrbitCenter(primaryOrbit->Name(), primaryOrbit, rad, OrbitType::Eccentric));
               break;
            case 9:
               orbits.push_back(new OrbitCenter(primaryOrbit->Name(), primaryOrbit, rad, OrbitType::Inclined));
               break;
            case 10:
            case 11:
               orbits.push_back(new OrbitCenter(primaryOrbit->Name(), primaryOrbit, rad, OrbitType::Retrograde));
               break;
            case 12:
            {
               OrbitCenter* orbit = orbits.at(dice::DN0(world_count));
               if (dice::D1() > 3) {
                  orbits.push_back(new OrbitCenter(primaryOrbit->Name(), primaryOrbit, orbit->OrbitNo(), OrbitType::TrojanLead));
               }
               else {
                  orbits.push_back(new OrbitCenter(primaryOrbit->Name(), primaryOrbit, orbit->OrbitNo(), OrbitType::TrojanTrail));
               }
            }
            break;
         }
      }
   }
   else {  // multiple stars
           // compute total available orbit numbers
           // pull out orbits until none left
      int orb = 0;
      float orbSum = 0.f;
      float primSum = 0.f;
      OrbitCenter* current;
      while (orb < m_maxorb) {
         current = sStruct[orb];
         float delta = current->MORange();
         if (delta > 0.f) {
            primSum += delta;
         }
         if (current->OtherType() == BTCenter) {
            delta = current->OtherOrbit()->MORange();
            if (delta > 0) {
               orbSum += delta;
               if (current->OtherOrbit()->OtherType() == BTEmpty) {
                  orbSum += 1.f;
               }
            }
            orbSum = std::floor(orbSum);
         }
         ++orb;
      }
      primSum = std::floor(primSum);
      orbSum += primSum;

      int totPlaces = world_count + empty_count;
      int remPlaces = totPlaces;
      if (orbSum) {
         // start with primary
         int primOrbits = (int)std::ceil((totPlaces * primSum) / (orbSum));
         remPlaces -= primOrbits;
         sbo_dm = BaselineNumberDMs(sStruct[0], primOrbits, (int)m_stars.size());
         sbon = dice::D2() + sbo_dm;    // System baseline Orbit Number
         float sbo = sStruct[0]->BaselineOrbitNumber(world_count, sbon);    // System Baseline Orbit
         orb = 0;
         float spread = (sbo - sStruct[0]->MAO()) / std::max(1, sbon);
         float altspread = primSum / (primOrbits + m_maxorb);
         spread = std::min(spread, altspread);
         float offset = 0.f;
         for (int i = 0; i < primOrbits; ++i) {
            float step = spread * (i + 1.f + (dice::D2() - 7) / 10.f) - offset;
            current = sStruct[orb];
            current->Spread(spread);
            while (step > std::max(0.f, current->MORange())) {
               offset += std::max(0.f, current->MORange());
               step -= std::max(0.f, current->MORange());
               ++orb;
               current = sStruct[orb];
            }
            float mao = current->MAO();
            orbits.push_back(new OrbitCenter(current->Name(), current, mao + step));
         }
         //
         // Other stars
         orb = 1;
         while (orb < m_maxorb) {
            current = sStruct[orb];
            primSum = 0.;
            if (current->OtherType() == BTCenter) {
               current = current->OtherOrbit();
               float delta = current->MORange();
               if (delta > 0) {
                  primSum += delta;
                  if (current->OtherType() == BTEmpty) {
                     primSum += 1.f;
                  }
               }
               primSum = std::floor(primSum);
            }
            primOrbits = (int)std::floor((totPlaces * primSum) / (orbSum));
            remPlaces -= primOrbits;
            if (orb >= 3 || sStruct[orb + 1] == nullptr) {
               primOrbits += remPlaces;
            }
            float mao = current->MAO();
            float hzco = current->HZCO();

            float sbo = current->BaselineOrbitNumber(primOrbits, sbon);     // System Baseline Orbit
            spread = std::min((sbo - mao) / std::max(1, sbon), current->MORange() / (primOrbits + 1.f));
            current->Spread(spread);
            for (int i = 0; i < primOrbits; ++i) {
               float dist = std::min(mao + spread * (i + 1.f + (dice::D2() - 7) / 10.f), current->MXO());
               orbits.push_back(new OrbitCenter(current->Name(), current, dist));
            }
            ++orb;
         }
         // Remove empty orbits
         while (empty_count > 0) {
            dd = dice::DN0(world_count + empty_count);
            orbits.erase(orbits.begin() + dd);
            --empty_count;
         }
         for (int i = 0; i < world_count; ++i) {
            orbitlist.push_back(i);
         }
         for (int i = 0; i < anom_count; ++i) {
            orbitlist.push_back(i + world_count);
            // pick a star
            orb = dice::DN0(m_maxorb);
            current = sStruct[orb];
            if (orb > 0) {
               current = current->OtherOrbit();
            }

            float rad = dice::D2() - 2.f + dice::D10_1() * 0.1f;
            while (rad < current->MAO()) {
               rad += dice::D1();
            }

            if (orb == 0) {
               while (orb < m_maxorb - 1 && sStruct[orb + 1]->OrbitNo() < rad) {
                  ++orb;
               }
               current = sStruct[orb];
            }
            else {
               if (rad > current->MXO()) {
                  rad = current->MAO() + 0.01f * current->MORange() * dice::D100_1();
               }
            }

            dd = dice::D2();
            switch (dd) {
               case 2:
               case 3:
               case 4:
               case 5:
               case 6:
               case 7:
                  orbits.push_back(new OrbitCenter(current->Name(), current, rad, OrbitType::Random));
                  break;
               case 8:
                  orbits.push_back(new OrbitCenter(current->Name(), current, rad, OrbitType::Eccentric));
                  break;
               case 9:
                  orbits.push_back(new OrbitCenter(current->Name(), current, rad, OrbitType::Inclined));
                  break;
               case 10:
               case 11:
                  orbits.push_back(new OrbitCenter(current->Name(), current, rad, OrbitType::Retrograde));
                  break;
               case 12:
               {
                  OrbitCenter* orbit = orbits.at(dice::DN0(world_count));
                  if (dice::D1() > 3) {
                     orbits.push_back(new OrbitCenter(orbit->Name(), current, orbit->OrbitNo(), OrbitType::TrojanLead));
                  }
                  else {
                     orbits.push_back(new OrbitCenter(orbit->Name(), current, orbit->OrbitNo(), OrbitType::TrojanTrail));
                  }
               }
               break;
            }
         }
      }
   }
   while (orbitlist.size() > orbits.size()) {
      dd = dice::DN0((int)orbitlist.size());
      orbitlist.erase(orbitlist.begin() + dd);
      dd = dice::DN0((int)orbitlist.size() + 1);
      if (dd < giant_count) {
         --giant_count;
      }
      else if (giant_count + belt_count) {
         --belt_count;
      }
      else {
         --rock_count;
      }
   }
   if (orbitlist.size() == orbits.size() && orbitlist.size() > 0) {
      // Gas Giants
      m_numGG = giant_count;
      m_numBelt = belt_count;
      m_numRock = rock_count;
      world_count += anom_count - giant_count;
      while (giant_count > 0) {
         dd = dice::DN0(world_count + giant_count);
         int index = orbitlist.at(dd);
         orbitlist.erase(orbitlist.begin() + dd);
         orbits[index]->OtherType(BodyType::BTGas);
         --giant_count;
      }
      world_count -= belt_count;
      while (belt_count > 0) {
         dd = dice::DN0(world_count + belt_count);
         int index = orbitlist.at(dd);
         orbitlist.erase(orbitlist.begin() + dd);
         orbits[index]->OtherType(BodyType::BTBelt);
         --belt_count;
      }

      while (rock_count > 0) {
         dd = dice::DN0(rock_count);
         int index = orbitlist.at(dd);
         orbitlist.erase(orbitlist.begin() + dd);
         orbits[index]->OtherType(BodyType::BTRock);
         --rock_count;
      }
   }
   int planet_no = 0;
   int belt_no = 0;
   Star* oldP = nullptr;
   TCHAR temp[100];
   for (auto p = orbits.begin(); p != orbits.end(); ++p) {
      OrbitCenter* orbit = *p;
      if (orbit->PrimaryStar() != oldP) {
         belt_no = 0;
         planet_no = 0;
         oldP = orbit->PrimaryStar();
      }
      Body* body = nullptr;
      switch (orbit->OtherType()) {
         case BodyType::BTBelt:
         {
            swprintf_s(temp, 100, L"%sP%s", orbit->PrimaryStar()->Designation(), planet_des[belt_no++]);
            body = new Belt(m_hex->Name(), this, temp, orbit);
            break;
         }
         case BodyType::BTGas:
         {
            swprintf_s(temp, 100, L"%s%s", orbit->PrimaryStar()->Designation(), planet_des[planet_no++]);
            body = new GasGiant(m_hex->Name(), this, temp, orbit);
            break;
         }
         case BodyType::BTRock:
         {
            swprintf_s(temp, 100, L"%s%s", orbit->PrimaryStar()->Designation(), planet_des[planet_no++]);
            body = new Terrestrial(m_hex->Name(), this, temp, orbit);
            break;
         }
      }
      if (body != nullptr) {
         orbit->PrimaryStar()->AddOrbit(orbit);
         orbit->PlaceBody(body, orbit->OtherType());
      }
   }

   ComputeResources();
}

SolarSystem::~SolarSystem()
{
   delete sStruct[m_maxorb - 1];
}

void SolarSystem::ComputeResources()
{
   float resource =0.f;
   for (int i = 0; i < Stars(); ++i) {
      resource += GetStar(i)->ResourceValue();
   }
   m_resource = (int)std::round(log(resource+4.f) / log(2.f));

   resource = 0.f;
   for (int i = 0; i < Stars(); ++i) {
      resource += GetStar(i)->HabitabilityValue();
   }
   m_habitability = (int)std::round(log(resource+1.f) / log(2.f));

   resource = 0.f;
   for (int i = 0; i < Stars(); ++i) {
      resource += GetStar(i)->BiologicalValue();
   }
   m_biovalue = (int)std::round(log(resource+1.f) / log(2.f));

   for (int i = 0; i < Stars(); ++i) {
      GetStar(i)->FindImportant(valuedBodies);
   }
   Body* b = this->BestBody();
   if (std::find(valuedBodies.begin(), valuedBodies.end(), b) == valuedBodies.end()) {
      valuedBodies.push_back(b);
   }
   StarMapWindow& smw = StarMapWindow::GetInstance();
   if (smw.PopulateAll()) {
      b->AddCiv(CivInit::Normal);
   }
}

OrbitCenter* SolarSystem::CheckCompanion(OrbitCenter* center)
{
   OrbitCenter* compOrbit = center;
   Star* comp = nullptr;
   if (center->CenterType() == Orbit::CenterType::Empty) {
      Star* star = center->PrimaryStar();
      int sdm = star->SecondaryModifier();
      TCHAR desn[8];
      if (static_cast<int>(star->Class()) > 3) {
         int dd = std::min(12, std::max(0, dice::D2() + sdm));
         if (dd >= 10) {
            float forb = (dice::D1() * 0.1f + (dice::D2() - 7) * 0.01f) * 0.4f;
            float dist = OrbitCenter::ToAU(forb);
            if (dist > star->Radius() * solradToAU) {
               compOrbit = new OrbitCenter(star->Designation(), center, forb);
               swprintf(desn, 8, L"%sb", star->Designation());
               comp = new Star(m_hex->Name(), this, desn, NPType::Companion, compOrbit);
               compOrbit->PlaceStar(comp);
               swprintf(desn, 8, L"%sa", star->Designation());
               star->Designation(desn);
            }
         }
      }
   }
   return compOrbit;
}

OrbitCenter* SolarSystem::AddSecondaryStar(OrbitCenter* primaryOrbit, int second, float dist)
{
   TCHAR denm[10];
   swprintf_s(denm, 10, L"%s%s", primaryOrbit->Name(), des_name[second]);
   OrbitCenter* porb = new OrbitCenter(denm, primaryOrbit, dist);

   Star* star = new Star(m_hex->Name(), this, des_name[second], NPType::Secondary, porb);
   m_stars.push_back(porb);
   OrbitCenter* orb = new OrbitCenter(des_name[second], star);
   orb = CheckCompanion(orb);
   if (orb->CenterType() != Orbit::CenterType::Empty) {
      m_stars.push_back(orb);
   }
   porb->PlaceCenter(orb);
   sStruct[second] = porb;
   return porb;
}

Body* SolarSystem::BestBody() const
{
   Body* bestBody = GetStar(0)->BestBody();
   for (int i = 1; i < Stars(); ++i) {
      Body* other = GetStar(i)->BestBody();
      if (bestBody->Value() < other->Value()) {
         bestBody = other;
      }
   }
   return bestBody;
}

int SolarSystem::NumSophont() const
{
   int count = 0;
   for (auto& b : valuedBodies) {
      if (b->Sophont()) {
         ++count;
      }
   }
   return count;
}

void SolarSystem::Save(std::ofstream& output) const
{
   WriteData(output, m_maxorb);
   sStruct[m_maxorb-1]->Save(output);
#if 0
   std::vector<const Body*> valuedBodies;
   std::array<std::vector<SolarSystem*>, 6> jumpList;
   std::array<std::vector<SolarSystem*>, 6> connectList;
   Hex* m_hex;
   // up to 4 levels of star - primary, close, near, far
   // plus possible companion for each
   std::array<OrbitCenter*, 4> sStruct;
   std::vector<OrbitCenter*> m_stars;
   unsigned short m_numGG;
   unsigned short m_numBelt;
   unsigned short m_numRock;
   unsigned short m_resource = 0;
   unsigned short m_habitability = 0;
   unsigned short m_biovalue = 0;
#endif
}

SolarSystem::SolarSystem(Hex* hex, std::ifstream& input)
   : m_hex(hex)
{
   StarIO::ReadData(input, m_maxorb);
   for (unsigned char orb = 0; orb < 4; ++orb) {
      sStruct[orb] = nullptr;
   }
   OrbitCenter* topStar = new OrbitCenter(this, nullptr, input);
   // fill m_stars
   // Fill sStruct
   m_stars.clear();
   WalkTree(topStar, m_maxorb);

   // Count body types
   for (auto& o : m_stars) {
      if (o->CenterType() == Orbit::Empty) {
         Star* s = o->PrimaryStar();
         for (int bi = 0; bi<s->Satellites(); ++bi) {
            const Body* b = s->Satellite(bi);
            switch (b->BType()) {
               case BTBelt:
                  ++m_numBelt;
                  break;
               case BTGas:
                  ++m_numGG;
                  break;
               case BTRock:
                  ++m_numRock;
                  break;
            }
         }
      }
   }
   // compute resource values
   ComputeResources();
}

void SolarSystem::WalkTree(OrbitCenter* topOrbit, int spot) {
   bool tail = false;
   if (spot > 0) {
      --spot;
      sStruct[spot] = topOrbit;
   }
   switch (topOrbit->CenterType()) {
      case Orbit::CenterType::Body:
         // Error
         break;
      case Orbit::CenterType::Center:
         WalkTree(topOrbit->PrimaryOrbit(), spot);
         break;
      case Orbit::CenterType::Empty:
         // Botom of list
         tail = true;
         break;
      case Orbit::CenterType::Star:
         // Error
         break;
   }
   switch (topOrbit->OtherType()) {
      case BodyType::BTBelt:
      case BodyType::BTGas:
      case BodyType::BTRock:
      case BodyType::BTEmpty:
         // Error
         break;
      case BodyType::BTCenter:
         WalkTree(topOrbit->OtherOrbit(), -abs(spot));
         break;
      case BodyType::BTStar:
         if (tail && abs(spot)>0) {
            topOrbit->PrimaryStar()->setOrbitCenter(sStruct[abs(spot)]);
            m_stars.push_back(sStruct[abs(spot)]);
         }
         else {
            m_stars.push_back(topOrbit);
         }
         break;
   }
}

int SolarSystem::BaselineNumberDMs(OrbitCenter* primaryOrbit, int world_count, int numsec)
{
   int sbo_dm = 0;
   if (primaryOrbit->OtherType() != BodyType::BTStar) { // primary has companion
      sbo_dm -= 1; // book says 2, but a second one will be added later for star count.
   }
   switch (primaryOrbit->PrimaryStar()->Class()) {
      case SClass::Ia:
      case SClass::Ib:
      case SClass::II:
         sbo_dm += 3;
         break;
      case SClass::III:
         sbo_dm += 2;
         break;
      case SClass::IV:
         sbo_dm += 1;
         break;
      case SClass::VI:
         sbo_dm -= 1;
         break;
      case SClass::D:
      case SClass::PSR:
      case SClass::BH:
      case SClass::NS:
         sbo_dm -= 2;
         break;
      default:
         break;
   }
   if (world_count < 6) {
      sbo_dm -= 4;
   }
   else if (world_count < 9) {
      sbo_dm -= 3;
   }
   else if (world_count < 12) {
      sbo_dm -= 2;
   }
   else if (world_count < 15) {
      sbo_dm -= 1;
   }
   else if (world_count < 17) {
      sbo_dm += 0;
   }
   else if (world_count < 20) {
      sbo_dm += 1;
   }
   else {
      sbo_dm += 2;
   }
   sbo_dm -= (numsec - 1);
   return sbo_dm;
}

