#include "StarMapWindow.h"
#include "Body.h"
#include "Region.h"
#include "Star.h"
#include "SolarHex.h"
#include "MegaHex.h"
#include "SuperHex.h"
#include "Dice.h"
#include "Terrestrial.h"
#include "GasGiant.h"
#include "Planet.h"
#include "Window.h"
#include <unordered_map>
#include "resource.h"
#include <tchar.h>
#include <iostream>

#include "frmStarProp.h"
#include "frmMegaHexBox.h"


bool relax = true;

#ifdef DEBUG
std::array<int, 26> megaSizeCount;
#endif
constexpr float PI = 3.14159265f;
#include <cmath>
#include <stdio.h>
#include <vector>
#include <string>


COLORREF cBlack = RGB(0, 0, 0);
HBRUSH bBlack = CreateSolidBrush(RGB(0, 0, 0));
HBRUSH bRed = CreateSolidBrush(RGB(255, 0, 0));
HBRUSH bOrange = CreateSolidBrush(RGB(255, 127, 0));
HBRUSH bYellow = CreateSolidBrush(RGB(255, 255, 0));
HBRUSH bLTBlue = CreateSolidBrush(RGB(127, 127, 255));
HPEN pWhite = CreatePen(0, 2, RGB(255, 255, 255));
HPEN ptWhite = CreatePen(0, 1, RGB(255, 255, 255));
HPEN pNone = CreatePen(0, 0, RGB(0, 0, 0));
HPEN pBlack = CreatePen(0, 2, RGB(0, 0, 0));
HPEN pRed = CreatePen(0, 2, RGB(255, 100, 100));
HPEN ptRed = CreatePen(0, 1, RGB(255, 100, 100));
HPEN pPurple = CreatePen(0, 2, RGB(255, 0, 255));
HPEN ptPurple = CreatePen(0, 1, RGB(255, 0, 255));
HPEN pBlue = CreatePen(0, 2, RGB(100, 100, 255));
HPEN ptBlue = CreatePen(0, 1, RGB(100, 100, 255));
HPEN pCyan = CreatePen(0, 2, RGB(0, 255, 255));
HPEN ptCyan = CreatePen(0, 1, RGB(0, 255, 255));
HPEN pGreen = CreatePen(0, 2, RGB(100, 255, 100));
HPEN ptGreen = CreatePen(0, 1, RGB(100, 255, 100));
HPEN pYellow = CreatePen(0, 2, RGB(255, 255, 0));
HPEN ptYellow = CreatePen(0, 1, RGB(255, 255, 0));

