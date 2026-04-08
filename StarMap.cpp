// StarMap.cpp : Defines the entry point for the application.
//
#include "Winheader.h"
#include "framework.h"
#include "StarMap.h"
#include "Window.h"
#include "StarMapWindow.h"
#include "resource.h"

#define MAX_LOADSTRING 100

// Global Variables:
HINSTANCE hInst;                                // current instance
WCHAR szTitle[MAX_LOADSTRING];                  // The title bar text
WCHAR szWindowClass[MAX_LOADSTRING];            // the main window class name

// Forward declarations of functions included in this code module:
LRESULT CALLBACK    WndProc(HWND, UINT, WPARAM, LPARAM);

int APIENTRY wWinMain(_In_ HINSTANCE hInstance,
                      _In_opt_ HINSTANCE hPrevInstance,
                      _In_ LPWSTR    lpCmdLine,
                      _In_ int       nCmdShow)
{
   UNREFERENCED_PARAMETER(hPrevInstance);
   UNREFERENCED_PARAMETER(lpCmdLine);

   // TODO: Place code here.
   LoadStringW(hInstance, IDS_APP_TITLE, szTitle, MAX_LOADSTRING);
   Window win(800, 600, szTitle);
   HACCEL hAccelTable = LoadAccelerators(hInstance, MAKEINTRESOURCE(IDC_STARMAP));

   MSG msg;

   // Main message loop:
   while (GetMessage(&msg, nullptr, 0, 0)) {
      if (!TranslateAccelerator(msg.hwnd, hAccelTable, &msg)) {
         TranslateMessage(&msg);
         DispatchMessage(&msg);
      }
   }

   return (int) msg.wParam;
}

// Message handler for about box.
INT_PTR CALLBACK About(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam)
{
   UNREFERENCED_PARAMETER(lParam);
   switch (message) {
      case WM_INITDIALOG:
         return (INT_PTR)TRUE;

      case WM_COMMAND:
         if (LOWORD(wParam) == IDOK || LOWORD(wParam) == IDCANCEL) {
            EndDialog(hDlg, LOWORD(wParam));
            return (INT_PTR)TRUE;
         }
         break;
   }
   return (INT_PTR)FALSE;
}

void SaveFileAs(HWND hDlg)
{
   OPENFILENAME ofn;        // common dialog box structure
   WCHAR szFile[260];        // buffer for file name
   StarMapWindow& smw = StarMapWindow::GetInstance();

   // Initialize OPENFILENAME
   ZeroMemory(&ofn, sizeof(ofn));
   ofn.lStructSize = sizeof(ofn);
   ofn.hwndOwner = hDlg;
   ofn.lpstrFile = szFile;
   // Set lpstrFile[0] to '\0' so that GetOpenFileName does not
   // use the contents of szFile to initialize itself.
   ofn.lpstrFile[0] = '\0';
   ofn.nMaxFile = sizeof(szFile);
   ofn.lpstrFilter = L"All\0*.*\0Planet Binary File\0*.PBF\0";
   ofn.nFilterIndex = 1;
   ofn.lpstrFileTitle = nullptr;
   ofn.lpstrTitle = L"Save Star Map As...";
   ofn.nMaxFileTitle = 0;
   ofn.lpstrInitialDir = nullptr;
   ofn.Flags = OFN_PATHMUSTEXIST;// | OFN_FILEMUSTEXIST;

   // Display the Open dialog box.

   if (GetSaveFileName(&ofn) == TRUE) {
      smw.SaveRegion(ofn.lpstrFile);
   }
}

void OpenFile(HWND hDlg)
{
   OPENFILENAME ofn;         // common dialog box structure
   WCHAR szFile[260];         // buffer for file name
   StarMapWindow& smw = StarMapWindow::GetInstance();

   // Initialize OPENFILENAME
   ZeroMemory(&ofn, sizeof(ofn));
   ofn.lStructSize = sizeof(ofn);
   ofn.hwndOwner = hDlg;
   ofn.lpstrFile = szFile;
   // Set lpstrFile[0] to '\0' so that GetOpenFileName does not
   // use the contents of szFile to initialize itself.
   ofn.lpstrFile[0] = '\0';
   ofn.nMaxFile = sizeof(szFile);
   ofn.lpstrFilter = L"All\0*.*\0Planet Binary File\0*.PBF\0";
   ofn.nFilterIndex = 1;
   ofn.lpstrFileTitle = nullptr;
   ofn.lpstrTitle = L"Open Star Map ";
   ofn.nMaxFileTitle = 0;
   ofn.lpstrInitialDir = nullptr;
   ofn.Flags = OFN_PATHMUSTEXIST | OFN_FILEMUSTEXIST;

   // Display the Open dialog box.

   if (GetOpenFileName(&ofn) == TRUE) {
      smw.OpenRegion(ofn.lpstrFile);
   }
}