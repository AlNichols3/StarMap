#include "Body.h"
#include "Civilization.h"
#include "Terrestrial.h"
#include "Dice.h"

static const StarPort::StarPort starport_table[] = { StarPort::X, StarPort::E, StarPort::E, StarPort::D, StarPort::D, StarPort::C, StarPort::C, StarPort::B, StarPort::B, StarPort::A };
static const StarPort::StarPort spaceport_table[] = { StarPort::Y, StarPort::Y, StarPort::H, StarPort::G, StarPort::G, StarPort::F, StarPort::B, StarPort::A };
static const char centralisation_table[] = { 12, 15, 15, 15, 28 };
static const char authority_table[] = { 20, 14, 18, 11, 20, 11, 14, 18, 14 };//{L,E,J,B,L,B,E,J,E}
static const char structure_table[] = { 13, 26, 21, 21, 25, 25, 21, 26, 21, 26 };//{ D,S,M,M,R,R,M,S,M,S }
static const char faction_stren_table[] = { 0, 0, 15, 15, 21, 21, 22, 22, 26, 26, 23 }; // {0,0,F,F,M,M,N,N,S,S,P}
static std::vector < std::wstring > roman_number = { L"O", L"I", L"II", L"III", L"IV", L"V", L"VI", L"VII", L"VIII", L"IX", L"X", L"XI", L"XII", L"XIII", L"XIV", L"XV", L"XVI", L"XVII", L"XVIII", L"XIX", L"XX", L"XX+" };
static std::vector <std::wstring> law_system = { L"I", L"A", L"T" };
static std::vector <std::wstring> law_uniformity = { L"P", L"T", L"U" };
static std::vector<char> wtnA = { 3, 2, 2, 1, 1, 0, 0, 0 };
static std::vector<char> wtnB = { 2, 2, 1, 1, 0, 0, -1, -2 };
static std::vector<char> wtnC = { 2, 1, 1, 0, 0, -1, -2, -3 };
static std::vector<char> wtnD = { 1, 1, 0, 0, -1, -2, -3, -4 };
static std::vector<char> wtnE = { 1, 0, 0, -1, -2, -3, -4, -5 };
static std::vector<char> wtnX = { 0, 0, -5, -6, -7, -8, -9, -10 };

#define TLM(a) (a<5 ? a-5 : (a>9 ? a-9 : 0))


Civilization::Civilization(CivInit init, Body* body)
   : m_body(body)
{
   switch (init) {
      case Normal:
      default:
         m_pop = BasePopulation();
         m_gov = BaseGovernment();
         m_law = BaseLaw();
         m_port = BaseStarPort();
         m_tech = BaseTechLevel(0);
         break;
      case Sophont:
         m_pop = NativePopulation();
         m_gov = BaseGovernment();
         m_law = BaseLaw();
         m_port = BaseSpacePort(nullptr);
         m_tech = SophontTechLevel(-2);
         break;
      case Colony:
         {
            SolarSystem* ss = m_body->GetSS();
            const Body* parent = ss->BestBody();
            m_pop = ColonyPopulation(parent);
            m_gov = ColonyGovernment(parent);
            m_law = BaseLaw();
            m_port = BaseSpacePort(parent);
            m_tech = parent->TechNo();
         }
         break;
   }
}

Civilization::Civilization(Body* body, std::ifstream& input)
   : m_body(body)
{
   StarIO::ReadData(input, m_pop);
   StarIO::ReadData(input, m_pop_digits);
   StarIO::ReadData(input, m_pcr);
   StarIO::ReadData(input, m_urban);
   StarIO::ReadData(input, m_n_city);
   StarIO::ReadData(input, m_urb_pop);
   StarIO::ReadData(input, m_tmcp);
   float cityPop;
   for (int c = 0; c < m_n_city; ++c) {
      StarIO::ReadData(input, cityPop);
      m_city_pop.push_back(cityPop);
   }

   StarIO::ReadData(input, m_gov);
   unsigned char nGov;
   StarIO::ReadData(input, nGov);
   m_nations.clear();
   m_nations.reserve(nGov);
   for (int g = 0; g < nGov; ++g) {
      m_nations.push_back(new Nation(this, input));
   }

   StarIO::ReadData(input, m_law);
   StarIO::ReadData(input, m_tech);
   StarIO::ReadData(input, m_port);
}

void Civilization::Save(std::ofstream& output) const
{
   WriteData(output, m_pop);
   WriteData(output, m_pop_digits);
   WriteData(output, m_pcr);
   WriteData(output, m_urban);
   WriteData(output, m_n_city);
   WriteData(output, m_urb_pop);
   WriteData(output, m_tmcp);
   for (auto& c : m_city_pop) {
      WriteData(output, c);
   }

   WriteData(output, m_gov);
   unsigned char nGov = (unsigned char)m_nations.size();
   WriteData(output, nGov);
   for (auto& g : m_nations) {
      g->Save(output);
   }

   WriteData(output, m_law);
   WriteData(output, m_tech);
   WriteData(output, m_port);
}

void Civilization::GovernmentDetail()
{
   if (m_gov != 7) {
      m_nations.push_back(new Nation(this, m_gov, m_law, m_tech, 0));    // G
   }
   else {
      int numNations = dice::D3_1()+1;
      unsigned char fac_no = 1;
      while (numNations > 0) {
         int dm = dice::D2() - 2;
         char gov = dice::D2() - 7 + m_pop;
         if (gov == 7) {
            numNations += dice::D3_1() + 1;
         }
         else {
            char law = std::min(15, std::max(0, gov + dice::D2()-7));
            char tech;
            if (fac_no == 1) {
               law = m_law;
               tech = m_tech;
            }
            else {
               dm = dice::D2();
               tech = m_tech + TLM(dm)-2;
               if (gov == 5) {
                  tech += 2;
               }
               else if (gov == 0 || gov == 6 || gov == 13 || gov == 14) {
                  tech -= 2;
               }
            }
            tech = std::max(std::min(m_tech, tech), m_tech_low);
            m_nations.push_back(new Nation(this, gov, law, tech, fac_no++));
         }
         --numNations;
      }

      for (auto& n1 : m_nations) {
         for (auto& n2 : m_nations) {
            if (n1->m_nation_num < n2->m_nation_num) {
               int rel = dice::D1()+1;
               if (n1->m_gov == n2->m_gov) {
                  rel -= 1;
               }
               char deldiverse = std::abs(n1->m_culture->m_diversity - n2->m_culture->m_diversity);
               if (deldiverse < 3) {
                  rel -= 1;
               }
               else if (deldiverse > 6) {
                  rel += 1;
               }
               char delxeno = std::abs(n1->m_culture->m_xenophilia - n2->m_culture->m_xenophilia);
               if (delxeno < 3) {
                  rel -= 1;
               }
               else if (delxeno > 6) {
                  rel += 1;
               }
               char delprog = std::abs(n1->m_culture->m_progressiveness - n2->m_culture->m_progressiveness);
               if (delprog < 3) {
                  rel -= 1;
               }
               else if (delprog > 6) {
                  rel += 1;
               }
               char delexp = std::abs(n1->m_culture->m_expansionism + n2->m_culture->m_expansionism - 4);
               if (delexp < 4) {
                  rel += 1;
               }
               else if (delexp > 8) {
                  rel -= 1;
               }
               char delmil = std::abs(n1->m_culture->m_militancy + n2->m_culture->m_militancy - 4);
               if (delmil < 4) {
                  rel += 1;
               }
               else if (delmil > 8) {
                  rel -= 1;
               }
               rel = std::max(0, std::min(9, rel));
               n1->m_relationships[n2->m_nation_num] = rel;
               n2->m_relationships[n1->m_nation_num] = rel;
            }
         }
      }
   }
}

void Civilization::GenPopulationProfile(TCHAR* buffer, int len) const
{
   swprintf(buffer, len, L"%s-%2.1f-%d-%d-%d", Body::eHex[m_pop], m_pop_digits*0.1f, m_pcr, m_urban, m_n_city);
}

void Civilization::GenPortProfile(TCHAR* buffer, int len) const
{
   char mod = m_nations[0]->m_economy->m_importance;
   char WTN = m_nations[0]->m_economy->m_WTN;
   if (WTN >= 10) {
      mod += 1;
   }
   else if (WTN <= 4) {
      mod -= 1;
   }
   swprintf(buffer, len, L"%s-H%s:D%s:%+d", Body::eHex[m_port], (m_highport ? L"Y" : L"N"), (m_downport ? L"Y" : L"N"), mod);
}

/// <summary>
/// Create the base population number
/// </summary>
/// <returns>0-10</returns>
char  Civilization::BasePopulation()
{
   return dice::D2()-2;
}

/// <summary>
/// Creates the base native population number
/// </summary>
/// <returns>0-10</returns>
char  Civilization::NativePopulation()
{
   return std::max((int)dice::D2()-2, 6);
}

char  Civilization::ColonyPopulation(const Body* parent)
{
   return std::max(0, parent->PopulationNo() - dice::D1());
}

char  Civilization::BaseGovernment()
{
   return std::min(15, std::max(0, dice::D2() - 7 + m_pop));
}

char  Civilization::ColonyGovernment(const Body *parent)
{
   int dm = dice::D1()-1;
   if (parent->GovernmentNo() == 0) {
      dm -= 2;
   }
   else if (parent->GovernmentNo() == 6) {
      dm += parent->PopulationNo();
   }
   dm = std::min(4, std::max(0, dm));
   if (dm == 4) {
      dm = 6;
   }
   return dm;
}

char  Civilization::BaseLaw()
{
   int dm = dice::D2() - 7 + m_gov;
   return std::max(0, dm);
}

char  Civilization::BaseStarPort()
{
   int dm = dice::D2() - 2;
   if (m_pop >= 10) {
      dm += 2;
   }
   else if (m_pop >= 8) {
      dm += 1;
   }
   else if (m_pop <= 2) {
      dm -= 2;
   }
   else if (m_pop <= 4) {
      dm -= 1;
   }
   dm = std::max(0, std::min(9, dm));
   return starport_table[dm];
}

