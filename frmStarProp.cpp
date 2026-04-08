#include "frmStarProp.h"
#include "Terrestrial.h"
#include "GasGiant.h"
#include "Planet.h"
#include "SolarHex.h"
#include "Star.h"
#include "StarMapWindow.h"
#include "Window.h"
#include "frmPopulationBox.h"
#include <unordered_map>
#include "resource.h"
#include <tchar.h>
#include <iostream>

static int currentMouseX;
static int currentMouseY;
static const Body* tBody = nullptr;

void StarPropX(int x) {
   currentMouseX = x;
}

void StarPropY(int y) {
   currentMouseY = y;
}

void DisplayStar(HWND hDlg, OrbitCenter* starOrbit)
{
   Star* star = starOrbit->OrbitalStar();
   TCHAR label[100];
   SetDlgItemText(hDlg, IDC_StarName, star->Name());
   SetDlgItemText(hDlg, IDC_StarDesignation, star->Designation());
   star->GenCharacteristics(label, 100);
   SetDlgItemText(hDlg, IDC_StarClass, label);
   swprintf_s(label, 100, L"%g K", star->Temperature());
   SetDlgItemText(hDlg, IDC_StarTemperature, label);
   swprintf_s(label, 100, L"%g Sol", star->Mass());
   SetDlgItemText(hDlg, IDC_StarMass, label);
   swprintf_s(label, 100, L"%g Sol", 2. * star->Radius());
   SetDlgItemText(hDlg, IDC_StarDiameter, label);
   swprintf_s(label, 100, L"%g Sol", star->Luminosity());
   SetDlgItemText(hDlg, IDC_StarLuminosity, label);
   swprintf_s(label, 100, L"%g GY", star->Age());
   SetDlgItemText(hDlg, IDC_StarAge, label);
   swprintf_s(label, 100, L"%g GY", star->Lifetime());
   SetDlgItemText(hDlg, IDC_StarLifetime, label);
   swprintf_s(label, 100, L"%g", starOrbit->OrbitNo());
   SetDlgItemText(hDlg, IDC_StarOrbit, label);
   swprintf_s(label, 100, L"%g", starOrbit->Eccentricity());
   SetDlgItemText(hDlg, IDC_StarOrbEcc, label);
   swprintf_s(label, 100, L"%g AU", starOrbit->RadiusAU());
   SetDlgItemText(hDlg, IDC_StarOrbRad, label);
   swprintf_s(label, 100, L"%g Y", starOrbit->Period());
   SetDlgItemText(hDlg, IDC_StarOrbPeriod, label);
   swprintf_s(label, 100, L"%d", (int)star->Satellites());
   SetDlgItemText(hDlg, IDC_StarBodyCount, label);
   SetDlgItemText(hDlg, IDC_Text_PlanetCount, label);
}