HWND myhWnd;
void StarMapWindow::Paint(HWND hWnd)
{
   myhWnd = hWnd;
   PAINTSTRUCT ps;
   RECT lpRect;
   GetClientRect(hWnd, &lpRect);
   HDC hdc = BeginPaint(hWnd, &ps);
   // TODO: Add any drawing code that uses hdc here..
   Set(hWnd);
   HDC mdc = CreateCompatibleDC(hdc);
   HDC tdc = CreateCompatibleDC(hdc);
   HBITMAP mbmp = CreateCompatibleBitmap(hdc, lpRect.right - lpRect.left, lpRect.bottom - lpRect.top);
   HBITMAP moldbmp = (HBITMAP)SelectObject(mdc, mbmp);
   HBITMAP tbmp = CreateCompatibleBitmap(hdc, lpRect.right - lpRect.left, lpRect.bottom - lpRect.top);
   HBITMAP toldbmp = (HBITMAP)SelectObject(tdc, tbmp);
   if (m_region != nullptr) {
      int minX = m_nx - hDelX;
      int minY = m_ny - hDelY;
      int maxX = m_nx + hDelX + 1;
      int maxY = m_ny + hDelY + 1;
      minX = std::max(1, minX);
      minY = std::max(1, minY);
      maxX = std::min(sizeX + 1, maxX);
      maxY = std::min(sizeY + 1, maxY);
      // delX = ((lpRect.delta))/ (1.5f*off) -1
      if (rad > 5.f || !ShowMegaHex()) {
         for (int i = minX; i < maxX; ++i) {
            for (int j = minY - ((i - 1) / 2); j < (maxY - ((i - 1) / 2)); ++j) {
               hex(mdc, i, j);
            }
         }
      }
      if (ShowMegaHex()) {
         for (int i = minX / 5 + 1; i < maxX / 5 + 2; ++i) {
            for (int j = minY / 5 - ((i - 1) / 2) + 1; j < (maxY / 5 - ((i - 1) / 2)) + 2; ++j) {
               mhex(mdc, i, j);
            }
         }
      }
      if (ShowSuperHex()) {
         for (int i = minX / 25 + 1; i < maxX / 25 + 2; ++i) {
            for (int j = minY / 25 - ((i - 1) / 2) + 1; j < (maxY / 25 - ((i - 1) / 2)) + 2; ++j) {
               shex(mdc, i, j);
            }
         }
      }
      if (rad > 1.f || !ShowMegaHex()) {
         for (int i = minX; i < maxX; ++i) {
            for (int j = minY - ((i - 1) / 2); j < (maxY - ((i - 1) / 2)); ++j) {
               for (int l = 0; l < 6; ++l) {
                  if (showJump[l]) {
                     jump(tdc, i, j, l); // was mdc - testing
                  }
               }
            }
         }
      }
      BLENDFUNCTION bf;
      bf.AlphaFormat = 0;
      bf.BlendFlags = 0;
      bf.BlendOp = AC_SRC_OVER;
      bf.SourceConstantAlpha = 127;
      //bool aret = AlphaBlend(mdc, 0, 0, lpRect.right - lpRect.left, lpRect.bottom - lpRect.top,
      //    tdc, 0, 0, lpRect.right - lpRect.left, lpRect.bottom - lpRect.top, bf);
      bool aret = TransparentBlt(tdc, 0, 0, lpRect.right - lpRect.left, lpRect.bottom - lpRect.top,
          mdc, 0, 0, lpRect.right - lpRect.left, lpRect.bottom - lpRect.top, 0);
      BitBlt(hdc, 0, 0, lpRect.right - lpRect.left, lpRect.bottom - lpRect.top, tdc, 0, 0, SRCCOPY);
      EndPaint(hWnd, &ps);
      mbmp = (HBITMAP)SelectObject(mdc, moldbmp);
      tbmp = (HBITMAP)SelectObject(tdc, toldbmp);
      DeleteObject(mbmp);
      DeleteDC(mdc);
      DeleteObject(tbmp);
      DeleteDC(tdc);
#ifdef DEBUG
      for (int i = 0; i < 26; ++i) {
         megaSizeCount[i] = 0;
      }
      for (auto& m : region().mHexMap) {
         MegaHex* mx = m.second;
         ++megaSizeCount[mx->region().hexMap.size()];
      }
#endif
   }
}

bool StarMapWindow::SaveRegion(LPWSTR filename)
{
   std::ofstream output(filename, std::ios::out | std::ios::binary);
   if (!output) {
      return false;
   }
   region().Save(output);
   output.close();
   return true;
}

bool StarMapWindow::OpenRegion(LPWSTR filename)
{
   std::ifstream input(filename, std::ios::in | std::ios::binary);
   if (!input) {
      return false;
   }
   if (m_region != nullptr) {
      delete m_region;
   }
   m_region = new Region(input);
   input.close();
   return true;
}

void StarMapWindow::BuildRegion()
{
   if (m_region != nullptr) {
      delete m_region;
   }
   m_region = new Region(sizeX, sizeY);
   if (sizeX == 1 && sizeY == 1) {
   }
   else {
      for (int i = 0; i < 20; ++i) {
         m_region->Step();
      }

      m_region->SetDensity();
   }

   m_region->Populate();

   m_region->FindJumps();
}