char  Civilization::BaseSpacePort(const Body* parent)
{
   int dm = dice::D1() - 1;
   if (m_pop >= 6) {
      dm += 2;
   }
   else if (m_pop == 0) {
      dm -= 3;
   }
   else if (m_pop == 1) {
      dm -= 1;
   }
   dm = std::max(0, std::min(7, dm));
   char port = starport_table[dm];
   if (parent != nullptr && port < parent->StarPortNo()) {
      port = parent->StarPortNo();
   }
   return port;
}

char  Civilization::BaseTechLevel(int techOffset)
{
   using namespace StarPort;
   int dm = dice::D1()+techOffset;
   switch (m_port) {
      case A:
         dm += 6;
         break;
      case B:
         dm += 4;
         break;
      case C:
         dm += 2;
         break;
      case F:
         dm += 1;
         break;
      case X:
         dm -= 4;
         break;
      case Y:
      default:
         break;
   }
   if (m_body->SizeNo() <= 1) {
      dm += 2;
   }
   else if (m_body->SizeNo() <= 4) {
      dm += 1;
   }
   if (m_body->AtmosphereNo() <= 3 || m_body->AtmosphereNo() >= 10) {
      dm += 1;
   }
   if (m_body->HydroNo() == 0 || m_body->HydroNo() == 9) {
      dm += 1;
   }
   else if (m_body->HydroNo() == 10) {
      dm += 2;
   }
   if (m_pop > 0 && m_pop <= 5) {
      dm += 1;
   }
   else if (m_pop == 8) {
      dm += 1;
   }
   else if (m_pop == 9) {
      dm += 2;
   }
   else if (m_pop >= 10) {
      dm += 4;
   }
   switch (m_gov) {
      case 0:
      case 5:
         dm += 1;
         break;
      case 7:
         dm += 2;
         break;
      case 13:
      case 14:
         dm -= 2;
         break;
      default:
         break;
   }
   return std::max(m_body->MinTech(), dm);
}

char  Civilization::SophontTechLevel(int techOffset)
{
   using namespace StarPort;
   int dm = dice::D1() + techOffset;
   switch (m_port) {
      case A:
         dm += 6;
         break;
      case B:
         dm += 4;
         break;
      case C:
      case F:
         dm += 2;
         break;
      case X:
         dm -= 4;
         break;
      case Y:
      default:
         break;
   }
   if (m_pop > 0 && m_pop <= 5) {
      dm += 1;
   }
   else if (m_pop == 8) {
      dm += 1;
   }
   else if (m_pop == 9) {
      dm += 2;
   }
   else if (m_pop >= 10) {
      dm += 4;
   }
   switch (m_gov) {
      case 0:
      case 5:
         dm += 1;
         break;
      case 7:
         dm += 2;
         break;
      case 13:
      case 14:
         dm -= 2;
         break;
      default:
         break;
   }
   return std::max(0, dm);
}

void Civilization::PopulationDetail()
{
   if (m_pop == 0) {
      m_pop_digits = 0;
   }
   else if (m_pop == 1) {
      m_pop_digits = dice::DN0(99) + 1;
   }
   else {
      m_pop_digits = dice::DN0(90) + 10;
   }
   // PCR
   int dm = dice::D1();
   if (dm > m_pop) {
      m_pcr = 9;
   }
   else {
      dm = dice::D1();
      const Terrestrial* rock = dynamic_cast<const Terrestrial*>(m_body);
      if (m_body->SizeNo() == 1) {
         dm += 2;
      }
      else if (m_body->SizeNo() == 2 || m_body->SizeNo() == 3) {
         dm += 1;
      }
      if (rock != nullptr && rock->m_tidalLock == 1) {
         dm += 2;
      }
      if (std::min(m_body->MinTech(), (int)m_tech) >= 8) {
         dm += 3;
      }
      else if (m_body->MinTech() >= 3) {
         dm += 1;
      }
      if (m_pop == 8) {
         dm -= 1;
      }
      else if (m_pop >= 9) {
         dm -= 2;
      }
      if (m_gov == 7) {
         dm -= 2;
      }
      if (m_tech <= 1) {
         dm -= 2;
      }
      else if (m_tech <= 3) {
         dm -= 1;
      }
      else if (m_tech <= 9) {
         dm = +1;
      }
      if (m_body->TradeCode() & TRADE_CODE_AGRICULTURAL) {
         dm -= 2;
      }
      if (m_body->TradeCode() & TRADE_CODE_INDUSTRIAL) {
         dm += 1;
      }
      if (m_body->TradeCode() & TRADE_CODE_NON_AGRICULTURAL) {
         dm -= 1;
      }
      if (m_body->TradeCode() & TRADE_CODE_RICH) {
         dm += 1;
      }
      if (m_pop >= 9) {
         m_pcr = std::min(9, std::max(1, dm));
      }
      else {
         m_pcr = std::min(9, std::max(0, dm));
      }
   }
   // urbanization
   char min_urb = 0;
   char max_urb = 100;
   dm = dice::D2();
   if (m_pcr <= 2) {
      dm += m_pcr - 3;
   }
   else if (m_pcr >= 7) {
      dm += m_pcr - 6;
   }
   if (m_body->MinTech() <= 3) {
      dm -= 1;
   }
   if (m_body->SizeNo() == s0 || m_body->SizeNo() == sR) {
      dm += 2;
   }
   if (m_pop == 8) {
      dm += 1;
   }
   else if (m_pop == 9) {
      dm += 2;
      min_urb = 18 + dice::D1();
   }
   else if (m_pop >= 10) {
      dm += 4;
      min_urb = 50 + dice::D1();
   }
   if (m_gov == 0) {
      dm -= 2;
   }
   if (m_law >= 9) {
      dm += 1;
   }
   if (m_tech <= 2) {
      dm -= 2;
      max_urb = 20 + dice::D1();
   }
   else if (m_tech == 3) {
      dm -= 1;
      max_urb = 30 + dice::D1();
   }
   else if (m_tech == 4) {
      dm += 1;
      max_urb = 60 + dice::D1();
   }
   else if (m_tech <= 9) {
      dm += 2;
      max_urb = 90 + dice::D1();
   }
   else {
      dm += 1;
   }
   if (m_body->TradeCode() & TRADE_CODE_AGRICULTURAL) {
      dm -= 2;
      max_urb = std::min(max_urb, (char)(90 + dice::D1()));
   }
   else if (m_body->TradeCode() & TRADE_CODE_NON_AGRICULTURAL) {
      dm += 2;
   }
   dm = std::min(13, std::max(0, dm));
   switch (dm) {
      case 0:
         m_urban = 0;
         break;
      case 1:
         m_urban = (char) dice::D1();
         break;
      case 2:
         m_urban = 6 + dice::D1();
         break;
      case 3:
         m_urban = 12 + dice::D1();
         break;
      case 4:
         m_urban = 18 + dice::D1();
         break;
      case 5:
         m_urban = 22 + 2 * dice::D1() + dice::DN0(2) + 1;
         break;
      case 6:
         m_urban = 34 + 2 * dice::D1() + dice::DN0(2) + 1;
         break;
      case 7:
         m_urban = 46 + 2 * dice::D1() + dice::DN0(2) + 1;
         break;
      case 8:
         m_urban = 58 + 2 * dice::D1() + dice::DN0(2) + 1;
         break;
      case 9:
         m_urban = 70 + 2 * dice::D1() + dice::DN0(2) + 1;
         break;
      case 10:
         m_urban = 84 + dice::D1();
         break;
      case 11:
         m_urban = 90 + dice::D1();
         break;
      case 12:
         m_urban = 96 + dice::D3_1();
         break;
      case 13:
         m_urban = 100;
         break;
   }
   m_urban = std::min(max_urb, std::max(min_urb, m_urban));

   float tot_pop = m_pop_digits*0.1f* (float)std::pow(10.f, m_pop);

   m_urb_pop = m_urban * 0.01f * tot_pop;
   // City Count

   if (m_pcr == 0) {
      m_n_city = 0;
      m_tmcp = 0;
   }
   else if (m_pop <= 5) {
      if (m_pcr == 9) {
         m_n_city = 1;
      }
      else {
         m_n_city = std::min((char)(9 - m_pcr), m_pop);
      }
      m_tmcp = m_urb_pop;
   }
   else if (m_pop >= 6 && m_pcr == 9) {
      m_n_city = std::max(m_pop - dice::D2(), 1);
      m_tmcp = m_urb_pop;
   }
   else {
      m_n_city = (unsigned int)std::ceil(std::max(1.f, dice::D2() - m_pcr + (m_urban * 0.2f) / m_pcr));
      m_tmcp = m_pcr * m_urb_pop / (dice::D1() + 7.f);
   }
   m_tmcp = std::ceil(m_tmcp);


   // generate city populations
   if (m_pcr == 0) {
      // no major cities
   }
   else if (m_n_city == 1) {
      m_city_pop.push_back(m_tmcp);
   }
   else if (m_pcr < 9 && m_n_city <= 3) {
      float avail_pop = m_tmcp;
      for (int c = 0; c < m_n_city; ++c) {
         float min_pop = std::floor(avail_pop * 0.01f);
         float pop = std::min(min_pop, min_pop * ((dice::D1() + 3) * 10.f + (dice::DN0(10) - 4)));
         m_city_pop.push_back(pop);
         avail_pop -= pop;
      }
      m_city_pop[0] += avail_pop;
   }
   else {
      float min_pop = std::floor(m_tmcp * 0.01f);
      m_city_pop.resize(m_n_city, min_pop);    // initialize each city to 1%
      int pct_avail = (100 - m_n_city);
      int chunk = std::max(pct_avail / m_pcr, m_n_city*2);
      int chunkPct = pct_avail / chunk;
      int rem = pct_avail - chunkPct * chunk;
      float res = 0.f;
      int city_no = 0;
      while (chunk > 0) {
         int nChnk = dice::D1();
         int add = nChnk * chunkPct;
         if (nChnk <= chunk) {
            chunk -= nChnk;
         }
         else {
            add = chunkPct * chunk + rem;
            chunk = 0;
            res = m_tmcp - 100 * min_pop;
         }
         m_city_pop[city_no++] += add * min_pop + res;
         if (city_no >= m_n_city) {
            city_no = 0;
         }
      }
   }
   if (m_n_city > 1) {
      std::sort(m_city_pop.begin(), m_city_pop.end());
      std::reverse(m_city_pop.begin(), m_city_pop.end());
   }
   dm = dice::D2();
   char low = m_tech + TLM(dm);
   if (m_pop == 0) {
      low += 0;
   }
   else if (m_pop < 6) {
      low += 1;
   }
   else if (m_pop >= 9) {
      low -= 1;
   }
   if (m_gov == 0 || m_gov == 6 || m_gov == 13 || m_gov == 14) {
      low -= 1;
   }
   else if (m_gov == 5) {
      low += 1;
   }
   else if (m_gov == 7) {
      low -= 2;
   }
   if (m_pcr <= 3) {
      low -= 1;
   }
   else if (m_pcr >= 7) {
      low += 1;
   }
   m_tech_low = std::max((char)0, low);

   int hp = dice::D2();   // high port
   int nb = dice::D2();
   int sb = dice::D2();
   int mb = dice::D2();
   int cb = dice::D2();
   if (m_pop >= 9) {
      hp += 1;
   }
   if (m_tech >= 12) {
      hp += 2;
   }
   else if (m_tech >= 9) {
      hp += 1;
   }
   if (m_law == 0) {
      cb += 2;
   }
   else if (m_law >= 2) {
      cb -= 2;
   }
   switch (m_port) {
      case StarPort::A:
         m_highport = (hp >= 6);
         m_navy = (nb >= 8);
         m_scout = (sb >= 10);
         m_army = (mb >= 8);
         m_corsair = false;
         break;
      case StarPort::B:
         m_highport = (hp >= 8);
         m_navy = (nb >= 8);
         m_scout = (sb >= 9);
         m_army = (mb >= 8);
         m_corsair = false;
         break;
      case StarPort::C:
         m_highport = (hp >= 10);
         m_navy = false;
         m_scout = (sb >= 9);
         m_army = (mb >= 10);
         m_corsair = false;
         break;
      case StarPort::D:
         m_highport = (hp >= 12);
         m_navy = false;
         m_scout = (sb >= 8);
         m_army = false;
         m_corsair = (cb >= 12);
         break;
      case StarPort::E:
         m_highport = false;
         m_navy = false;
         m_scout = false;
         m_army = false;
         m_corsair = (cb >= 10);
         break;
      case StarPort::X:
         m_highport = false;
         m_navy = false;
         m_scout = false;
         m_army = false;
         m_corsair = (cb >= 10);
         break;
   }
}

