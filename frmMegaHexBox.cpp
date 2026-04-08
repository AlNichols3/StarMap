#include "frmMegaHexBox.h"
#include "Body.h"
#include "MegaHex.h"
#include "SolarHex.h"
#include "SolarSystem.h"
#include "StarMapWindow.h"
#include "resource.h"
#include "frmStarProp.h"

static int currentMouseX;
static int currentMouseY;

void MegaHexX(int x) {
   currentMouseX = x;
}

void MegaHexY(int y) {
   currentMouseY = y;
}

INT_PTR CALLBACK MegaHexBox(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam)
{
   UNREFERENCED_PARAMETER(lParam);
   TCHAR label[100];
   StarMapWindow& smw = smw.GetInstance();
   static MegaHex* mhx = nullptr;
   switch (message) {
      case WM_INITDIALOG:
      {
         swprintf_s(label, 100, L"%03d%03d", currentMouseX, currentMouseY);
         SetDlgItemText(hDlg, IDC_MegaHex, label);
         int tag = 1000 * currentMouseX + currentMouseY;
         mhx = smw.region().mHexMap[tag];
         swprintf_s(label, 100, L"%g", mhx->Density());
         SetDlgItemText(hDlg, IDC_MegaHex_Density, label);
         // Add items to list.
         HWND hwndList = GetDlgItem(hDlg, IDC_MegaHexList);
         if (mhx != nullptr) {
            for (auto& m : mhx->hexMap) {
               SolarHex* hx = m.second;
               int l = m.first;
               swprintf_s(label, 100, L"%06d", l);
               int pos = (int)SendMessage(hwndList, LB_ADDSTRING, 0, (LPARAM)label);
               // Set the array index of the player as item data.
               // This enables us to retrieve the item from the array
               // even after the items are sorted by the list box.
               SendMessage(hwndList, LB_SETITEMDATA, pos, (LPARAM)hx);
            }
            // Set input focus to the list box.
            SetFocus(hwndList);
            return TRUE;
         }
         else {
            return FALSE;
         }
      }

      case WM_COMMAND:
         switch (LOWORD(wParam)) {
            case IDOK:
            {
               HWND hwndList = GetDlgItem(hDlg, IDC_MegaHexList);

               // Get selected index.
               int lbItem = (int)SendMessage(hwndList, LB_GETCURSEL, 0, 0);

               // Get item data.
               if (lbItem > -1) {
                  SolarHex* hx = (SolarHex*)SendMessage(hwndList, LB_GETITEMDATA, lbItem, 0);
                  StarPropX(hx->I());
                  StarPropY(hx->J());
                  HINSTANCE hinst = GetModuleHandle(NULL);
                  DialogBox(hinst, MAKEINTRESOURCE(IDD_STARPROPBOX), hDlg, StarProp);
               }
               EndDialog(hDlg, LOWORD(wParam));
               return TRUE;
            }
            case IDCANCEL:
               EndDialog(hDlg, LOWORD(wParam));
               return TRUE;

            case IDC_MegaHexList:
            {
               switch (HIWORD(wParam)) {
                  case LBN_SELCHANGE:
                  {
                     HWND hwndList = GetDlgItem(hDlg, IDC_MegaHexList);

                     // Get selected index.
                     int lbItem = (int)SendMessage(hwndList, LB_GETCURSEL, 0, 0);

                     // Get item data.
                     SolarHex* hx = (SolarHex*)SendMessage(hwndList, LB_GETITEMDATA, lbItem, 0);
                     SolarSystem* ss = hx->GetSolarSystem();
                     const Body* bb = ss->BestBody();

                     // Do something with the data from Roster[i]
                     TCHAR buff[MAX_PATH];
                     TCHAR buff2[MAX_PATH];
                     swprintf_s(buff, ARRAYSIZE(buff), L"Star count: %d", (int)ss->Stars());
                     SetDlgItemText(hDlg, IDC_HexDetail_Star, buff);

                     swprintf_s(buff, ARRAYSIZE(buff), L"Gas Giants: %d", ss->GasGiants());
                     SetDlgItemText(hDlg, IDC_HexDetail_GG, buff);

                     swprintf_s(buff, ARRAYSIZE(buff), L"Main:       %s", bb->Name());
                     SetDlgItemText(hDlg, IDC_HexDetail_MAIN_CODE, buff);

                     swprintf_s(buff, ARRAYSIZE(buff), L"Main UWP:   %s", bb->UWP());
                     SetDlgItemText(hDlg, IDC_HexDetail_MAIN_UWP, buff);

                     bb->GenValueProfile(buff2, ARRAYSIZE(buff2));
                     swprintf_s(buff, ARRAYSIZE(buff), L"Main Value: %s", buff2);
                     SetDlgItemText(hDlg, IDC_HexDetail_MAIN_VALUE, buff);
                     return TRUE;
                  }
               }
            }
               return TRUE;
         }
   }
   return FALSE;
}

