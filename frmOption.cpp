#include "frmOption.h"
#include "StarMapWindow.h"
#include "resource.h"

// Message handler for option box.
INT_PTR CALLBACK Option(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam)
{
   UNREFERENCED_PARAMETER(lParam);
   StarMapWindow& smw = smw.GetInstance();
   switch (message) {
      case WM_INITDIALOG:
         CheckRadioButton(hDlg, IDC_StarGG, IDC_AbsLumin, IDC_StarGG + smw.GetDisplayType());
         CheckDlgButton(hDlg, IDC_SHOW_MEGAHEX, (smw.ShowMegaHex() ? BST_CHECKED : BST_UNCHECKED));
         CheckDlgButton(hDlg, IDC_SELECT_MEGAHEX, (smw.SelectMegaHex() ? BST_CHECKED : BST_UNCHECKED));
         CheckDlgButton(hDlg, IDC_SHOW_SUPERHEX, (smw.ShowSuperHex() ? BST_CHECKED : BST_UNCHECKED));
         CheckDlgButton(hDlg, IDC_SELECT_SUPERHEX, (smw.SelectSuperHex() ? BST_CHECKED : BST_UNCHECKED));
         for (int j = 0; j < 6; ++j) {
            CheckDlgButton(hDlg, IDC_SHOW_JUMP1 + j, (smw.ShowJump(j) ? BST_CHECKED : BST_UNCHECKED));
         }
         return (INT_PTR)TRUE;

      case WM_COMMAND:
         if (LOWORD(wParam) == IDOK || LOWORD(wParam) == IDCANCEL) {
            if (IsDlgButtonChecked(hDlg, IDC_StarGG) == BST_CHECKED) {
               smw.SetDisplayType(0);
            }
            else if (IsDlgButtonChecked(hDlg, IDC_Refuel) == BST_CHECKED) {
               smw.SetDisplayType(1);
            }
            else if (IsDlgButtonChecked(hDlg, IDC_Value) == BST_CHECKED) {
               smw.SetDisplayType(2);
            }
            else if (IsDlgButtonChecked(hDlg, IDC_AbsLumin) == BST_CHECKED) {
               smw.SetDisplayType(3);
            }
            smw.ShowMegaHex(IsDlgButtonChecked(hDlg, IDC_SHOW_MEGAHEX) == BST_CHECKED);
            smw.SelectMegaHex(IsDlgButtonChecked(hDlg, IDC_SELECT_MEGAHEX) == BST_CHECKED);
            smw.ShowSuperHex(IsDlgButtonChecked(hDlg, IDC_SHOW_SUPERHEX) == BST_CHECKED);
            smw.SelectSuperHex(IsDlgButtonChecked(hDlg, IDC_SELECT_SUPERHEX) == BST_CHECKED);
            for (int j = 0; j < 6; ++j) {
               smw.ShowJump(j, IsDlgButtonChecked(hDlg, IDC_SHOW_JUMP1 + j) == BST_CHECKED);
            }
            EndDialog(hDlg, LOWORD(wParam));
            return (INT_PTR)TRUE;
         }
         break;
   }
   return (INT_PTR)FALSE;
}

