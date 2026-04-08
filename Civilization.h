#pragma once
#include "StarIO.h"
#include <map>
class Body;

enum CivInit : unsigned char {
   Normal,
   Sophont,
   Colony,
};

class Civilization : public StarIO
{
   friend Body;
   public:
      Civilization(CivInit init, Body *body);
      Civilization(Body* body, std::ifstream& input);
      ~Civilization() = default;

      // For the SxxxPGL-T numbers of the UWP
      char BasePopulation();
      char NativePopulation();
      char ColonyPopulation(const Body* parent);

      char BaseGovernment();
      char ColonyGovernment(const Body* parent);

      char BaseLaw();

      char BaseStarPort();
      char BaseSpacePort(const Body* parent);

      char BaseTechLevel(int techOffset);
      char SophontTechLevel(int techOffset);

      // More detailed
      void PopulationDetail();
      void GovernmentDetail();

      //
      void GenPopulationProfile(TCHAR* buffer, int len) const;

      void GenPortProfile(TCHAR* buffer, int len) const;

      int NumGovernments() const { return (int)m_nations.size(); }

      void GenRelationProfile(TCHAR* buffer, int len, int which) { m_nations[which]->GenRelationProfile(buffer, len); }

      void GenGovProfile(TCHAR* buffer, int len, int which) { m_nations[which]->GenGovProfile(buffer, len); }

      void GenLawProfile(TCHAR* buffer, int len, int which) { m_nations[which]->GenLawProfile(buffer, len); }

      void GenTechProfile(TCHAR* buffer, int len, int which) { m_nations[which]->GenTechProfile(buffer, len); }

      void GenCultureProfile(TCHAR* buffer, int len, int which) { m_nations[which]->GenCultureProfile(buffer, len); }

      void GenEconProfile(TCHAR* buffer, int len, int which) { m_nations[which]->GenEconProfile(buffer, len); }

      void GenMilitaryProfile(TCHAR* buffer, int len, int which) { m_nations[which]->GenMilitaryProfile(buffer, len); }


      // StarIO
      virtual void Save(std::ofstream& output) const override;

   private:
      class Nation : public StarIO
      {
         public:
            Nation(Civilization* civ, char gov, char law, char tech, char faction_no);
            Nation(Civilization* civ, std::ifstream& input);
            ~Nation() = default;
            void GenGovProfile(TCHAR* buffer, int len) const {
               m_gov->GenProfile(buffer, len);
            }

            void GenLawProfile(TCHAR* buffer, int len) const {
               m_law->GenProfile(buffer, len);
            }

            void GenTechProfile(TCHAR* buffer, int len) const {
               m_technology->GenProfile(buffer, len);
            }

            void GenCultureProfile(TCHAR* buffer, int len) const {
               m_culture->GenProfile(buffer, len);
            }

            void GenRelationProfile(TCHAR* buffer, int len);

            void GenEconProfile(TCHAR* buffer, int len) const {
               m_economy->GenProfile(buffer, len);
            }

            void GenMilitaryProfile(TCHAR* buffer, int len) const {
               m_military->GenProfile(buffer, len);
            }

            void Save(std::ofstream& output) const;

            //private:
            class Faction : public StarIO
            {
               public:
                  Faction(char num, char gov, char str, char rel) : m_num(num), m_type(gov), m_strength(str), m_relationship(rel) {}

                  Faction(std::ifstream& input);
                  ~Faction() = default;
                  void GenFactionProfile(TCHAR* buffer, int len);
                  void Save(std::ofstream& output) const;

                  //private:
                  unsigned char m_num; /// which faction
                  char m_type; /// govt type
                  char m_strength; /// faction strength
                  char m_relationship; /// relationship
            };
            class Government : public StarIO {
               public:
                  Government(Civilization* civ, char gov);
                  Government(std::ifstream& input);
                  ~Government() = default;
                  void Save(std::ofstream& output) const;
                  void GenProfile(TCHAR* buffer, int len) const;