Civilization::Nation::Nation(Civilization* civ, char gov, char law, char tech, char nation_no)
{
   m_nation_num = nation_no;
   m_gov = new Government(civ, gov);
   m_law = new Law(civ, this, law);
   m_technology = new Technology(civ, this, tech);
   m_culture = new Culture(civ, this);
   m_economy = new Economy(civ, this);
   m_military = new Military(civ, this);
}

Civilization::Nation::Nation(Civilization* civ, std::ifstream& input)
{
   ReadData(input, m_nation_num);
   m_gov=new Government(input);
   m_law=new Law(input);
   m_technology=new Technology(input);
   m_culture=new Culture(input);
   m_economy = new Economy(input);
   m_military = new Military(input);
}

void Civilization::Nation::Save(std::ofstream& output) const
{
   /// nation number
   WriteData(output, m_nation_num);
   m_gov->Save(output);
   m_law->Save(output);
   m_technology->Save(output);
   m_culture->Save(output);
   m_economy->Save(output);
   m_military->Save(output);
}

void Civilization::Nation::GenRelationProfile(TCHAR* buffer, int len)
{
   std::wstring tmp;
   for (auto& n : m_relationships) {
      tmp += roman_number[m_nation_num] + L"+" + roman_number[n.first] + L"=" + Body::eHex[n.second] + L" ";
   }
   swprintf_s(buffer, len, L"%s", tmp.c_str());
}

Civilization::Nation::Faction::Faction(std::ifstream& input)
{
   StarIO::ReadData(input, m_num);
   StarIO::ReadData(input, m_type);
   StarIO::ReadData(input, m_strength);
   StarIO::ReadData(input, m_relationship);
}

void Civilization::Nation::Faction::Save(std::ofstream& output) const
{
   StarIO::WriteData(output, m_num);
   StarIO::WriteData(output, m_type);
   StarIO::WriteData(output, m_strength);
   StarIO::WriteData(output, m_relationship);
}

void Civilization::Nation::Faction::GenFactionProfile(TCHAR* buffer, int len)
{
   swprintf_s(buffer, len, L"%s-%s-%s-%d", roman_number[m_num].c_str(), Body::eHex[m_type], Body::eHex[m_strength], m_relationship);
}

Civilization::Nation::Government::Government(Civilization * civ, char gov)
{
   m_gov_type = gov;
   int numFactions = dice::D3_1();
   if (civ->m_gov == 0 || civ->m_gov == 7) {
      numFactions += 1;
   }
   else if (civ->m_gov >= 10) {
      numFactions -= 1;
   }
   char fac_no = 1;
   m_factions.push_back(new Faction(fac_no++, gov, 16, 0));        // G

   --numFactions;
   while (numFactions > 0) {
      int dm = dice::D2() - 2;
      char f_gov = dice::D2() - 7 + civ->m_pop;
      if (f_gov == 7) {
         numFactions += dice::D3_1() + 1;
      }
      else {
         char rel = (char)dice::D1();
         if (f_gov == gov) {
            rel -= 1;
         }
         m_factions.push_back(new Faction(fac_no++, f_gov, faction_stren_table[dm], rel));
      }
      --numFactions;
   }


   if (gov == 0) {
      m_gov_auth = 0;
      m_gov_cent = 0;
      m_gov_e_struct = 0;
      m_gov_l_struct = 0;
      m_gov_j_struct = 0;
   }
   else {
      int dm = dice::D2() - 5;
      switch (gov) {
         case 2:
         case 3:
         case 4:
         case 5:
            dm -= 1;
            break;
         case 6:
         case 8:
         case 9:
         case 10:
         case 11:
            dm += 1;
            break;
         case 7:
            dm += 1;
            break;
         case 12:
         case 13:
         case 14:
         case 15:
            dm += 2;
            break;
         default:
            break;
      }
      if (civ->m_pcr <= 3) {
         dm -= 1;
      }
      else if (civ->m_pcr == 9) {
         dm += 3;
      }
      else if (civ->m_pcr >= 7) {
         dm += 1;
      }
      dm = std::min(4, std::max(0, dm));
      m_gov_cent = centralisation_table[dm];

      dm = dice::D2() - 4;
      switch (gov) {
         case 1:
         case 6:
         case 10:
         case 13:
         case 14:
            dm += 6;
            break;
         case 2:
            dm -= 4;
            break;
         case 3:
         case 5:
         case 12:
            dm = 2;
            break;
         case 11:
         case 15:
            dm += 4;
            break;
      }
      if (m_gov_cent == 12) {
         dm -= 2;
      }
      if (m_gov_cent == 28) {
         dm += 2;
      }
      dm = std::min(8, std::max(0, dm));
      m_gov_auth = authority_table[dm];

      // set random structure for each, to be overridden.
      int sdm = 0;
      if (10 <= gov && gov <= 14 && gov != 12) {
         sdm += 2;
      }
      dm = dice::D2() + sdm - 3;
      dm = std::min(9, std::max(0, dm));
      m_gov_e_struct = structure_table[dm];

      dm = dice::D2() + sdm - 3;
      dm = std::min(9, std::max(0, dm));
      m_gov_l_struct = structure_table[dm];

      dm = dice::D2() + sdm - 3;
      dm = std::min(9, std::max(0, dm));
      m_gov_j_struct = structure_table[dm];

      switch (gov) {
         case 2:
            switch (m_gov_auth) {
               case 11: // B
               case 20: // L
                  m_gov_l_struct = 13;
                  break;
               case 14: // E
                  m_gov_e_struct = 13;
                  break;
               case 18: // J
               default:
                  m_gov_j_struct = 13;
                  break;
            }
            break;
         case 8:
         case 9:
            m_gov_e_struct = 21;
            m_gov_j_struct = 21;
            m_gov_l_struct = 21;
            break;
         case 3:
         case 12:
         case 15:
            m_gov_e_struct = (dice::D1() <= 4 ? 26 : 21);
            m_gov_j_struct = (dice::D1() <= 4 ? 26 : 21);
            m_gov_l_struct = (dice::D1() <= 4 ? 26 : 21);
            break;
         case 10:
         case 11:
         case 13:
         case 14:
            switch (m_gov_auth) {
               case 11: // B
                  m_gov_e_struct = (dice::D1() <= 5 ? 25 : 26);
                  m_gov_j_struct = (dice::D1() <= 5 ? 25 : 26);
                  m_gov_l_struct = (dice::D1() <= 5 ? 25 : 26);
                  break;
               case 20: // L
                  m_gov_l_struct = (dice::D1() <= 5 ? 25 : 26);
                  break;
               case 14: // E
                  m_gov_e_struct = (dice::D1() <= 5 ? 25 : 26);
                  break;
               case 18: // J
               default:
                  m_gov_j_struct = (dice::D1() <= 5 ? 25 : 26);
                  break;
            }
            break;
         default:
            if (m_gov_auth == 20) {
               int d = dice::D2();
               if (d <= 3) {
                  m_gov_l_struct = 13;
               }
               else if (d <= 8) {
                  m_gov_l_struct = 21;
               }
               else {
                  m_gov_l_struct = 26;
               }
            }
            break;
      }
      if (m_gov_cent == 28) {
         char auth = 0;
         switch (m_gov_auth) {
            case 11: // B
               auth = m_gov_e_struct;
               break;
            case 20: // L
               auth = m_gov_l_struct;
               break;
            case 14: // E
               auth = m_gov_e_struct;
               break;
            case 18: // J
            default:
               auth = m_gov_j_struct;
               break;
         }
         if (auth == 25 || auth == 26) {
            switch (m_gov_auth) {
               case 11:    // B
               case 14:    // E
                  m_gov_l_struct = 0;
                  m_gov_j_struct = 0;
                  break;
               case 20:    // L
                  m_gov_e_struct = 0;
                  m_gov_j_struct = 0;
                  break;
               case 18:    // J
                  m_gov_e_struct = 0;
                  m_gov_l_struct = 0;
                  break;
            }
         }
      }
   }
}

