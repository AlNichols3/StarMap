#pragma once
#include "Winheader.h"
#include "Mouse.h"
#include "Region.h"
#include <array>

class StarMapWindow
{
   public:
      static StarMapWindow& GetInstance() {
         static StarMapWindow instance;
         return instance;
      }

      ~StarMapWindow() = default;
      void Paint(HWND hWnd) ;
      void SetOffset(int x, int y);
      void Zoom(int z);
      void Zoom(int x, int y, int z);
      void Reset();
      void StarPopup(HINSTANCE hInst, HWND hwnd, Mouse& mouse);

      void SetDisplayType(int type) { displayType = type; }

      int GetDisplayType() { return displayType; }

      void SetMapType(int type);

      int GetMapType() { return mapType; }

      void PopulateAll(bool all) { populateEverything = all; }

      bool PopulateAll() const { return populateEverything; }

      void ShowMegaHex(bool value) { showMegaHex = value; }

      void SelectMegaHex(bool value) { selectMegaHex = value; }

      void ShowSuperHex(bool value) { showSuperHex = value; }

      void SelectSuperHex(bool value) { selectSuperHex = value; }

      bool ShowMegaHex() { return showMegaHex; }

      bool SelectMegaHex() { return selectMegaHex; }

      bool ShowSuperHex() { return showSuperHex; }

      bool SelectSuperHex() { return selectSuperHex; }

      void ShowJump(int j, bool value) { showJump[j] = value; }

      bool ShowJump(int j) { return showJump[j]; }

      bool SaveRegion(LPWSTR filename);
      bool OpenRegion(LPWSTR filename);

      void XSize(int x) { sizeX = x; m_nx = x/2; }

      int XSize() { return sizeX; }

      void YSize(int y) { sizeY = y;  m_ny = y/2; }

      int YSize() { return sizeY; }

      void BuildRegion();

      Region& region() { return *m_region; }

   private:
      StarMapWindow()  {}

      StarMapWindow(const StarMapWindow&) = delete;
      StarMapWindow& operator=(const StarMapWindow&) = delete;

      void hex(HDC hdc, int x_c, int y_c);
      void mhex(HDC hdc, int x_c, int y_c);
      void shex(HDC hdc, int x_c, int y_c);
      void jump(HDC hdc, int x_i, int y_j, int level);

      //static void shex(HDC hdc, int x_c, int y_c);
      inline void Set(HWND hWnd);

      int sizeX = 200;
      int sizeY = 200;
      int m_nx= sizeX / 2;
      int m_ny= sizeY / 2;
      int zoomNum = 0; // 40 ;
      float rad= 40.;
      float off = 30.;
      int delX = 0;
      int delY = 0;
      int hDelX = 0;
      int hDelY = 0;
      int centerX = 0;
      int centerY = 0;
      int displayType = 0;
      int mapType = 4;
      bool populateEverything = false;
      bool showMegaHex = true;
      bool selectMegaHex = false;
      bool showSuperHex = true;
      bool selectSuperHex = false;
      std::array<bool, 6> showJump = { false, false, false, false, false, false };

      Region* m_region = nullptr;
};