void DisplayPlanet(HWND hDlg, const Body* planet)
{
   TCHAR label[100];
   const Planet* p = nullptr;
   HWND ShowPlanetCiv = GetDlgItem(hDlg, IDC_DisplayPlanetCiv);
   if (planet != nullptr) {
      switch (planet->BType()) {
         case BTGas:
            p = dynamic_cast<const Planet*>(dynamic_cast<const GasGiant*>(planet));
            break;
         case BTRock:
            p = dynamic_cast<const Planet*>(dynamic_cast<const Terrestrial*>(planet));
            break;
      }
      SetDlgItemText(hDlg, IDC_PlanetName, planet->Name());
      SetDlgItemText(hDlg, IDC_PlanetDesignation, planet->Designation());

      planet->GenCharacteristics(label, 100);
      SetDlgItemText(hDlg, IDC_PlanetType, label);

      SetDlgItemText(hDlg, IDC_PlanetUWP, planet->UWP());
      if (planet->BType() == BTBelt) {
         SetDlgItemText(hDlg, IDC_Text_PlanetSizeProfile, L"S-MSDO-BR1S:");
      }
      else {
         SetDlgItemText(hDlg, IDC_Text_PlanetSizeProfile, L"S-D-DGM:");
      }
      planet->GenSizeProfile(label, 100);
      SetDlgItemText(hDlg, IDC_PlanetSizeProfile, label);

      planet->GenAtmProfile(label, 100);
      SetDlgItemText(hDlg, IDC_PlanetAtmProfile, label);

      planet->GenHydroProfile(label, 100);
      SetDlgItemText(hDlg, IDC_PlanetHydroProfile, label);

      planet->GenTempProfile(label, 100);
      SetDlgItemText(hDlg, IDC_PlanetTemperature, label);

      if (p != nullptr) {
         SetDlgItemText(hDlg, IDC_PlanetDayProfile, p->DayProfile());
      }
      else {
         SetDlgItemText(hDlg, IDC_PlanetDayProfile, L"");
      }

      if (planet->BType() == BTRock) {
         const Terrestrial* rock = dynamic_cast<const Terrestrial*>(planet);
         rock->GenBioProfile(label, 100);
         SetDlgItemText(hDlg, IDC_PlanetBiology, label);
         if (rock->Sophont()) {
            ShowWindow(ShowPlanetCiv, SW_SHOW);
         }
         else if (rock->PopulationNo() > 0) {
             ShowWindow(ShowPlanetCiv, SW_SHOW);
         }
         else {
            ShowWindow(ShowPlanetCiv, SW_HIDE);
         }
      }
      else if (planet->PopulationNo() > 0) {
          ShowWindow(ShowPlanetCiv, SW_SHOW);
      }
      else {
         SetDlgItemText(hDlg, IDC_PlanetBiology, L"");
         ShowWindow(ShowPlanetCiv, SW_HIDE);
      }
      planet->GenValueProfile(label, 100);
      SetDlgItemText(hDlg, IDC_PlanetValue, label);

      swprintf_s(label, 100, L"%g", planet->OrbitNo());
      SetDlgItemText(hDlg, IDC_PlanetOrbit, label);
      swprintf_s(label, 100, L"%g", planet->Eccentricity());
      SetDlgItemText(hDlg, IDC_PlanetOrbEcc, label);
      swprintf_s(label, 100, L"%g AU", planet->OrbRad());
      SetDlgItemText(hDlg, IDC_PlanetOrbRad, label);
      swprintf_s(label, 100, L"%g Y", planet->Period());
      SetDlgItemText(hDlg, IDC_PlanetOrbPeriod, label);
      swprintf_s(label, 100, L"%d", (int)planet->Satellites());
      SetDlgItemText(hDlg, IDC_PlanetMoonCount, label);
      SetDlgItemText(hDlg, IDC_Text_MoonCount, label);
   }
   else {
      SetDlgItemText(hDlg, IDC_PlanetName, L"");
      SetDlgItemText(hDlg, IDC_PlanetDesignation, L"");
      SetDlgItemText(hDlg, IDC_PlanetType, L"");

      SetDlgItemText(hDlg, IDC_PlanetUWP, L"");
      SetDlgItemText(hDlg, IDC_Text_PlanetSizeProfile, L"");
      SetDlgItemText(hDlg, IDC_PlanetSizeProfile, L"");

      SetDlgItemText(hDlg, IDC_PlanetAtmProfile, L"");

      SetDlgItemText(hDlg, IDC_PlanetHydroProfile, L"");

      SetDlgItemText(hDlg, IDC_PlanetTemperature, L"");

      SetDlgItemText(hDlg, IDC_PlanetDayProfile, L"");

      SetDlgItemText(hDlg, IDC_PlanetBiology, L"");
      SetDlgItemText(hDlg, IDC_PlanetValue, L"");

      SetDlgItemText(hDlg, IDC_PlanetOrbit, L"");
      SetDlgItemText(hDlg, IDC_PlanetOrbEcc, L"");
      SetDlgItemText(hDlg, IDC_PlanetOrbRad, L"");
      SetDlgItemText(hDlg, IDC_PlanetOrbPeriod, L"");
      SetDlgItemText(hDlg, IDC_PlanetMoonCount, L"");
      SetDlgItemText(hDlg, IDC_Text_MoonCount, L"");
      ShowWindow(ShowPlanetCiv, SW_HIDE);
   }
}