Civilization::Nation::Government::Government(std::ifstream& input)
{
   StarIO::ReadData(input, m_gov_type);
   StarIO::ReadData(input, m_gov_cent);
   StarIO::ReadData(input, m_gov_auth);
   StarIO::ReadData(input, m_gov_l_struct);
   StarIO::ReadData(input, m_gov_e_struct);
   StarIO::ReadData(input, m_gov_j_struct);
   unsigned char nFac;
   StarIO::ReadData(input, nFac);
   for (unsigned char f = 0; f < nFac; ++f) {
      m_factions.push_back(new Faction(input));
   }
}

void Civilization::Nation::Government::Save(std::ofstream& output) const
{
   StarIO::WriteData(output, m_gov_type);
   StarIO::WriteData(output, m_gov_cent);
   StarIO::WriteData(output, m_gov_auth);
   StarIO::WriteData(output, m_gov_l_struct);
   StarIO::WriteData(output, m_gov_e_struct);
   StarIO::WriteData(output, m_gov_j_struct);
   unsigned char nFac = (unsigned char) m_factions.size();
   StarIO::WriteData(output, nFac);
   for (auto& fac : m_factions) {
      fac->Save(output);
   }
}

void Civilization::Nation::Government::GenProfile(TCHAR* buffer, int len) const
{
   TCHAR tmp[100];
   TCHAR tgov[100];             // temp detail of main gov

   switch (m_gov_auth) {             // faction - gov - strength: gov - centralization -
      case 11:             // B
         swprintf(tgov, 100, L"%s-%sBB-L%s-E%s-J%s",
                  Body::eHex[m_gov_type], Body::eHex[m_gov_cent], Body::eHex[m_gov_l_struct], Body::eHex[m_gov_e_struct], Body::eHex[m_gov_j_struct]);
         break;
      case 14:             // E
         swprintf(tgov, 100, L"%s-%sE%s-L%s-J%s",
                  Body::eHex[m_gov_type], Body::eHex[m_gov_cent], Body::eHex[m_gov_e_struct], Body::eHex[m_gov_l_struct], Body::eHex[m_gov_j_struct]);
         break;
      case 18:             // J
         swprintf(tgov, 100, L"%s-%sJ%s-E%s-L%s",
                  Body::eHex[m_gov_type], Body::eHex[m_gov_cent], Body::eHex[m_gov_j_struct], Body::eHex[m_gov_e_struct], Body::eHex[m_gov_l_struct]);
         break;
      case 20:             // L
         swprintf(tgov, 100, L"%s-%sL%s-E%s-J%s",
                  Body::eHex[m_gov_type], Body::eHex[m_gov_cent], Body::eHex[m_gov_l_struct], Body::eHex[m_gov_e_struct], Body::eHex[m_gov_j_struct]);
         break;
      default:
         break;
   }
   bool first = true;
   for (auto& fac : m_factions) {
      fac->GenFactionProfile(tmp, 100);
      if (first) {
         swprintf(buffer, len, L"%s: %s", tgov, tmp);
         first = false;
      }
      else {
         swprintf(buffer, len, L"%s, %s", tgov, tmp);
      }
      swprintf(tgov, 100, L"%s", buffer);
   }
}

Civilization::Nation::Law::Law(Civilization *civ, Nation * nation, char law)
{   // law
   m_type = law;
   int dm = dice::D2();
   switch (nation->m_gov->m_gov_type) {
      case 1:
      case 8:
      case 9:
      case 10:
      case 11:
      case 12:
      case 15:
         dm -= 2;
         break;
      case 13:
      case 14:
         dm += 4;
         break;
      default:
         break;
   }
   if (m_type >= 10 && (nation->m_gov->m_gov_type < 14 || nation->m_gov->m_gov_type>15)) {
      dm -= 4;
   }
   if (civ->m_tech == 0) {
      dm += 4;
   }
   else if (civ->m_tech <= 2) {
      dm += 2;
   }
   if (nation->m_gov->m_gov_auth == 18) {
      dm -= 2;
   }

   m_system = 1;    // Adversarial
   if (dm < 6) {
      m_system = 0;        // Inquisitive
   }
   else if (dm > 8) {
      m_system = 2;        // Traditional
   }


   m_other = m_system;
   if (m_system > 0) {
      if (dice::D2() + m_type >= 12) {
         m_other = 0;
      }
   }

   dm = dice::D1();
   if (nation->m_gov->m_gov_type == 2) {
      dm += 1;
   }
   else if (nation->m_gov->m_gov_type == 3 || nation->m_gov->m_gov_type == 5 || nation->m_gov->m_gov_type > 9) {
      dm -= 1;
   }
   m_uniformity = 1;
   if (dm <= 2) {
      m_uniformity = 0;
   }
   else if (dm >= 4) {
      m_uniformity = 2;
   }

   // presumption of innocence
   dm = dice::D2() - m_type;
   if (m_system == 1) {
      dm += 2;
   }
   m_innocence = (dm >= 0);

   // death penalty
   dm = dice::D2();
   if (nation->m_gov->m_gov_type == 0) {
      dm -= 4;
   }
   if (m_type >= 9) {
      dm += 4;
   }
   m_death = (dm >= 8);

   // weapon law
   dm = m_type + dice::D3_1() + dice::D3_1() - 4;
   if (civ->m_pcr <= 3) {
      dm -= 1;
   }
   else if (civ->m_pcr >= 8) {
      dm += 1;
   }
   m_weapon = std::max(0, dm);

   // economic law
   dm = m_type + dice::D3_1() + dice::D3_1() - 4;
   if (nation->m_gov->m_gov_type == 0) {
      dm -= 2;
   }
   else if (nation->m_gov->m_gov_type == 1) {
      dm += 2;
   }
   else if (nation->m_gov->m_gov_type == 2) {
      dm -= 1;
   }
   else if (nation->m_gov->m_gov_type == 9) {
      dm += 1;
   }
   m_economic = std::max(0, dm);

   // criminal law
   dm = m_type + dice::D3_1() + dice::D3_1() - 4;
   if (m_system == 0) {
      dm += 1;
   }
   m_criminal = std::max(0, dm);

   // private law
   dm = m_type + dice::D3_1() + dice::D3_1() - 4;
   if (nation->m_gov->m_gov_type == 3 || nation->m_gov->m_gov_type == 5 || nation->m_gov->m_gov_type == 12) {
      dm -= 1;
   }
   m_private = std::max(0, dm);

   // personal rights
   dm = m_type + dice::D3_1() + dice::D3_1() - 4;
   if (nation->m_gov->m_gov_type == 0 || nation->m_gov->m_gov_type == 2) {
      dm -= 1;
   }
   else if (nation->m_gov->m_gov_type == 1) {
      dm += 2;
   }
   m_rights = std::max(0, dm);
}

Civilization::Nation::Law::Law(std::ifstream& input)
{
   StarIO::ReadData(input, m_type);
   StarIO::ReadData(input, m_system);
   StarIO::ReadData(input, m_other);
   StarIO::ReadData(input, m_uniformity);
   StarIO::ReadData(input, m_innocence);
   StarIO::ReadData(input, m_death);
   StarIO::ReadData(input, m_weapon);
   StarIO::ReadData(input, m_economic);
   StarIO::ReadData(input, m_criminal);
   StarIO::ReadData(input, m_private);
   StarIO::ReadData(input, m_rights);
}

void Civilization::Nation::Law::Save(std::ofstream& output) const
{
   StarIO::WriteData(output, m_type);
   StarIO::WriteData(output, m_system);
   StarIO::WriteData(output, m_other);
   StarIO::WriteData(output, m_uniformity);
   StarIO::WriteData(output, m_innocence);
   StarIO::WriteData(output, m_death);
   StarIO::WriteData(output, m_weapon);
   StarIO::WriteData(output, m_economic);
   StarIO::WriteData(output, m_criminal);
   StarIO::WriteData(output, m_private);
   StarIO::WriteData(output, m_rights);
}

void Civilization::Nation::Law::GenProfile(TCHAR* buffer, int len) const
{
   swprintf(buffer, len, L"%s%s%s-%s-%s: %s-%s%s%s%s%s",
            law_system[m_system].c_str(),
            law_system[m_other].c_str(),
            law_uniformity[m_uniformity].c_str(),
            (m_innocence ? L"Y" : L"N"),
            (m_death ? L"Y" : L"N"),
            Body::eHex[m_type],
            Body::eHex[m_weapon],
            Body::eHex[m_economic],
            Body::eHex[m_criminal],
            Body::eHex[m_private],
            Body::eHex[m_rights]);
}