void StarMapWindow::hex(HDC hdc, int x_i, int y_j)
{
   POINT pts[7];
   HFONT hFntDefault, hFntConst;
   HBRUSH hBrshDefault;
   HPEN hPenDefault;
   COLORREF cBkDefault;
   COLORREF cForeDefault;
   int tag = Hex::Tag(y_j, x_i, -x_i - y_j);
   if (tag < 0) {
      return;
   }
   SolarHex* hx = region().hexMap[tag];
   SolarSystem* ss = hx->GetSolarSystem();
   float x_c = centerX + (x_i - m_nx) * rad * sqrt(3.f);
   float y_c = centerY + (2 * (y_j - m_ny) + x_i - 1 - ((m_nx - 1) % 2)) * rad;
   pts[0].x = pts[6].x = (LONG)(x_c + off);
   pts[1].x = pts[5].x = (LONG)(x_c + off * 0.5f);
   pts[2].x = pts[4].x = (LONG)(x_c - off * 0.5f);
   pts[3].x = (LONG)(x_c - off);
   pts[0].y = pts[3].y = pts[6].y = (LONG)(y_c);
   pts[1].y = pts[2].y = (LONG)(y_c + rad);
   pts[4].y = pts[5].y = (LONG)(y_c - rad);
   if (this->GetDisplayType() == 2 && ss != nullptr && ss->NumSophont() > 1) {
      hBrshDefault = (HBRUSH)SelectObject(hdc, bLTBlue);
   }
   else {
      hBrshDefault = (HBRUSH)SelectObject(hdc, bBlack);
   }
   if (rad > 20.f) {
      hPenDefault = (HPEN)SelectObject(hdc, pWhite);
   }
   else if (rad > 10.f) {
      hPenDefault = (HPEN)SelectObject(hdc, ptWhite);
   }
   else {
      hPenDefault = (HPEN)SelectObject(hdc, pNone);
   }
   Polygon(hdc, pts, 7);
   SelectObject(hdc, hBrshDefault);
   SelectObject(hdc, hPenDefault);

   if (rad > 25.f) {
      TCHAR* msg = Hex::Namer(y_j, x_i, -x_i - y_j);
      hFntConst = (HFONT)GetStockObject(ANSI_FIXED_FONT);
      hFntDefault = (HFONT)SelectObject(hdc, hFntConst);
      cBkDefault = SetBkColor(hdc, RGB(0, 0, 0));
      cForeDefault = SetTextColor(hdc, RGB(255, 255, 255));

      SetTextAlign(hdc, TA_CENTER | TA_BOTTOM);
      TextOut(hdc, (int)(x_c), (int)(y_c + off * 0.75f), msg, 6);

      if (ss != nullptr) {
         const Body* best = ss->BestBody();
         TextOut(hdc, (int)(x_c), (int)(y_c + off * 0.25f+10), best->StarPort(), 1);
      }
      hFntConst = (HFONT)SelectObject(hdc, hFntDefault);
      SetBkColor(hdc, cBkDefault);
      SetTextColor(hdc, cForeDefault);
      free(msg);
   }
   if (ss != nullptr) {
      switch (StarMapWindow::GetDisplayType()) {
         case 0:
         {
            HBRUSH hStar = CreateSolidBrush(ss->Primary()->Color());
            hBrshDefault = (HBRUSH)SelectObject(hdc, hStar);
            hPenDefault = (HPEN)SelectObject(hdc, pNone);
            float srad = std::max(2.f, rad / ((float)(ss->Primary()->Class()) + 1.f));
            Ellipse(hdc, (int)(x_c - srad), (int)(y_c - srad), (int)(x_c + srad), (int)(y_c + srad));
            HBRUSH hGG = CreateSolidBrush(RGB(127, 127, 127));
            HBRUSH hGr = CreateSolidBrush(RGB(0, 255, 0));
            if (ss->GasGiants() > 0) {
               SelectObject(hdc, hGG);
               Ellipse(hdc, (int)(x_c + 0.5f * rad - rad * 0.2f), (int)(y_c - 0.5f * rad - rad * 0.2f), (int)(x_c + 0.5f * rad + rad * 0.2f), (int)(y_c - 0.5f * rad + rad * 0.2f));
            }
            const Body* best = ss->BestBody();
            if (best->BType() == BTRock) {
               const Terrestrial* t = dynamic_cast<const Terrestrial*>(best);
               if (t->Sophont()) {
                  SelectObject(hdc, hGr);
                  Ellipse(hdc, (int)(x_c + 0.5f * rad - rad * 0.2f), (int)(y_c + 0.5f * rad - rad * 0.2f), (int)(x_c + 0.5f * rad + rad * 0.2f), (int)(y_c + 0.5f * rad + rad * 0.2f));
                  //Ellipse(hdc, (int)(x_c - rad * 0.2f), (int)(y_c + 0.5f * rad - rad * 0.2f), (int)(x_c + rad * 0.2f), (int)(y_c + 0.5f * rad + rad * 0.2f));
               }
            }
            SelectObject(hdc, hBrshDefault);
            SelectObject(hdc, hPenDefault);
            DeleteObject(hStar);
            DeleteObject(hGG);
            DeleteObject(hGr);
         }
         break;
         case 1:
         {
            bool refuel = (ss->GasGiants() > 0);
            const Body* best = ss->BestBody();
            if (!refuel) {
               if (best->HydroNo() > 0) {
                  refuel = true;
               }
            }
            HBRUSH hStop = CreateSolidBrush(RGB(255, 0, 0));
            HBRUSH hGo = CreateSolidBrush(RGB(0, 0, 255));
            HBRUSH hLife = CreateSolidBrush(RGB(0, 255, 0));
            if (refuel) {
               if (best->BType() == BTRock) {
                  const Terrestrial* t = dynamic_cast<const Terrestrial*>(best);
                  if (t->Sophont()) {
                     hBrshDefault = (HBRUSH)SelectObject(hdc, hLife);
                  }
                  else {
                     hBrshDefault = (HBRUSH)SelectObject(hdc, hGo);
                  }
               }
            }
            else {
               hBrshDefault = (HBRUSH)SelectObject(hdc, hStop);
            }
            hPenDefault = (HPEN)SelectObject(hdc, pNone);
            float srad = std::max(2.f, rad / ((float)(ss->Primary()->Class()) + 1.f));
            Ellipse(hdc, (int)(x_c - srad), (int)(y_c - srad), (int)(x_c + srad), (int)(y_c + srad));
            SelectObject(hdc, hBrshDefault);
            SelectObject(hdc, hPenDefault);
            DeleteObject(hStop);
            DeleteObject(hGo);
            DeleteObject(hLife);
         }
         break;
         case 2:
         {
            const Body* best = ss->BestBody();
            float value = best->Value();
            int green = std::min(255, ss->Biology()*255/23);
            int red = std::min(255, ss->Resources()*16);
            int blue = std::min(255, (int)round(ss->Habitability()*255/10.f));
            HBRUSH hValue = CreateSolidBrush(RGB(red, green, blue));
            hBrshDefault = (HBRUSH)SelectObject(hdc, hValue);
            hPenDefault = (HPEN)SelectObject(hdc, pNone);
            float srad = std::max(2.f, rad * best->Value() / 60.f);
            Ellipse(hdc, (int)(x_c - srad), (int)(y_c - srad), (int)(x_c + srad), (int)(y_c + srad));
            SelectObject(hdc, hBrshDefault);
            SelectObject(hdc, hPenDefault);
            DeleteObject(hValue);
         }
         break;
         case 3: // luminosity
         {
            float magnitude = -3.2375f*std::log10(ss->Luminousity())+6.418214f;
            float moff = magnitude + 14.f; // should be a range of 0 to 33
            float mult = std::max(0.f, std::min(1.f, 1.f - moff / 34.f));
            COLORREF sc = ss->Primary()->Color();
            BYTE red = (BYTE)(GetRValue(sc)*mult);
            BYTE green = (BYTE)(GetGValue(sc) * mult);
            BYTE blue = (BYTE)(GetBValue(sc) * mult);

            HBRUSH hStar = CreateSolidBrush(RGB(red, green, blue));
            hBrshDefault = (HBRUSH)SelectObject(hdc, hStar);
            hPenDefault = (HPEN)SelectObject(hdc, pNone);
            float srad = std::max(rad*(std::min(1.f, mult*2.f)), 2.f);// 1.f;// std::max(0.5f, rad / ((float)(ss->Primary()->Class()) + 1.f));
            Ellipse(hdc, (int)(x_c - srad), (int)(y_c - srad), (int)(x_c + srad), (int)(y_c + srad));
            SelectObject(hdc, hBrshDefault);
            SelectObject(hdc, hPenDefault);
            DeleteObject(hStar);
         }
         break;
      }
   }
}

