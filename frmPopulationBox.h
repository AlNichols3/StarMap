#pragma once
#include "Winheader.h"
class Body;

void PopulationBoxBody(const Body* body);

INT_PTR CALLBACK PopulationBox(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam);