Civilization::Nation::Technology::Technology(Civilization *civ, Nation* nation, char tech)
{
   m_high = tech;
   int dm;
   // tech level
   m_low = civ->m_tech_low;
   // handle type 7
   if (civ->m_gov == 7 && nation->m_nation_num > 1) {
      char nat_low = m_low;
      if (nation->m_gov->m_gov_type == 5) {
         nat_low += 2;
      }
      else if (nation->m_gov->m_gov_type == 0 || nation->m_gov->m_gov_type == 6 || nation->m_gov->m_gov_type == 13 || nation->m_gov->m_gov_type == 14) {
         nat_low -= 2;
      }
      if (civ->m_pcr >= 7) {
         nat_low += 1;
      }
      nat_low = (char)std::min((char)tech, std::max(nat_low, (char)m_low));
      m_low = nat_low;
   }

   // energy
   dm = dice::D2();
   m_energy = m_high + TLM(dm);
   if (civ->m_pop >= 9) {
      m_energy += 1;
   }
   if (civ->m_body->TradeCode() & TRADE_CODE_INDUSTRIAL) {
      m_energy += 1;
   }
   m_energy = std::max(std::min(m_energy, (char)(1.2 * m_high)), std::max(m_low, (char)(m_high / 2)));

   // electronics
   dm = dice::D2();
   m_electronics = m_high + TLM(dm);
   if (civ->m_pop == 0) {
   }
   else if (civ->m_pop <= 5) {
      m_electronics += 1;
   }
   else if (civ->m_pop >= 9) {
      m_electronics -= 1;
   }
   if (civ->m_body->TradeCode() & TRADE_CODE_INDUSTRIAL) {
      m_electronics += 1;
   }
   m_electronics = std::max(std::min(m_electronics, (char)(m_energy + 1)), std::max(m_low, (char)(m_energy - 3)));

   // manufacturing
   dm = dice::D2();
   m_manufacturing = m_high + TLM(dm);
   if (civ->m_pop == 0) {
   }
   else if (civ->m_pop <= 6) {
      m_manufacturing -= 1;
   }
   else if (civ->m_pop >= 8) {
      m_manufacturing += 1;
   }
   if (civ->m_body->TradeCode() & TRADE_CODE_INDUSTRIAL) {
      m_manufacturing += 1;
   }
   m_manufacturing = std::max(std::min(m_manufacturing, std::max(m_energy, m_electronics)), std::max(m_low, (char)(m_electronics - 2)));

   // medical
   dm = dice::D2();
   m_medical = m_electronics + TLM(dm);
   if (civ->m_body->TradeCode() & TRADE_CODE_RICH) {
      m_medical += 1;
   }
   if (civ->m_body->TradeCode() & TRADE_CODE_POOR) {
      m_medical -= 1;
   }
   m_medical = std::max(m_low, std::min(m_medical, m_electronics));
   if (civ->m_port == StarPort::A && m_medical < 6) {
      m_medical = 6;
   }
   else if (civ->m_port == StarPort::B && m_medical < 4) {
      m_medical = 4;
   }
   else if (civ->m_port == StarPort::C && m_medical < 2) {
      m_medical = 2;
   }
   else if (m_medical < 0) {
      m_medical = 0;
   }

   // environment
   dm = dice::D2();
   m_environment = m_manufacturing + TLM(dm);
   m_environment += std::max(0, 8 - civ->m_body->HabitabilityNo());
   m_environment = std::max(std::min(m_environment, m_energy), std::max(m_low, (char)(m_energy - 5)));

   // land
   dm = dice::D2();
   m_transport_land = m_energy + TLM(dm);
   if (civ->m_body->HydroNo() == 10) {
      m_transport_land -= 1;
   }
   if (civ->m_pcr <= 2) {
      m_transport_land += 1;
   }
   m_transport_land = std::max(std::min(m_transport_land, m_energy), std::max(m_low, (char)(m_electronics - 5)));


   // water
   dm = dice::D2();
   m_transport_water = m_energy + TLM(dm);
   if (civ->m_body->HydroNo() == 0) {
      m_transport_water -= 2;
   }
   else if (civ->m_body->HydroNo() == 8) {
      m_transport_water += 1;
   }
   else if (civ->m_body->HydroNo() >= 9) {
      m_transport_water += 2;
   }
   if (civ->m_pcr <= 2) {
      m_transport_water += 1;
   }
   m_transport_water = std::max(std::min(m_transport_water, m_energy), (char)(civ->m_body->HydroNo() == 0 ? 0 : std::max(m_low, (char)(m_electronics - 5))));


   // air
   dm = dice::D2();
   m_transport_air = m_energy + TLM(dm);
   if (civ->m_tech <= 7) {
      switch (civ->m_body->AtmosphereNo()) {
         case 0:
         case 1:
         case 2:
         case 3:
         case 14:
            m_transport_air -= 2;
            break;
         case 4:
         case 5:
            m_transport_air -= 1;
            break;
         default:
            break;
      }
   }
   m_transport_air = std::max(std::min(m_transport_air, m_energy), std::max(m_low, (char)(m_electronics - 5)));
   if (civ->m_body->AtmosphereNo() == 0 && civ->m_tech <= 5) {
      m_transport_air = 0;
   }



   // space
   dm = dice::D2();
   m_transport_space = m_manufacturing + TLM(dm);
   if (civ->m_body->SizeNo() == TSize::s0 || civ->m_body->SizeNo() == TSize::sS || civ->m_body->SizeNo() == TSize::s1) {
      m_transport_space += 2;
   }
   if (civ->m_pop == 0) {
   }
   else if (civ->m_pop <= 5) {
      m_transport_space -= 1;
   }
   else if (civ->m_pop >= 9) {
      m_transport_space += 1;
   }
   if (civ->m_port == StarPort::A) {
      m_transport_space += 2;
   }
   else if (civ->m_port == StarPort::B) {
      m_transport_space += 1;
   }
   m_transport_space = std::max(std::min(m_transport_space, std::min(m_energy, m_manufacturing)), std::max(m_low, (char)(std::min(m_energy, m_manufacturing) - 3)));

   // military personal
   dm = dice::D2();
   m_military_personal = m_manufacturing + TLM(dm);
   if (nation->m_gov->m_gov_type == 0 || civ->m_gov == 7) {
      m_military_personal += 2;
   }
   if (nation->m_law->m_type == 0 || nation->m_law->m_type >= 13) {
      m_military_personal += 2;
   }
   else if (nation->m_law->m_type <= 4 || nation->m_law->m_type >= 9) {
      m_military_personal += 1;
   }
   m_military_personal = std::max(std::min(m_military_personal, m_electronics), (nation->m_law->m_weapon == 0 ? m_manufacturing : (char)0));


   // military heavy
   dm = dice::D2();
   m_military_heavy = m_manufacturing + TLM(dm);
   if (civ->m_pop == 0) {
   }
   else if (civ->m_pop <= 6) {
      m_military_heavy -= 1;
   }
   else if (civ->m_pop >= 8) {
      m_military_heavy += 1;
   }
   if (civ->m_gov == 7) {
      m_military_heavy += 2;
   }
   switch (nation->m_gov->m_gov_type) {
      case 10:
      case 11:
      case 15:
         m_military_heavy += 2;
         break;
      default:
         break;
   }
   if (nation->m_law->m_type >= 13) {
      m_military_heavy += 2;
   }
   if (civ->m_body->TradeCode() & TRADE_CODE_INDUSTRIAL) {
      m_military_heavy += 1;
   }
   m_military_heavy = std::max(m_low, std::min(m_military_heavy, m_manufacturing));

   // novelty
   m_novelty = m_high;
}

Civilization::Nation::Technology::Technology(std::ifstream& input)
{
   ReadData(input, m_high);
   ReadData(input, m_low);
   ReadData(input, m_energy);
   ReadData(input, m_electronics);
   ReadData(input, m_manufacturing);
   ReadData(input, m_medical);
   ReadData(input, m_environment);
   ReadData(input, m_transport_land);
   ReadData(input, m_transport_water);
   ReadData(input, m_transport_air);
   ReadData(input, m_transport_space);
   ReadData(input, m_military_personal);
   ReadData(input, m_military_heavy);
   ReadData(input, m_novelty);
}

void Civilization::Nation::Technology::Save(std::ofstream& output) const
{
   WriteData(output, m_high);
   WriteData(output, m_low);
   WriteData(output, m_energy);
   WriteData(output, m_electronics);
   WriteData(output, m_manufacturing);
   WriteData(output, m_medical);
   WriteData(output, m_environment);
   WriteData(output, m_transport_land);
   WriteData(output, m_transport_water);
   WriteData(output, m_transport_air);
   WriteData(output, m_transport_space);
   WriteData(output, m_military_personal);
   WriteData(output, m_military_heavy);
   WriteData(output, m_novelty);
}

void Civilization::Nation::Technology::GenProfile(TCHAR* buffer, int len) const
{
   swprintf(buffer, len, L"%s-%s-%s%s%s%s%s-%s%s%s%s-%s%s-%s",
            Body::eHex[m_high],
            Body::eHex[m_low],
            Body::eHex[m_energy],
            Body::eHex[m_electronics],
            Body::eHex[m_manufacturing],
            Body::eHex[m_medical],
            Body::eHex[m_environment],
            Body::eHex[m_transport_land],
            Body::eHex[m_transport_water],
            Body::eHex[m_transport_air],
            Body::eHex[m_transport_space],
            Body::eHex[m_military_personal],
            Body::eHex[m_military_heavy],
            Body::eHex[m_novelty]);
}