void StarMapWindow::jump(HDC hdc, int x_i, int y_j, int level)
{
   HPEN hPenDefault;
   int tag = Hex::Tag(y_j, x_i, -x_i - y_j);
   if (tag < 0) {
      return;
   }
   float x_c = centerX + (x_i - m_nx) * rad * sqrt(3.f);
   float y_c = centerY + (2 * (y_j - m_ny) + x_i - 1 - ((m_nx - 1) % 2)) * rad;
   SolarHex* hx = region().hexMap[tag];
   switch (level) {
      case 0:
         hPenDefault = (HPEN)SelectObject(hdc, ptRed);
         break;
      case 1:
         hPenDefault = (HPEN)SelectObject(hdc, ptPurple);
         break;
      case 2:
         hPenDefault = (HPEN)SelectObject(hdc, ptBlue);
         break;
      case 3:
         hPenDefault = (HPEN)SelectObject(hdc, ptCyan);
         break;
      case 4:
         hPenDefault = (HPEN)SelectObject(hdc, ptGreen);
         break;
      default:
         hPenDefault = (HPEN)SelectObject(hdc, ptYellow);
         break;
   }
   if (hx->GetSolarSystem() != nullptr) {
      for (auto& s : hx->GetSolarSystem()->jumpList[level]) {
         const Hex* ss = s->GetHex();
         float x_o = centerX + (ss->R() - m_nx) * rad * sqrt(3.f);
         float y_o = centerY + (2 * (ss->Q() - m_ny) + ss->R() - 1 - ((m_nx - 1) % 2)) * rad;
         MoveToEx(hdc, (int)x_c, (int)y_c, (LPPOINT)NULL);
         LineTo(hdc, (int)x_o, (int)y_o);
      }
   }
   SelectObject(hdc, hPenDefault);
}