void DisplayMoon(HWND hDlg, const Body* moon)
{
   TCHAR label[100];
   const Planet* p = nullptr;
   HWND ShowMoonCiv = GetDlgItem(hDlg, IDC_DisplayMoonCiv);
   if (moon != nullptr) {
      switch (moon->BType()) {
         case BTGas:
            p = dynamic_cast<const Planet*>(dynamic_cast<const GasGiant*>(moon));
            break;
         case BTRock:
            p = dynamic_cast<const Planet*>(dynamic_cast<const Terrestrial*>(moon));
            break;
      }
      SetDlgItemText(hDlg, IDC_MoonName, moon->Name());
      SetDlgItemText(hDlg, IDC_MoonDesignation, moon->Designation());
      moon->GenCharacteristics(label, 100);
      SetDlgItemText(hDlg, IDC_MoonType, label);
      SetDlgItemText(hDlg, IDC_MoonUWP, moon->UWP());
      if (moon->BType() == BTBelt) {
         SetDlgItemText(hDlg, IDC_Text_MoonSizeProfile, L"Spread:");
      }
      else {
         SetDlgItemText(hDlg, IDC_Text_MoonSizeProfile, L"S-D-DGM:");
      }
      moon->GenSizeProfile(label, 100);
      SetDlgItemText(hDlg, IDC_MoonSizeProfile, label);

      moon->GenAtmProfile(label, 100);
      SetDlgItemText(hDlg, IDC_MoonAtmProfile, label);

      moon->GenHydroProfile(label, 100);
      SetDlgItemText(hDlg, IDC_MoonHydroProfile, label);

      moon->GenTempProfile(label, 100);
      SetDlgItemText(hDlg, IDC_MoonTemperature, label);

      if (p != nullptr) {
         SetDlgItemText(hDlg, IDC_MoonDayProfile, p->DayProfile());
      }
      else {
         SetDlgItemText(hDlg, IDC_MoonDayProfile, L"");
      }
      if (moon->BType() == BTRock) {
         const Terrestrial* rock = dynamic_cast<const Terrestrial*>(moon);
         if (rock != nullptr) {
            rock->GenBioProfile(label, 100);
            SetDlgItemText(hDlg, IDC_MoonBiology, label);
            if (rock->Sophont()) {
               ShowWindow(ShowMoonCiv, SW_SHOW);
            }
            else if (rock->PopulationNo() > 0) {
                ShowWindow(ShowMoonCiv, SW_SHOW);
            }
            else {
               ShowWindow(ShowMoonCiv, SW_HIDE);
            }
         }
      }
      else if (moon->PopulationNo() > 0) {
          ShowWindow(ShowMoonCiv, SW_SHOW);
      }
      else {
         SetDlgItemText(hDlg, IDC_MoonBiology, L"");
         ShowWindow(ShowMoonCiv, SW_HIDE);
      }
      moon->GenValueProfile(label, 100);
      SetDlgItemText(hDlg, IDC_MoonValue, label);

      swprintf_s(label, 100, L"%g", moon->OrbitNo());
      SetDlgItemText(hDlg, IDC_MoonOrbit, label);
      swprintf_s(label, 100, L"%g", moon->Eccentricity());
      SetDlgItemText(hDlg, IDC_MoonOrbEcc, label);
      swprintf_s(label, 100, L"%g pd", moon->OrbRadPD());
      SetDlgItemText(hDlg, IDC_MoonOrbRad, label);
      swprintf_s(label, 100, L"%g hr", moon->PeriodHr());
      SetDlgItemText(hDlg, IDC_MoonOrbPeriod, label);
   }
   else {
      SetDlgItemText(hDlg, IDC_MoonName, L"");
      SetDlgItemText(hDlg, IDC_MoonDesignation, L"");
      SetDlgItemText(hDlg, IDC_MoonType, L"");
      SetDlgItemText(hDlg, IDC_MoonUWP, L"");
      SetDlgItemText(hDlg, IDC_Text_MoonSizeProfile, L"");
      SetDlgItemText(hDlg, IDC_MoonSizeProfile, L"");
      SetDlgItemText(hDlg, IDC_MoonAtmProfile, L"");
      SetDlgItemText(hDlg, IDC_MoonHydroProfile, L"");
      SetDlgItemText(hDlg, IDC_MoonTemperature, L"");
      SetDlgItemText(hDlg, IDC_MoonDayProfile, L"");
      SetDlgItemText(hDlg, IDC_MoonBiology, L"");
      SetDlgItemText(hDlg, IDC_MoonValue, L"");
      SetDlgItemText(hDlg, IDC_MoonOrbit, L"");
      SetDlgItemText(hDlg, IDC_MoonOrbEcc, L"");
      SetDlgItemText(hDlg, IDC_MoonOrbRad, L"");
      SetDlgItemText(hDlg, IDC_MoonOrbPeriod, L"");
      ShowWindow(ShowMoonCiv, SW_HIDE);
   }
}