Civilization::Nation::Culture::Culture(Civilization * civ, Nation* nation)
{
   //
   // cultural
   //
   // diversity
   m_diversity = (char)dice::D2();
   m_xenophilia = (char)dice::D2();
   m_uniqueness = (char)dice::D2();
   m_symbology = (char)dice::D2();
   m_cohesion = (char)dice::D2();
   m_progressiveness = (char)dice::D2();
   m_expansionism = (char)dice::D2();
   m_militancy = (char)dice::D2();
   if (civ->m_pop > 0 && civ->m_pop <= 5) {
      m_diversity -= 2;
      m_xenophilia -= 1;
   }
   else if (civ->m_pop >= 9) {
      m_diversity += 2;
      m_xenophilia += 2;
      m_progressiveness -= 2;
   }
   else if (civ->m_pop >= 6) {
      m_progressiveness -= 1;
   }
   switch (nation->m_gov->m_gov_type) {
      case 0:
      case 1:
      case 2:
         m_diversity += 1;
         break;
      case 3:
         m_cohesion += 2;
         break;
      case 5:
         m_progressiveness += 1;
      case 6:
         m_cohesion += 1;
         break;
      case 7:
         m_diversity += 4;
         break;
      case 9:
         m_cohesion += 1;
         break;
      case 10:
         m_expansionism += 2;
         m_militancy += 3;
         break;
      case 11:
         m_progressiveness -= 2;
         m_militancy += 3;
         break;
      case 12:
         m_cohesion += 2;
         m_expansionism += 2;
         m_militancy += 3;
         break;
      case 13:
      case 14:
         m_xenophilia -= 2;
         m_symbology += 2;
         m_progressiveness -= 6;
      case 15:
         m_diversity -= 4;
         m_expansionism += 2;
         m_militancy += 3;
         break;
   }


   if (nation->m_law->m_type <= 2) {
      m_diversity += 1;
      m_cohesion -= 2;
   }
   if (nation->m_law->m_type <= 4) {
      m_diversity += 1;
   }
   else if (nation->m_law->m_type >= 12) {
      m_diversity -= 1;
      m_xenophilia -= 2;
      m_cohesion += 2;
      m_progressiveness -= 4;
      m_militancy += 2;
   }
   else if (nation->m_law->m_type >= 10) {
      m_diversity -= 1;
      m_xenophilia -= 2;
      m_cohesion += 2;
      m_progressiveness -= 1;
      m_militancy += 1;
   }
   else if (nation->m_law->m_type == 9) {
      m_progressiveness -= 1;
      m_militancy += 1;
   }


   if (civ->m_pcr <= 3) {
      m_diversity += 1;
      m_cohesion -= 2;
   }
   else if (civ->m_pcr >= 7) {
      m_diversity -= 2;
      m_cohesion += 2;
   }

   m_diversity = std::max((char)1, m_diversity);
   // diversity complete

   switch (civ->m_port) {
      case StarPort::A:
         m_xenophilia += 2;
         m_uniqueness -= 2;
         break;
      case StarPort::B:
         m_xenophilia += 1;
         m_uniqueness -= 1;
         break;
      case StarPort::C:
         break;
      case StarPort::D:
         m_xenophilia -= 1;
         m_uniqueness += 1;
         break;
      case StarPort::E:
         m_xenophilia -= 2;
         m_uniqueness += 2;
         break;
      case StarPort::X:
         m_xenophilia -= 4;
         m_uniqueness += 4;
         break;
   }

   if (m_diversity <= 2) {
      m_xenophilia -= 2;
      m_uniqueness += 2;
      m_cohesion += 4;
      m_progressiveness -= 2;
      m_expansionism += 3;
   }
   else if (m_diversity <= 3) {
      m_xenophilia -= 2;
      m_uniqueness += 2;
      m_cohesion += 2;
      m_progressiveness -= 2;
      m_expansionism += 3;
   }
   else if (m_diversity <= 5) {
      m_cohesion += 2;
   }
   else if (m_diversity>=12) {
      m_xenophilia += 1;
      m_cohesion -= 4;
      m_progressiveness +=1;
      m_expansionism -= 3;
   }
   else if (m_diversity >=9) {
      m_cohesion -= 2;
   }
   m_xenophilia = std::max((char)1, m_xenophilia);
   m_cohesion = std::max((char)1, m_cohesion);
   // xenophilia, cohesion complete

   if (m_xenophilia >= 12) {
      m_uniqueness -= 2;
      m_progressiveness +=2;
      m_expansionism -= 2;
      m_militancy -= 2;
   }
   else if (m_xenophilia >= 9) {
      m_uniqueness -= 1;
      m_progressiveness +=2;
      m_expansionism -= 2;
      m_militancy -=2;
   }
   else if (m_xenophilia <= 5) {
      m_progressiveness -= 1;
      m_expansionism += 1;
      m_militancy += 1;
   }
   m_uniqueness = std::max((char)1, m_uniqueness);
   m_expansionism = std::max((char)1, m_expansionism);
   // uniqueness, expansionism complete

   if (nation->m_technology->m_high <= 1) {
      m_symbology -= 3;
   }
   else if (nation->m_technology->m_high <= 3) {
      m_symbology -= 1;
   }
   else if (nation->m_technology->m_high >= 12) {
      m_symbology += 4;
   }
   else if (nation->m_technology->m_high >= 9) {
      m_symbology += 2;
   }

   m_uniqueness = std::max((char)1, m_uniqueness);
   // uniqueness complete

   if (m_uniqueness >= 12) {
      m_symbology += 2;
   }
   else if (m_uniqueness >= 9) {
      m_symbology += 1;
   }
   m_symbology = std::max((char)1, m_symbology);
   // sybology complete

   if (m_cohesion <= 5) {
      m_progressiveness +=2;
   }
   else if (m_cohesion >= 9) {
      m_progressiveness -= 2;
   }
   m_progressiveness = std::max((char)1, m_progressiveness);
   // progressiveness complete

   if (m_expansionism <= 5) {
      m_militancy -= 1;
   }
   else if (m_expansionism >= 12) {
      m_militancy += 1;
   }
   else if (m_expansionism >= 9) {
      m_militancy += 2;
   }
   m_militancy = std::max((char)1, m_militancy);
   // militancy complete
}

Civilization::Nation::Culture::Culture(std::ifstream& input)
{
   ReadData(input, m_diversity);
   ReadData(input, m_xenophilia);
   ReadData(input, m_uniqueness);
   ReadData(input, m_symbology);
   ReadData(input, m_cohesion);
   ReadData(input, m_progressiveness);
   ReadData(input, m_expansionism);
   ReadData(input, m_militancy);
}

void Civilization::Nation::Culture::Save(std::ofstream& output) const
{
   WriteData(output, m_diversity);
   WriteData(output, m_xenophilia);
   WriteData(output, m_uniqueness);
   WriteData(output, m_symbology);
   WriteData(output, m_cohesion);
   WriteData(output, m_progressiveness);
   WriteData(output, m_expansionism);
   WriteData(output, m_militancy);
}

void Civilization::Nation::Culture::GenProfile(TCHAR* buffer, int len) const
{
   swprintf(buffer, len, L"%s%s%s%s-%s%s%s%s",
            Body::eHex[m_diversity],
            Body::eHex[m_xenophilia],
            Body::eHex[m_uniqueness],
            Body::eHex[m_symbology],
            Body::eHex[m_cohesion],
            Body::eHex[m_progressiveness],
            Body::eHex[m_expansionism],
            Body::eHex[m_militancy]
            );
}