void StarMapWindow::mhex(HDC hdc, int x_i, int y_j)
{
   POINT pts[7];
   HFONT hFntDefault, hFntConst;
   HBRUSH hBrshDefault;
   HPEN hPenDefault;
   COLORREF cBkDefault;
   COLORREF cForeDefault;
   int tag = Hex::Tag(y_j, x_i, -x_i - y_j);
   if (tag < 0) {
      return;
   }
   float x_c = centerX + (x_i*5 - m_nx-3) * rad * sqrt(3.f);
   float y_c = centerY + (2 * (y_j*5 - m_ny) -9 + (x_i - 1)*5 - ((m_nx-1) % 2)) * rad;  //
   pts[0].x = pts[6].x = (LONG)(x_c + off*5.f);
   pts[1].x = pts[5].x = (LONG)(x_c + off * 2.5f);
   pts[2].x = pts[4].x = (LONG)(x_c - off * 2.5f);
   pts[3].x = (LONG)(x_c - off*5.f);
   pts[0].y = pts[3].y = pts[6].y = (LONG)(y_c);
   pts[1].y = pts[2].y = (LONG)(y_c + rad*5.f);
   pts[4].y = pts[5].y = (LONG)(y_c - rad*5.f);
   if (rad > 4.f) {
      hPenDefault = (HPEN)SelectObject(hdc, pBlue);
   }
   else if (rad > 1.f) {
      hPenDefault = (HPEN)SelectObject(hdc, ptBlue);
   }
   else {
      hPenDefault = (HPEN)SelectObject(hdc, pNone);
   }
   Polyline(hdc, pts, 7);
   SelectObject(hdc, hPenDefault);

   if (rad > 5.f && rad<= 25.f) {
      TCHAR* msg = Hex::Namer(y_j, x_i, -x_i - y_j);
      hFntConst = (HFONT)GetStockObject(ANSI_FIXED_FONT);
      hFntDefault = (HFONT)SelectObject(hdc, hFntConst);
      cBkDefault = SetBkColor(hdc, RGB(0, 0, 0));
      cForeDefault = SetTextColor(hdc, RGB(0, 255, 255));

      SetTextAlign(hdc, TA_CENTER | TA_BOTTOM);
      TextOut(hdc, (int)(x_c), (int)(y_c + 5.f*off * 0.75f), msg, 6);

      hFntConst = (HFONT)SelectObject(hdc, hFntDefault);
      SetBkColor(hdc, cBkDefault);
      SetTextColor(hdc, cForeDefault);
      free(msg);
   }
   if (rad <= 5.f) {
      MegaHex* mx = region().mHexMap[tag];
      if (mx != nullptr) {
         int gLev = (int)(mx->Density() * 255);
         HBRUSH hDen = CreateSolidBrush(RGB(gLev, gLev, gLev));
         hBrshDefault = (HBRUSH)SelectObject(hdc, hDen);
         hPenDefault = (HPEN)SelectObject(hdc, pNone);
         float srad = 5.f * rad;       // *mx->Density();
         Ellipse(hdc, (int)(x_c - srad), (int)(y_c - srad), (int)(x_c + srad), (int)(y_c + srad));
         SelectObject(hdc, hBrshDefault);
         SelectObject(hdc, hPenDefault);
         DeleteObject(hDen);
      }
   }
}

