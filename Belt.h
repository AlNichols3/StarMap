#pragma once
#include "Body.h"
class Belt : public Body
{
   public:
      Belt(const TCHAR* name, SolarSystem* ss, const TCHAR* des, OrbitCenter *orbit);
      ~Belt() = default;
      virtual void BaseSize(int size=-1);
      virtual void BaseAtmosphere();
      virtual void BaseHydro();
      virtual void BaseValue();

      virtual void GenSizeProfile(TCHAR* buffer, int len) const override;
      virtual void GenAtmProfile(TCHAR* buffer, int len) const override;
      virtual void GenHydroProfile(TCHAR* buffer, int len) const override;
      virtual void GenValueProfile(TCHAR* buffer, int len) const override;

      // StarIO
      virtual void Save(std::ofstream &output) const override;

      Belt(SolarSystem* ss, OrbitCenter* orbit, std::ifstream& input);
   private:
      // data size 4+7=11 (was 28)
      float m_spread = 0.f;
      unsigned short m_m_type = 0;
      unsigned short m_s_type = 0;
      unsigned short m_c_type = 0;
      unsigned short m_o_type = 0;
      unsigned short m_bulk = 0;
      unsigned short m_size1 = 0;
      unsigned short m_sizeS = 0;
};