                  char m_gov_type;
                  char m_gov_cent;
                  char m_gov_auth;
                  char m_gov_l_struct;
                  char m_gov_e_struct;
                  char m_gov_j_struct;
                  // government type
                  std::vector<Faction*> m_factions;
            };
            class Law : public StarIO
            {
               public:
                  Law(Civilization* civ, Nation * nation, char law);
                  Law(std::ifstream& input);
                  ~Law() = default;
                  void Save(std::ofstream& output) const;
                  void GenProfile(TCHAR* buffer, int len) const;

                  // private:
                  char m_type;
                  char m_system;  /// I, A, T
                  char m_other;
                  char m_uniformity;  /// P, T U
                  bool m_innocence;
                  bool m_death;

                  char m_weapon;
                  char m_economic;
                  char m_criminal;
                  char m_private;
                  char m_rights;
            };
            class Technology : public StarIO
            {
               public:
                  Technology(Civilization* civ, Nation* nation, char tech);
                  Technology(std::ifstream& input);
                  ~Technology() = default;
                  void Save(std::ofstream& output) const;
                  void GenProfile(TCHAR* buffer, int len) const;

                  // private:
                  char m_high;
                  char m_low;
                  char m_energy;
                  char m_electronics;
                  char m_manufacturing;
                  char m_medical;
                  char m_environment;
                  char m_transport_land;
                  char m_transport_water;
                  char m_transport_air;
                  char m_transport_space;
                  char m_military_personal;
                  char m_military_heavy;
                  char m_novelty;
            };
            class Culture : public StarIO
            {
               public:
                  Culture(Civilization * civ, Nation* nation);
                  Culture(std::ifstream& input);
                  ~Culture() = default;
                  void Save(std::ofstream& output) const;
                  void GenProfile(TCHAR* buffer, int len) const;

                  //private:
                  char m_diversity;
                  char m_xenophilia;
                  char m_uniqueness;
                  char m_symbology;
                  char m_cohesion;
                  char m_progressiveness;
                  char m_expansionism;
                  char m_militancy;
            };
            class Economy : public StarIO
            {
               public:
                  Economy(Civilization *civ, Nation *nation);
                  Economy(std::ifstream& input);
                  ~Economy() = default;
                  void Save(std::ofstream& output) const;
                  void GenProfile(TCHAR* buffer, int len) const;

                  char m_importance;
                  char m_resource;
                  char m_labor;
                  char m_infrastructure;
                  char m_efficiency;
                  int m_resource_units;
                  float m_pcGWP;
                  char m_WTN;
                  char m_inequity;
                  float m_development;
                  bool m_external;
                  bool m_class; // only on a class 8+
                  unsigned char m_tariffs;
            };
            class Military : public StarIO
            {
            public:
               Military(Civilization* civ, Nation* nation);
               Military(std::ifstream& input);
               ~Military() = default;
               void Save(std::ofstream& output) const;
               void GenProfile(TCHAR* buffer, int len) const;

               char m_enforcement;
               char m_militia;
               char m_army;
               char m_wet_navy;
               char m_air_force;
               char m_system_defense;
               char m_navy;
               char m_marines;
            };

            /// nation number
            unsigned char m_nation_num;
            // government
            Government* m_gov;
            // law
            Law* m_law;
            // tech
            Technology* m_technology;
            // culture
            Culture* m_culture;
            // economy
            Economy* m_economy;
            // military
            Military* m_military;

            // relationships - nation - relationship
            std::map<unsigned char, unsigned char> m_relationships;
      };
      const Body* m_body;
      char m_pop;
      char m_pop_digits; // use range 10-99, divide by 10
      char m_pcr;
      char m_urban; // use range 0-100
      char m_n_city;
      float m_urb_pop;
      float m_tmcp; /// Total Major City Population
      std::vector<float>m_city_pop;

      char m_gov;
      char m_law;
      std::vector<Nation*> m_nations;


      char m_tech;
      char m_tech_low = -1;

      char m_port;
      bool m_highport = false;
      bool m_downport = true;
      bool m_navy = false;
      bool m_scout = false;
      bool m_army = false;
      bool m_corsair = false;
      char m_p_import;
};