void StarMapWindow::shex(HDC hdc, int x_i, int y_j)
{
   POINT pts[7];
   HFONT hFntDefault, hFntConst;
   HBRUSH hBrshDefault;
   HPEN hPenDefault;
   COLORREF cBkDefault;
   COLORREF cForeDefault;
   int tag = Hex::Tag(y_j, x_i, -x_i - y_j);
   if (tag < 0) {
      return;
   }
   float x_c = centerX + (x_i * 25 - m_nx - 18) * rad * sqrt(3.f);
   float y_c = centerY + (2 * (y_j * 25 - m_ny) - 54 + (x_i - 1) * 25 - ((m_nx - 1) % 2)) * rad;  //
   pts[0].x = pts[6].x = (LONG)(x_c + off * 25.f);
   pts[1].x = pts[5].x = (LONG)(x_c + off * 12.5f);
   pts[2].x = pts[4].x = (LONG)(x_c - off * 12.5f);
   pts[3].x = (LONG)(x_c - off * 25.f);
   pts[0].y = pts[3].y = pts[6].y = (LONG)(y_c);
   pts[1].y = pts[2].y = (LONG)(y_c + rad * 25.f);
   pts[4].y = pts[5].y = (LONG)(y_c - rad * 25.f);
   if (rad > 0.8f) {
      hPenDefault = (HPEN)SelectObject(hdc, pYellow);
   }
   else if (rad > 0.2f) {
      hPenDefault = (HPEN)SelectObject(hdc, ptYellow);
   }
   else {
      hPenDefault = (HPEN)SelectObject(hdc, pNone);
   }
   Polyline(hdc, pts, 7);
   SelectObject(hdc, hPenDefault);

   if (rad > 1.f && rad <= 5.f) {
      TCHAR* msg = Hex::Namer(y_j, x_i, -x_i - y_j);
      hFntConst = (HFONT)GetStockObject(ANSI_FIXED_FONT);
      hFntDefault = (HFONT)SelectObject(hdc, hFntConst);
      cBkDefault = SetBkColor(hdc, RGB(0, 0, 0));
      cForeDefault = SetTextColor(hdc, RGB(0, 255, 255));

      SetTextAlign(hdc, TA_CENTER | TA_BOTTOM);
      TextOut(hdc, (int)(x_c), (int)(y_c + 25.f * off * 0.75f), msg, 6);

      hFntConst = (HFONT)SelectObject(hdc, hFntDefault);
      SetBkColor(hdc, cBkDefault);
      SetTextColor(hdc, cForeDefault);
      free(msg);
   }
   if (rad <= 1.f) {
      SuperHex* sx;
      if (region().sHexMap.contains(tag)) {
         sx = region().sHexMap[tag];
      }
      else {
         sx = new SuperHex(y_j, x_i, -x_i - y_j);
         region().sHexMap[tag] = sx;
      }
      int gLev = (int)(sx->Density() * 255);
      HBRUSH hDen = CreateSolidBrush(RGB(gLev, gLev, gLev));
      hBrshDefault = (HBRUSH)SelectObject(hdc, hDen);
      hPenDefault = (HPEN)SelectObject(hdc, pNone);
      float srad = 25.f * rad * sx->Density();
      Ellipse(hdc, (int)(x_c - srad), (int)(y_c - srad), (int)(x_c + srad), (int)(y_c + srad));
      SelectObject(hdc, hBrshDefault);
      SelectObject(hdc, hPenDefault);
      DeleteObject(hDen);
   }
}

