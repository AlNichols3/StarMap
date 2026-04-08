#include "frmNewDialog.h"
#include "StarMapWindow.h"
#include "resource.h"

// Message handler for new box.
INT_PTR CALLBACK NewDialog(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam)
{
   UNREFERENCED_PARAMETER(lParam);
   StarMapWindow& smw = StarMapWindow::GetInstance();
   TCHAR label[15];
   int type = smw.GetMapType();
   int low = LOWORD(wParam);
   int high = HIWORD(wParam);
   switch (message) {
      case WM_INITDIALOG:
         CheckRadioButton(hDlg, IDC_New_RB_SYSTEM, IDC_New_RB_UserDefined, IDC_New_RB_SYSTEM + type);
         swprintf_s(label, 15, L"%d", smw.XSize());
         SetDlgItemText(hDlg, IDC_UserDefinedX, label);
         swprintf_s(label, 15, L"%d", smw.YSize());
         SetDlgItemText(hDlg, IDC_UserDefinedY, label);
         CheckDlgButton(hDlg, IDC_NEW_CHK_GenMWPopulation, (smw.PopulateAll() ? BST_CHECKED : BST_UNCHECKED));
         return (INT_PTR)TRUE;

      case WM_COMMAND:
         if (LOWORD(wParam) == IDOK) {
            for (int i = 0; i < IDC_New_RB_UserDefined - IDC_New_RB_SYSTEM; ++i) {
               if (IsDlgButtonChecked(hDlg, IDC_New_RB_SYSTEM + i) == BST_CHECKED) {
                  smw.SetMapType(i);
               }
            }
            smw.PopulateAll(IsDlgButtonChecked(hDlg, IDC_NEW_CHK_GenMWPopulation) == BST_CHECKED);
            EndDialog(hDlg, LOWORD(wParam));
            smw.BuildRegion();
            return (INT_PTR)TRUE;
         }
         else if (LOWORD(wParam) == IDCANCEL) {
            EndDialog(hDlg, LOWORD(wParam));
            return (INT_PTR)TRUE;
         }
         else if (wParam >= IDC_New_RB_SYSTEM && wParam <= IDC_New_RB_UserDefined) {
            smw.SetMapType(LOWORD(wParam) - IDC_New_RB_SYSTEM);
            swprintf_s(label, 15, L"%d", smw.XSize());
            SetDlgItemText(hDlg, IDC_UserDefinedX, label);
            swprintf_s(label, 15, L"%d", smw.YSize());
            SetDlgItemText(hDlg, IDC_UserDefinedY, label);
         }
         break;
   }
   return (INT_PTR)FALSE;
}