// Message handler for Star Prop box.
INT_PTR CALLBACK StarProp(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam)
{
   UNREFERENCED_PARAMETER(lParam);
   TCHAR label[100];
   static SolarHex* hx = nullptr;
   static SolarSystem* system = nullptr;
   StarMapWindow& smw = smw.GetInstance();
   switch (message) {
      case WM_INITDIALOG:
      {
         TCHAR buff[MAX_PATH];
         swprintf_s(label, 100, L"%03d%03d", currentMouseX, currentMouseY);
         SetDlgItemText(hDlg, IDC_StarLocation, label);
         SetDlgItemText(hDlg, IDC_SystemValue, L"");
         SetDlgItemText(hDlg, IDC_TradeCodes, L"");
         int tag = 1000 * currentMouseX + currentMouseY;
         hx = smw.region().hexMap[tag];
         if (hx != nullptr && (system = hx->GetSolarSystem()) != nullptr) {
            swprintf_s(label, 100, L"%s%s%s", Body::eHex[system->Habitability()], Body::eHex[system->Resources()], Body::eHex[system->Biology()]);
            SetDlgItemText(hDlg, IDC_SystemValue, label);
            HWND hwndList = GetDlgItem(hDlg, IDC_SolarValueable);
            for (auto& b : system->valuedBodies) {
               b->GenValueProfile(buff, MAX_PATH);
               swprintf_s(label, 100, L"%-25s%-30s%15s", b->Name(), buff, b->UWP());
               int pos = (int)SendMessage(hwndList, LB_ADDSTRING, 0, (LPARAM)label);
               // Set the array index of the player as item data.
               // This enables us to retrieve the item from the array
               // even after the items are sorted by the list box.
               SendMessage(hwndList, LB_SETITEMDATA, pos, (LPARAM)b);
            }
            swprintf_s(label, 100, L"%d Valuable:", (int)system->valuedBodies.size());
            SetDlgItemText(hDlg, IDC_ValuableCount, label);
            int numSophont = system->NumSophont();
            if (numSophont > 0) {
               swprintf_s(label, 100, L"%d Sophont:", numSophont);
               SetDlgItemText(hDlg, IDC_SophontCount, label);
            }
            else {
               SetDlgItemText(hDlg, IDC_SophontCount, L"");
            }
            Star* star = system->GetStar(0);
            const Body* best = system->BestBody();
            SetDlgItemText(hDlg, IDC_MainWorld, best->Name());
            best->GenValueProfile(buff, MAX_PATH);
            SetDlgItemText(hDlg, IDC_MainWorldValue, buff);
            SetDlgItemText(hDlg, IDC_MainWorldUWP, best->UWP());
            SetDlgItemText(hDlg, IDC_TradeCodes, best->TradeCodeString());
            swprintf_s(label, 100, L"%d", (int)system->Stars());
            SetDlgItemText(hDlg, IDC_StarCount, label);
            swprintf_s(label, 100, L"%d", 1);
            SetDlgItemText(hDlg, IDC_Text_StarSpinner, label);
            SetDlgItemText(hDlg, IDC_Text_PlanetSpinner, label);
            SetDlgItemText(hDlg, IDC_Text_MoonSpinner, label);
            //DisplayStar(hDlg, star);
         }
         else {
            system = nullptr;
         }
         return (INT_PTR)TRUE;
      }
      case WM_COMMAND:
         switch (LOWORD(wParam)) {
            // Star Spinner
            case IDC_Text_StarSpinner:
               if (HIWORD(wParam) == EN_CHANGE) {
                  if (hx != nullptr && system != nullptr) {
                     GetDlgItemText(hDlg, IDC_Text_StarSpinner, label, 100);
                     std::wstring temp = label;
                     int ss;
                     try {
                        ss = std::stoi(temp);
                     }
                     catch (std::exception&) {
                        ss = 1;
                     }
                     if (ss > system->Stars()) {
                        swprintf_s(label, 100, L"%d", 1);
                        SetDlgItemText(hDlg, IDC_Text_StarSpinner, label);
                     }
                     else if (ss < 1) {
                        swprintf_s(label, 100, L"%d", (int)system->Stars());
                        SetDlgItemText(hDlg, IDC_Text_StarSpinner, label);
                     }
                     else {
                        DisplayStar(hDlg, system->GetStarOrbit(ss - 1));
                        swprintf_s(label, 100, L"%d", 1);
                        SetDlgItemText(hDlg, IDC_Text_PlanetSpinner, label);
                        SetDlgItemText(hDlg, IDC_Text_MoonSpinner, label);
                     }
                  }
               }
               break;
            case IDC_Text_PlanetSpinner:
               // Planet Spinner
               if (HIWORD(wParam) == EN_CHANGE) {
                  if (hx != nullptr && system != nullptr) {
                     GetDlgItemText(hDlg, IDC_Text_StarSpinner, label, 100);
                     std::wstring temp = label;
                     int ss;
                     try {
                        ss = std::stoi(temp);
                     }
                     catch (std::exception&) {
                        ss = 1;
                     }
                     Star* star = static_cast<Star*>(system->GetStar(ss - 1));
                     GetDlgItemText(hDlg, IDC_Text_PlanetSpinner, label, 100);
                     temp = label;
                     int pp;
                     try {
                        pp = std::stoi(temp);
                     }
                     catch (std::exception&) {
                        pp = 1;
                     }
                     if (pp == 0 && star->Satellites() == 0) {
                        // do nothing
                        DisplayPlanet(hDlg, nullptr);
                        DisplayMoon(hDlg, nullptr);
                     }
                     else {
                        if (star->Satellites() > 0) {
                           if (pp > star->Satellites()) {
                              swprintf_s(label, 100, L"%d", 1);
                              SetDlgItemText(hDlg, IDC_Text_PlanetSpinner, label);
                           }
                           else if (pp < 1) {
                              swprintf_s(label, 100, L"%d", (int)star->Satellites());
                              SetDlgItemText(hDlg, IDC_Text_PlanetSpinner, label);
                           }
                           else {
                              const Body* body = star->Satellite(pp - 1);
                              DisplayPlanet(hDlg, body);
                              swprintf_s(label, 100, L"%d", 1);
                              SetDlgItemText(hDlg, IDC_Text_MoonSpinner, label);
                           }
                        }
                        else {
                           swprintf_s(label, 100, L"%d", (int)star->Satellites());
                           SetDlgItemText(hDlg, IDC_Text_PlanetSpinner, label);
                        }
                     }
                  }
               }
               break;
            case IDC_Text_MoonSpinner:
               // Moon Spinner
               if (HIWORD(wParam) == EN_CHANGE) {
                  if (hx != nullptr && system != nullptr) {
                     GetDlgItemText(hDlg, IDC_Text_StarSpinner, label, 100);
                     std::wstring temp = label;
                     int ss;
                     try {
                        ss = std::stoi(temp);
                     }
                     catch (std::exception&) {
                        ss = 1;
                     }
                     Star* star = static_cast<Star*>(system->GetStar(ss - 1));
                     GetDlgItemText(hDlg, IDC_Text_PlanetSpinner, label, 100);
                     temp = label;
                     int pp;
                     try {
                        pp = std::stoi(temp);
                     }
                     catch (std::exception&) {
                        pp = 1;
                     }
                     if (star->Satellites() > 0) {
                        GetDlgItemText(hDlg, IDC_Text_MoonSpinner, label, 100);
                        temp = label;
                        int mm;
                        try {
                           mm = std::stoi(temp);
                        }
                        catch (std::exception&) {
                           mm = 1;
                        }
                        const Body* body = star->Satellite(pp - 1);
                        if (mm == 0 && body->Satellites() == 0) {
                           // do nothing
                           DisplayMoon(hDlg, nullptr);
                        }
                        else {
                           if (body->Satellites() > 0) {
                              if (mm > body->Satellites()) {
                                 swprintf_s(label, 100, L"%d", 1);
                                 SetDlgItemText(hDlg, IDC_Text_MoonSpinner, label);
                              }
                              else if (mm < 1) {
                                 swprintf_s(label, 100, L"%d", (int)body->Satellites());
                                 SetDlgItemText(hDlg, IDC_Text_MoonSpinner, label);
                              }
                              else {
                                 const Body* moon = body->Satellite(mm - 1);
                                 DisplayMoon(hDlg, moon);
                              }
                           }
                           else {
                              swprintf_s(label, 100, L"%d", (int)body->Satellites());
                              SetDlgItemText(hDlg, IDC_Text_MoonSpinner, label);
                           }
                        }
                     }
                  }
               }
               break;
            case IDC_SolarValueable:
               if (HIWORD(wParam) == LBN_SELCHANGE) {
                  HWND hwndList = GetDlgItem(hDlg, IDC_SolarValueable);

                  // Get selected index.
                  int lbItem = (int)SendMessage(hwndList, LB_GETCURSEL, 0, 0);

                  // Get item data.
                  Body* b = (Body*)SendMessage(hwndList, LB_GETITEMDATA, lbItem, 0);
                  // Determine the type of body, and set the appropriate displays
                  const Body* prim = b->Primary();
                  const Star* star = nullptr;
                  const Body* planet = nullptr;
                  const Body* moon = nullptr;
                  int s = -1;
                  int p = -1;
                  int m = -1;
                  if (prim->BType() == BTStar) {
                     // orbits a star - just a planet
                     star = (Star*)prim;
                     planet = b;
                  }
                  else {
                     // orbits a planet - thus a moon
                     star = (Star*)prim->Primary();
                     planet = prim;
                     moon = b;
                  }
                  for (int i = 0; i < system->Stars(); ++i) {
                     if (star == system->GetStar(i)) {
                        s = i + 1;
                        swprintf_s(label, 100, L"%d", s);
                        SetDlgItemText(hDlg, IDC_Text_StarSpinner, label);
                        continue;
                     }
                  }

                  for (int i = 0; i < star->Satellites(); ++i) {
                     if (planet == star->Satellite(i)) {
                        p = i + 1;
                        swprintf_s(label, 100, L"%d", p);
                        SetDlgItemText(hDlg, IDC_Text_PlanetSpinner, label);
                        continue;
                     }
                  }

                  for (int i = 0; i < planet->Satellites(); ++i) {
                     if (moon == planet->Satellite(i)) {
                        m = i + 1;
                        swprintf_s(label, 100, L"%d", m);
                        SetDlgItemText(hDlg, IDC_Text_MoonSpinner, label);
                        continue;
                     }
                  }
               }
               break;
            case IDC_DisplayPlanetCiv:
               if (hx != nullptr && system != nullptr) {
                  GetDlgItemText(hDlg, IDC_Text_StarSpinner, label, 100);
                  std::wstring temp = label;
                  int ss;
                  try {
                     ss = std::stoi(temp);
                  }
                  catch (std::exception&) {
                     ss = 1;
                  }
                  Star* star = static_cast<Star*>(system->GetStar(ss - 1));
                  GetDlgItemText(hDlg, IDC_Text_PlanetSpinner, label, 100);
                  temp = label;
                  int pp;
                  try {
                     pp = std::stoi(temp);
                  }
                  catch (std::exception&) {
                     pp = 1;
                  }
                  if (star->Satellites() > 0) {
                     if (pp > 0 && pp <= star->Satellites()) {
                        PopulationBoxBody(star->Satellite(pp - 1));
                        HINSTANCE hinst = GetModuleHandle(NULL);
                        DialogBox(hinst, MAKEINTRESOURCE(IDD_PopulationDialog), hDlg, PopulationBox);
                     }
                  }
               }
               break;
            case IDC_DisplayMoonCiv:
               if (hx != nullptr && system != nullptr) {
                  GetDlgItemText(hDlg, IDC_Text_StarSpinner, label, 100);
                  std::wstring temp = label;
                  int ss;
                  try {
                     ss = std::stoi(temp);
                  }
                  catch (std::exception&) {
                     ss = 1;
                  }
                  Star* star = static_cast<Star*>(system->GetStar(ss - 1));
                  GetDlgItemText(hDlg, IDC_Text_PlanetSpinner, label, 100);
                  temp = label;
                  int pp;
                  try {
                     pp = std::stoi(temp);
                  }
                  catch (std::exception&) {
                     pp = 1;
                  }
                  if (star->Satellites() > 0) {
                     GetDlgItemText(hDlg, IDC_Text_MoonSpinner, label, 100);
                     temp = label;
                     int mm;
                     try {
                        mm = std::stoi(temp);
                     }
                     catch (std::exception&) {
                        mm = 1;
                     }
                     const Body* body = star->Satellite(pp - 1);
                     if (body->Satellites() > 0) {
                        if (mm > 0 && mm <= body->Satellites()) {
                           PopulationBoxBody(body->Satellite(mm - 1));
                           HINSTANCE hinst = GetModuleHandle(NULL);
                           DialogBox(hinst, MAKEINTRESOURCE(IDD_PopulationDialog), hDlg, PopulationBox);
                        }
                     }
                  }
               }
               break;
            case IDOK:
            {
               swprintf_s(label, 100, L"%03d%03d", currentMouseX, currentMouseY);
               int tag = 1000 * currentMouseX + currentMouseY;
               hx = smw.region().hexMap[tag];
               if (hx != nullptr && hx->GetSolarSystem() != nullptr) {
                  TCHAR lpString[100];
                  GetDlgItemText(hDlg, IDC_StarName, lpString, 100);
                  hx->GetSolarSystem()->Primary()->Name(lpString);
               }
               EndDialog(hDlg, LOWORD(wParam));
               return (INT_PTR)TRUE;
            }
            break;
            case IDCANCEL:
               EndDialog(hDlg, LOWORD(wParam));
               return (INT_PTR)TRUE;
               break;
            default:
               break;
         }
   }
   return (INT_PTR)FALSE;
}