void StarMapWindow::SetOffset(int x, int y)
{
   m_nx += x;
   m_ny += y;
}

void StarMapWindow::Reset()
{
   m_nx = sizeX/2;
   m_ny = sizeY/2;
   zoomNum = 0;
}

void StarMapWindow::Set(HWND hWnd)
{
   //    rad = zoomSet[zoomNum];
   rad = (float)(std::pow(1.096f, zoomNum));
   off = 2.f * rad / sqrt(3.f);
   RECT lpRect;
   GetClientRect(hWnd, &lpRect);
   centerX = lpRect.right - lpRect.left;
   centerY = lpRect.bottom - lpRect.top;
   delX = (int)((centerX - 0.5f * off) / (1.5f * off));
   delY = (int)((centerY - rad) / (2.f * rad));
   centerX /= 2;
   centerY /= 2;
   hDelX = 1+(delX-1) / 2;
   hDelY = 1+(delY-1) / 2;
}

void StarMapWindow::Zoom(int z)
{
   zoomNum += z;
   zoomNum = std::max(-7, std::min(56, zoomNum));
}

void StarMapWindow::Zoom(int x, int y, int z)
{
   // find temp center element
   int delx = x - centerX ;
   int dely = y - centerY;
   int dx = (int)(delx / (1.5f * off));
   int dy = (int)(dely / (2.f * rad));
   m_nx += dx;
   m_ny += dy;
   zoomNum += z;
   zoomNum = std::max(-7, std::min(56, zoomNum));
   rad = (float)(std::pow(1.096f, zoomNum));
   off = 2.f * rad / sqrt(3.f);
   dx = (int)(delx / (sqrt(3.f) * rad));
   dy = (int)(dely / (2.f * rad));
   m_nx -= dx;
   m_ny -= dy;
}

void StarMapWindow::StarPopup(HINSTANCE hinst, HWND hWnd, Mouse& mouse)
{
   float rx = (float)(mouse.GetPosX() - centerX);
   float ry = (float)(mouse.GetPosY() - centerY);
   float rq = -0.5f * rx + sqrt(0.75f) * ry;
   float r = rx/ (1.5f * off);
   float q = rq/ (1.5f * off);
   float s = -q - r;
   const Hex* hx = Hex::Round(q, r, s);
   int r0 = m_nx + hx->R();
   int q0 = m_ny - ((m_nx-1) / 2) + hx->Q();
   if (SelectMegaHex()) {
      SolarHex sx = SolarHex(q0, r0, -(q0 + r0));
      int r1 = sx.MegaHex()->R();
      int q1 = sx.MegaHex()->Q();
      MegaHexX(r1);
      MegaHexY(q1 + (r1-1) / 2);
      DialogBox(hinst, MAKEINTRESOURCE(IDD_MegaHex), hWnd, MegaHexBox);
   }
   else {
      StarPropX(r0);
      StarPropY(q0 + (r0 - 1) / 2);
      DialogBox(hinst, MAKEINTRESOURCE(IDD_STARPROPBOX), hWnd, StarProp);
   }
   delete hx;
}

void StarMapWindow::SetMapType(int type)
{
   mapType = type;
   switch (mapType) {
      case 0: // single system
         sizeX = 1;
         sizeY = 1;
         break;
      case 1: // subsector
         sizeX = 8;
         sizeY = 10;
         break;
      case 2: // sector
         sizeX = 32;
         sizeY = 40;
         break;
      case 3: // small
         sizeX = 200;
         sizeY = 200;
         break;
      case 4: // large
         sizeX = 999;
         sizeY = 999;
         break;
      case 5: // user defined
         break;
      default:
         break;
   }
}

