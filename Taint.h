#pragma once
#include "Winheader.h"
class Terrestrial;
class Taint
{
public:
	Taint(Terrestrial* body, int count = 0, int type = 0);
	~Taint() = default;
	const TCHAR* Profile() const { return m_profile; }
	int m_type;
	int m_severity;
	int m_persistence;
private:
	TCHAR m_profile[50];
};

