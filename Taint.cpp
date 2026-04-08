#include "Taint.h"
#include "Terrestrial.h"
#include "Dice.h"
#include <vector>
#include <string>
#include <stdio.h>

static int taintType[] = {20, 25, 11, 16, 23, 16, 26, 11, 23, 25, 17};
Taint::Taint(Terrestrial* body, int count, int type)
{
	m_type = type;
	int atm = body->m_atmosphere;
	if (count == 0) { // check automatic first taint
		if (atm == 4 || atm == 7 || atm == 9) {
			int first = 0;
			if (body->m_o2 > 0.5f) {
				first = 17; // H
			}
			else if (body->m_o2 < 0.1f) {
				first = 20; // L
			}
			if (first != 0) {
				body->m_taints.push_back(new Taint(body, ++count, first));
			}
		}
	}
	int dm = -2;
	if (atm == 4) {
		dm -= 2;
	}
	else if (atm == 9) {
		dm += 2;
	}

	int roll = std::max(0, std::min(10, dm + dice::D2()));

	if (roll == 10 && count < 2) {
		body->m_taints.push_back(new Taint(body, ++count));
	}
	if (type == 0) {
		m_type = taintType[roll];
	}
	else {
		m_type = type;
	}

	m_severity = 0;
	m_persistence = 0;
	if (m_type == 17) { // H
		if (body->m_o2 < 0.6f) {
			m_severity = 2;
			dm = +4;
		}
		else if (body->m_o2 < 0.7f) {
			m_severity = 3;
			dm += 4;
		}
		else if (body->m_o2 < 0.8f) {
			m_severity = 8;
			dm += 6;
		}
		else {
			m_severity = 9;
			dm += 6;
		}
	}
	else if(m_type == 20) { // L
		if (body->m_o2 > 0.09f) {
			m_severity = 2;
			dm += 4;
		}
		else if (body->m_o2 > 0.08f) {
			m_severity = 3;
			dm += 4;
		}
		else if (body->m_o2 > 0.07f) {
			m_severity = 8;
			dm += 6;
		}
		else {
			m_severity = 9;
			dm += 6;
		}
	}
	else {
		int sdm = -3;
		if (atm == 12) { //C
			sdm += 6;
			dm += 6;
		}
		m_severity = std::max(1, std::min(9, dice::D2() + sdm));
	}
	m_persistence = std::max(2, std::min(9, dice::D2() + dm));
	swprintf_s(m_profile, 50, L"%s.%d.%d", Body::eHex[m_type], m_severity, m_persistence);
}