Civilization::Nation::Economy::Economy(Civilization* civ, Nation* nation)
{
   m_importance = 0;
   m_resource = civ->m_body->ResourceNo();
   switch (civ->m_port) {
      case StarPort::A:
      case StarPort::B:
         m_importance += 1;
         break;
      case StarPort::D:
      case StarPort::E:
      case StarPort::X:
         m_importance -= 1;
         break;
      default:
         break;
   }
   if (civ->m_pop <= 6) {
      m_importance -= 1;
   }
   else if (civ->m_pop >= 9) {
      m_importance += 1;
   }
   if (civ->m_tech <= 8) {
      m_importance -= 1;
   }
   else if (civ->m_tech >= 16) {
      m_importance += 2;
   }
   else if (civ->m_tech >= 10) {
      m_importance += 1;
   }
   if (civ->m_body->TradeCode() & TRADE_CODE_AGRICULTURAL) {
      m_importance += 1;
      m_resource -= (dice::D1() - 1);
      m_resource = std::max((char)2, m_resource);
   }
   if (civ->m_body->TradeCode() & TRADE_CODE_INDUSTRIAL) {
      m_importance += 1;
      m_resource -= (dice::D1() - 1);
      m_resource = std::max((char)2, m_resource);
   }
   if (civ->m_body->TradeCode() & TRADE_CODE_RICH) {
      m_importance += 1;
   }
   // if bases>=2
   int base_count = 0;
   if (civ->m_army) {
      base_count++;
   }
   if (civ->m_navy) {
      base_count++;
   }
   if (civ->m_scout) {
      base_count++;
   }
   if (base_count >= 2) {
      m_importance += 1;
   }
   // if X-Boat
   if (civ->m_tech >= 8) {
      m_resource += civ->m_body->GetSS()->Belts() + civ->m_body->GetSS()->GasGiants();
   }
   m_labor = std::max(0, civ->m_pop - 1);
   m_infrastructure = m_importance;
   if (civ->m_pop >= 7) {
      m_infrastructure += dice::D2();
   }
   else if (civ->m_pop >= 4) {
      m_infrastructure += dice::D1();
   }
   else if (civ->m_pop == 0) {
      m_infrastructure = 0;
   }
   if (m_infrastructure < 0) {
      m_infrastructure = 0;
   }
   m_efficiency = 0;
   switch (nation->m_gov->m_gov_type) {
      case 0:
      case 3:
      case 6:
      case 9:
      case 11:
      case 12:
      case 15:
         m_efficiency -= 1;
         break;
      case 1:
      case 2:
      case 4:
      case 5:
      case 8:
         m_efficiency += 1;
         break;
      default:
         break;
   }
   if (nation->m_law->m_type <= 4) {
      m_efficiency += 1;
   }
   else if (nation->m_law->m_type >= 10) {
      m_efficiency -= 1;
   }
   if (civ->m_pcr <= 3) {
      m_efficiency -= 1;
   }
   else if (civ->m_pcr >= 8) {
      m_efficiency += 1;
   }
   if (nation->m_culture->m_progressiveness <= 3) {
      m_efficiency -= 1;
   }
   else if (nation->m_culture->m_progressiveness >= 9) {
      m_efficiency += 1;
   }
   if (nation->m_culture->m_expansionism <= 3) {
      m_efficiency -= 1;
   }
   else if (nation->m_culture->m_expansionism >= 9) {
      m_efficiency += 1;
   }
   if (civ->m_pop == 0) {
      m_efficiency = -5;
   }
   else if (civ->m_pop <= 6) {
      m_efficiency += dice::D2() - 7;
   }
   else if (civ->m_pop) {
      m_efficiency += dice::D3_1() + dice::D3_1() - 4;
   }
   m_efficiency = std::max((char)(-5), std::min((char)5, m_efficiency));

   m_resource_units = std::max((char)1, m_resource) * std::max((char)1, m_labor) * std::max((char)1, m_infrastructure) * (m_efficiency == 0 ? 1 : m_efficiency);

   if (civ->m_pop > 0) {
      m_pcGWP = (float)(std::max((char)1, std::min(m_resource, m_infrastructure)) + std::max((char)1, m_infrastructure));
   }
   else {
      m_pcGWP = 0;
   }
   float pcmod = std::max(0.05f, civ->m_tech * 0.1f);
   switch (civ->m_port) {
      case StarPort::A:
         pcmod *= 1.5f;
         break;
      case StarPort::B:
         pcmod *= 1.2f;
         break;
      case StarPort::C:
         pcmod *= 1.0f;
         break;
      case StarPort::D:
         pcmod *= 0.8f;
         break;
      case StarPort::E:
         pcmod *= 0.5f;
         break;
      case StarPort::F:
         pcmod *= 0.9f;
         break;
      case StarPort::G:
         pcmod *= 0.7f;
         break;
      case StarPort::H:
         pcmod *= 0.4f;
         break;
      case StarPort::X:
         pcmod *= 0.2f;
         break;
      case StarPort::Y:
         pcmod *= 0.2f;
         break;
      default:
         break;
   }
   switch (nation->m_gov->m_gov_type) {
      case 0:
         pcmod *= 1.0f;
         break;
      case 1:
         pcmod *= 1.5f;
         break;
      case 2:
         pcmod *= 1.2f;
         break;
      case 3:
         pcmod *= 0.8f;
         break;
      case 4:
         pcmod *= 1.2f;
         break;
      case 5:
         pcmod *= 1.3f;
         break;
      case 6:
         pcmod *= 0.6f;
         break;
      case 7:
         pcmod *= 1.0f;
         break;
      case 8:
         pcmod *= 0.9f;
         break;
      case 9:
         pcmod *= 0.8f;
         break;
      case 10:
         pcmod *= 1.0f;
         break;
      case 11:
         pcmod *= 0.7f;
         break;
      case 12:
         pcmod *= 1.0f;
         break;
      case 13:
         pcmod *= 0.6f;
         break;
      case 14:
         pcmod *= 0.5f;
         break;
      case 15:
         pcmod *= 0.8f;
         break;
   }
   if (civ->m_body->TradeCode() & TRADE_CODE_AGRICULTURAL) {
      pcmod *= 0.9f;
   }
   if (civ->m_body->TradeCode() & TRADE_CODE_ASTEROID) {
      pcmod *= 1.2f;
   }
   if (civ->m_body->TradeCode() & TRADE_CODE_GARDEN) {
      pcmod *= 1.2f;
   }
   if (civ->m_body->TradeCode() & TRADE_CODE_INDUSTRIAL) {
      pcmod *= 1.1f;
   }
   if (civ->m_body->TradeCode() & TRADE_CODE_NON_AGRICULTURAL) {
      pcmod *= 0.9f;
   }
   if (civ->m_body->TradeCode() & TRADE_CODE_NON_INDUSTRIAL) {
      pcmod *= 0.9f;
   }
   if (civ->m_body->TradeCode() & TRADE_CODE_POOR) {
      pcmod *= 0.8f;
   }
   if (civ->m_body->TradeCode() & TRADE_CODE_RICH) {
      pcmod *= 1.2f;
   }
   if (m_efficiency > 0) {
      m_pcGWP *= 1000 * pcmod * m_efficiency;
   }
   else {
      m_pcGWP *= 1000 * pcmod / (1 - m_efficiency);
   }

   m_WTN = civ->m_pop;
   if (civ->m_tech >= 15) {
      m_WTN += 3;
   }
   else if (civ->m_tech >= 9) {
      m_WTN += 2;
   }
   else if (civ->m_tech >= 5) {
      m_WTN += 1;
   }
   else if (civ->m_tech <= 1) {
      m_WTN -= 1;
   }
   char ww = std::min(7, std::max(0, m_WTN / 2));
   switch (civ->m_port) {
      case StarPort::A:
         m_WTN += wtnA[ww];
         break;
      case StarPort::B:
         m_WTN += wtnB[ww];
         break;
      case StarPort::C:
         m_WTN += wtnC[ww];
         break;
      case StarPort::D:
         m_WTN += wtnD[ww];
         break;
      case StarPort::E:
         m_WTN += wtnE[ww];
         break;
      case StarPort::X:
         m_WTN += wtnX[ww];
         break;
   }
   m_WTN = std::max((char)0, m_WTN);

   m_inequity = 50 - m_efficiency * 5 + (dice::D2() - 7) * 2;
   switch (nation->m_gov->m_gov_type) {
      case 0:
      case 1:
      case 3:
      case 9:
      case 12:
         m_inequity += 5;
         break;
      case 6:
      case 11:
      case 15:
         m_inequity += 10;
         break;
      case 4:
      case 8:
         m_inequity -= 5;
         break;
      case 2:
         m_inequity -= 10;
         break;
      default:
         break;
   }
   if (nation->m_law->m_type >= 9) {
      m_inequity += nation->m_law->m_type - 8;
   }
   m_inequity += civ->m_pcr - m_infrastructure;

   m_development = m_pcGWP* (1 - m_inequity / 100.f) / 1000.f ;

   int dm = dice::D2() - m_WTN;
   switch (civ->m_gov) {
      case 0:
         dm -= 7;
         break;
      case 2:
      case 4:
         dm -= 4;
         break;
      case 9:
         dm += 2;
         break;
      default:
         break;
   }
   if (nation->m_law->m_type >= 9) {
      dm += 2;
   }
   // freeport dm -=7;
   if (nation->m_culture->m_xenophilia <= 3) {
      dm += 2;
   }
   else if (nation->m_culture->m_xenophilia >= 9) {
      dm -= 2;
   }
   dm = std::max(3, std::min(dm, 14));
   m_external = false;
   m_class = false;
   m_tariffs = 0;
   switch (dm) {
      case 4:
         m_external = true;
         dm = 5 + dice::D1();
         break;
      case 5:
         m_class = true;
         dm = 5 + dice::D1();
         break;
      default:
         break;
   }
   switch (dm) {
      case 6:
         m_tariffs = (unsigned char)dice::D1();
         break;
      case 7:
         m_tariffs = (unsigned char)dice::D2();
         break;
      case 8:
      case 9:
         m_tariffs = (unsigned char)(dice::D1() * dice::D1());
         break;
      case 10:
      case 11:
         m_tariffs = (unsigned char)(dice::D2() * 5);
         break;
      case 12:
      case 13:
         m_tariffs = (unsigned char)(dice::D2() * 10);
         break;
      case 14:
         m_tariffs = (unsigned char)(dice::D2() * 20);
         break;
      default:
         break;
   }
}

Civilization::Nation::Economy::Economy(std::ifstream& input)
{
   ReadData(input, m_importance);
   ReadData(input, m_resource);
   ReadData(input, m_labor);
   ReadData(input, m_infrastructure);
   ReadData(input, m_efficiency);
   ReadData(input, m_resource_units);
   ReadData(input, m_pcGWP);
   ReadData(input, m_WTN);
   ReadData(input, m_inequity);
   ReadData(input, m_development);
   ReadData(input, m_external);
   ReadData(input, m_class); // only on a class 8+
   ReadData(input, m_tariffs);
}

void Civilization::Nation::Economy::Save(std::ofstream& output) const
{
   WriteData(output, m_importance);
   WriteData(output, m_resource);
   WriteData(output, m_labor);
   WriteData(output, m_infrastructure);
   WriteData(output, m_efficiency);
   WriteData(output, m_resource_units);
   WriteData(output, m_pcGWP);
   WriteData(output, m_WTN);
   WriteData(output, m_inequity);
   WriteData(output, m_development);
   WriteData(output, m_external);
   WriteData(output, m_class); // only on a class 8+
   WriteData(output, m_tariffs);
}

void Civilization::Nation::Economy::GenProfile(TCHAR* buffer, int len) const
{
   swprintf(buffer, len, L"%d,%s%s%s%+d,%d,%g,%s,%d,%.2g,%s%s%d",
            m_importance,
            Body::eHex[m_resource],
            Body::eHex[m_labor],
            Body::eHex[m_infrastructure],
            m_efficiency,
            m_resource_units,
            m_pcGWP,
            Body::eHex[m_WTN],
            m_inequity,
            m_development,
            (m_external ? L"*" : L""),
            (m_class ? L"+" : L""), // only on a class 8+
            m_tariffs);
}

