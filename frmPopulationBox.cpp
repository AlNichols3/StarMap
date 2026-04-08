#include "frmPopulationBox.h"
#include "Body.h"
#include "StarMapWindow.h"
#include "resource.h"
#include <string>

static const Body* tBody;
static int govNo = 1;

void PopulationBoxBody(const Body* body) {
   tBody = body;
}

INT_PTR CALLBACK PopulationBox(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam)
{
   UNREFERENCED_PARAMETER(lParam);
   TCHAR label[100];
   StarMapWindow& smw = smw.GetInstance();
   switch (message) {
      case WM_INITDIALOG:
      {
         swprintf_s(label, 100, L"Civilization Properties for %s", tBody->Name());
         SetDlgItemText(hDlg, IDC_CivIdentifier, label);
         tBody->GenPortProfile(label, 100);
         SetDlgItemText(hDlg, IDC_StarPort, label);
         tBody->GenPopulationProfile(label, 100);
         SetDlgItemText(hDlg, IDC_Population, label);
         swprintf_s(label, 100, L"%d", tBody->NumGovernments());
         SetDlgItemText(hDlg, IDC_GovCount, label);
         govNo = 1;
         swprintf_s(label, 100, L"%d", govNo);
         SetDlgItemText(hDlg, IDC_Text_GovSpinner, label);
         // Add items to list.

         return TRUE;
      }

      case WM_COMMAND:
         switch (LOWORD(wParam)) {
            case IDOK:
            case IDCANCEL:
               EndDialog(hDlg, LOWORD(wParam));
               return TRUE;
            case IDC_Text_GovSpinner:
               if (HIWORD(wParam) == EN_CHANGE) {
                  GetDlgItemText(hDlg, IDC_Text_GovSpinner, label, 100);
                  std::wstring temp = label;
                  try {
                     govNo = std::stoi(temp);
                  }
                  catch (std::exception&) {
                     govNo = 1;
                  }
                  if (govNo > tBody->NumGovernments()) {
                     swprintf_s(label, 100, L"%d", 1);
                     SetDlgItemText(hDlg, IDC_Text_GovSpinner, label);
                  }
                  else if (govNo < 1) {
                     swprintf_s(label, 100, L"%d", tBody->NumGovernments());
                     SetDlgItemText(hDlg, IDC_Text_GovSpinner, label);
                  }
                  else {
                     tBody->GenRelationProfile(label, 100, govNo - 1);
                     SetDlgItemText(hDlg, IDC_FactionRel, label);
                     tBody->GenGovProfile(label, 100, govNo - 1);
                     SetDlgItemText(hDlg, IDC_Government, label);
                     tBody->GenLawProfile(label, 100, govNo - 1);
                     SetDlgItemText(hDlg, IDC_Law, label);
                     tBody->GenTechProfile(label, 100, govNo - 1);
                     SetDlgItemText(hDlg, IDC_TechLevel, label);
                     tBody->GenCultureProfile(label, 100, govNo - 1);
                     SetDlgItemText(hDlg, IDC_Culture, label);
                     tBody->GenEconomyProfile(label, 100, govNo - 1);
                     SetDlgItemText(hDlg, IDC_Economy, label);
                     tBody->GenMilitaryProfile(label, 100, govNo - 1);
                     SetDlgItemText(hDlg, IDC_Military, label);
                  }
               }
               break;
         }
   }
   return FALSE;
}