Civilization::Nation::Military::Military(Civilization* civ, Nation* nation)
{
   char gendm = 0;
   char mil = nation->m_culture->m_militancy;
   if (mil <= 2) {
      gendm -= 4;
   }
   else if (mil <= 5) {
      gendm -= 1;
   }
   else if (mil <= 8) {
      gendm += 1;
   }
   else if (mil <= 11) {
      gendm += 2;
   }
   else {
      gendm += 4;
   }
   unsigned char maxrel = 0;
   for (auto& n : nation->m_relationships) {
      maxrel = std::max(maxrel, n.second);
   }
   switch (maxrel) {
      case 6:
         gendm += 1;
         break;
      case 7:
         gendm += 2;
         break;
      case 8:
         gendm += 4;
         break;
      case 9:
         gendm += 8;
         break;
      default:
         break;
   }

   unsigned char atm = civ->m_body->AtmosphereNo();
   unsigned char hydro = civ->m_body->HydroNo();
   unsigned char pop = civ->m_pop;
   unsigned char ggov = civ->m_gov;
   unsigned char tech = nation->m_technology->m_high;
   unsigned char gov = nation->m_gov->m_gov_type;
   unsigned char law = nation->m_law->m_type;
   unsigned char expansion = nation->m_culture->m_expansionism;
   m_enforcement =(char)gendm+3;
   m_militia = (char)gendm+dice::D2()-4;
   m_army = (char)gendm + dice::D2()-4;
   m_wet_navy = (char)gendm + dice::D2()-4;
   m_air_force = (tech >= 4 ? (char)gendm + dice::D2()-4 : (char)(-20));
   m_system_defense = (tech >= 7 ? (char)gendm + dice::D2()-4 : (char)(-20));
   m_navy = (tech >= 8 ? (char)gendm + dice::D2()-4 : (char)(-20));
   m_marines = (tech >= 8 ? (char)gendm + dice::D2()-4 : (char)(-20));

   if (tech <= 8) {
      if (atm <= 1) {
         m_air_force -= 20;
      }
      else if (atm <= 3 || atm == 14) {
         m_air_force -= 8;
      }
      else if (atm <= 5) {
         m_air_force -= 2;
      }
   }
   if (hydro == 0) {
      m_wet_navy -= 20;
   }
   else if (hydro <= 3) {
      m_wet_navy -= 5;
   }
   else if (hydro == 8) {
      m_wet_navy += 2;
   }
   else if (hydro == 9) {
      m_wet_navy += 4;
   }
   else if (hydro == 10) {
      m_wet_navy += 8;
   }

   if (pop <= 3) {
      m_system_defense -= 6;
      m_navy -= 6;
      m_marines -= 4;
   }
   else if (pop <= 5) {
      m_system_defense -= 2;
      m_navy -= 3;
      m_marines -= 4;
   }
   else if (pop <= 6) {
      m_navy -= 3;
   }

   if (ggov == 7) {
      m_army += 4;
      m_wet_navy += 4;
      m_air_force += 4;
   }
   if (gov == 0) {
      m_enforcement -= 5;
      m_army -= 6;
   }
   else if (gov == 1) {
      m_militia -= 4;
   }
   else if (gov == 2) {
      m_militia += 2;
   }
   else if (gov == 6) {
      m_militia -= 6;
   }
   else if (gov == 10) {
      m_army += 4;
   }
   else if (gov == 11) {
      m_enforcement += 2;
      m_army += 4;
   }
   else if (gov >= 12) {
      m_army += 4;
   }

   if (law == 0) {
      m_enforcement -= 4;
   }
   else if (law == 1) {
      m_enforcement -= 2;
   }
   else if (law == 2) {
      m_enforcement -= 1;
   }
   else if (law >= 12) {
      m_enforcement += 4;
   }
   else if (law >= 9) {
      m_enforcement += 2;
   }
   m_militia -= law;

   switch (tech) {
      case 0:
         m_army += 4;
         m_wet_navy -= 8;
         m_air_force -= 20;
         m_system_defense -= 20;
         m_navy -= 20;
         m_marines -= 8;
         break;
      case 1:
         m_army += 4;
         m_air_force -= 20;
         m_system_defense -= 20;
         m_navy -= 20;
         m_marines -= 8;
         break;
      case 2:
         m_army += 4;
         m_air_force -= 20;
         m_system_defense -= 20;
         m_navy -= 20;
         m_marines -= 8;
         break;
      case 3:
         m_army += 4;
         m_air_force -= 10;
         m_system_defense -= 20;
         m_navy -= 20;
         m_marines -= 8;
         break;
      case 4:
         m_army += 4;
         m_system_defense -= 20;
         m_navy -= 20;
         m_marines -= 8;
         break;
      case 5:
         m_army += 4;
         m_system_defense -= 20;
         m_navy -= 20;
         m_marines -= 8;
         break;
      case 6:
         m_army += 4;
         m_system_defense -= 8;
         m_navy -= 12;
         m_marines -= 8;
         break;
      case 7:
         m_army += 4;
         m_system_defense -= 6;
         m_navy -= 8;
         m_marines -= 8;
         break;
      case 8:
         m_army -= 2;
         m_wet_navy -= 2;
         m_system_defense -= 2;
         m_navy -= 6;
         m_marines -= 8;
         break;
      case 9:
         m_army -= 2;
         m_wet_navy -= 2;
         break;
      case 10:
         m_army -= 2;
         m_wet_navy -= tech;
         m_air_force -= 4;
         break;
      case 11:
         m_army -= 2;
         m_wet_navy -= tech;
         m_air_force -= 4;
         break;
      case 12:
         m_army -= 2;
         m_wet_navy -= tech;
         m_air_force -= 4;
         break;
      case 13:
         m_army -= 2;
         m_wet_navy -= tech;
         m_air_force -= 6;
         break;
      case 14:
         m_army -= 2;
         m_wet_navy -= tech;
         m_air_force -= 6;
         break;
      case 15:
         m_army -= 2;
         m_wet_navy -= tech;
         m_air_force -= 6;
         break;
      case 16:
         m_army -= 2;
         m_wet_navy -= tech;
         m_air_force -= 6;
         break;
      case 17:
         m_army -= 2;
         m_wet_navy -= tech;
         m_air_force -= 6;
         break;
      default:
         break;
   }


   if (civ->m_pcr <= 2) {
      m_enforcement += 2;
      m_militia += 2;
   }
   else if (civ->m_pcr<=4) {
      m_enforcement += 2;
      m_militia += 1;
   }
   else if (civ->m_pcr >= 6) {
      m_militia -= 1;
   }

   switch (civ->m_port) {
      case StarPort::A:
         m_system_defense += 4;
         m_navy += 4;
         break;
      case StarPort::B:
         m_system_defense += 2;
         m_navy += 1;
         break;
      case StarPort::C:
         m_system_defense += 1;
         break;
      case StarPort::E:
         m_system_defense -= 2;
         m_navy -= 2;
         break;
      case StarPort::X:
         m_system_defense -= 8;
         m_navy -= 8;
         break;
   }

   if (civ->m_highport) {
      m_system_defense += 2;
      m_navy += 2;
   }
   if (civ->m_navy) {
      m_system_defense += 4;
      m_navy += 4;
      m_marines += 2;
   }
   if (civ->m_army) {
      m_army += 6;
      m_system_defense += 2;
      m_navy += 2;
      m_marines += 2;
   }

   if (expansion <= 5) {
      m_navy -= 2;
      m_marines -= 4;
   }
   else if (expansion >= 12) {
      m_navy += 4;
      m_marines += 2;
   }
   else if (expansion >= 9) {
      m_navy += 2;
      m_marines += 1;
   }

   // Risk
   // m_army+=2;
   // m_system_defense += 2;
   // m_navy +=2;
   // m_marines += 2;

   for (auto& f : nation->m_gov->m_factions) {
      if (f->m_relationship >= 6) {
         m_enforcement += 2;
         m_army += 2;
         break;
      }
   }



   m_enforcement = std::max((char)1, m_enforcement);
   if (m_militia >= 0) {
      m_militia = std::max((char)1, m_militia);
      m_army -= 2;
   }
   else {
      m_militia = 0;
   }
   if (m_army >= 0) {
      m_army = std::max((char)1, m_army);
   }
   else {
      m_army = 0;
   }
   if (m_wet_navy >= 0) {
      m_wet_navy = std::max((char)1, m_wet_navy);
   }
   else {
      m_wet_navy = 0;
   }
   if (m_air_force >= 0) {
      m_air_force = std::max((char)1, m_air_force);
   }
   else {
      m_air_force = 0;
   }
   if (m_system_defense >= 0) {
      m_system_defense = std::max((char)1, m_system_defense);
   }
   else {
      m_system_defense = 0;
      m_marines -= 6;
   }
   if (m_navy >= 0) {
      m_navy = std::max((char)1, m_navy);
   }
   else {
      m_navy = 0;
      m_marines -= 6;
   }
   if (m_marines >= 0) {
      m_marines = std::max((char)1, m_marines);
   }
   else {
      m_marines = 0;
   }
}

Civilization::Nation::Military::Military(std::ifstream& input)
{
   ReadData(input, m_enforcement);
   ReadData(input, m_militia);
   ReadData(input, m_army);
   ReadData(input, m_wet_navy);
   ReadData(input, m_air_force);
   ReadData(input, m_system_defense);
   ReadData(input, m_navy);
   ReadData(input, m_marines);
}

void Civilization::Nation::Military::Save(std::ofstream& output) const
{
   WriteData(output, m_enforcement);
   WriteData(output, m_militia);
   WriteData(output, m_army);
   WriteData(output, m_wet_navy);
   WriteData(output, m_air_force);
   WriteData(output, m_system_defense);
   WriteData(output, m_navy);
   WriteData(output, m_marines);
}

void Civilization::Nation::Military::GenProfile(TCHAR* buffer, int len) const
{
   swprintf(buffer, len, L"%s%s%s%s%s-%s%s%s",
            Body::eHex[m_enforcement],
            Body::eHex[m_militia],
            Body::eHex[m_army],
            Body::eHex[m_wet_navy],
            Body::eHex[m_air_force],
            Body::eHex[m_system_defense],
            Body::eHex[m_navy],
            Body::eHex[m_marines]
            );
}