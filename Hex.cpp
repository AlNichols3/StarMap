#include "Hex.h"

#include <cmath>
#include <cstdlib>
#include <vector>
#include <algorithm>
#include <iterator>
using std::abs;
using std::max;
using std::vector;

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif
vector<Hex> Hex::Directions = { Hex(1, 0, -1), Hex(1, -1, 0), Hex(0, -1, 1), Hex(-1, 0, 1), Hex(-1, 1, 0), Hex(0, 1, -1) };
vector<Hex> Hex::Diagonals = { Hex(2, -1, -1), Hex(1, -2, 1), Hex(-1, -1, 2), Hex(-2, 1, 1), Hex(-1, 2, -1), Hex(1, 1, -2) };
constexpr int upper_bound = 999;

Hex::Hex(int q_, int r_, int s_)
   : q(q_), r(r_), s(s_)
{
   if (q + r + s != 0) {
      throw "q + r + s must be 0";
   }
   m_i = r;
   m_j = q + (r - 1) / 2;
   m_name = Namer(q, r, s);
}

Hex::Hex(std::ifstream& input) {
   StarIO::ReadData(input, q);
   StarIO::ReadData(input, r);
   StarIO::ReadData(input, s);
   m_i = r;
   m_j = q + (r - 1) / 2;
   m_name = Namer(q, r, s);
}

const Hex* Hex::Round(float q_, float r_, float s_)
{
   int q = int(round(q_));
   int r = int(round(r_));
   int s = int(round(s_));
   double q_diff = abs(q - q_);
   double r_diff = abs(r - r_);
   double s_diff = abs(s - s_);
   if (q_diff > r_diff && q_diff > s_diff) {
      q = -r - s;
   }
   else {
      if (r_diff > s_diff) {
         r = -q - s;
      }
      else {
         s = -q - r;
      }
   }

   return new Hex(q, r, s);
}

Hex::~Hex()
{
   if (m_name != nullptr) {
      free(m_name);
   }
}

TCHAR* Hex::Namer(int q, int r, int s) {
   int p = q + (r - 1) / 2;
   if (r > 0 && p > 0 && r<= upper_bound && p<= upper_bound) {
      TCHAR* name;
      if (upper_bound < 1000) {
         name = (TCHAR*)malloc(7 * sizeof(TCHAR));
         swprintf_s(name, 7, L"%03d%03d", r, p);
      }
      else if (upper_bound < 10000) {
         name = (TCHAR*)malloc(9 * sizeof(TCHAR));
         swprintf_s(name, 9, L"%04d%04d", r, p);
      }
      return name;
   }
   else {
      return nullptr;
   }
}

int Hex::Tag(int q, int r, int s) {
   if (r < 1 || r>upper_bound) {
      return -1;
   }
   int p = q + (r - 1) / 2;
   if (p < 1 || p>upper_bound) {
      return -1;
   }
   return r * 1000 + p;
}

void Hex::Save(std::ofstream& output) const
{
   WriteData(output, q);
   WriteData(output, r);
   WriteData(output, s);
}

// Forward declarations

Hex FractionalHex::Round()
{
   int qi = int(round(q));
   int ri = int(round(r));
   int si = int(round(s));
   double q_diff = abs(qi - q);
   double r_diff = abs(ri - r);
   double s_diff = abs(si - s);
   if (q_diff > r_diff && q_diff > s_diff) {
      qi = -ri - si;
   }
   else {
      if (r_diff > s_diff) {
         ri = -qi - si;
      }
      else {
         si = -qi - ri;
      }
   }
   return Hex(qi, ri, si);
}

vector<Hex> Hex::Linedraw(Hex b)
{
   int N = Distance(b);
   FractionalHex a_nudge = FractionalHex(q + 1e-06, r + 1e-06, s - 2e-06);
   FractionalHex b_nudge = FractionalHex(b.q + 1e-06, b.r + 1e-06, b.s - 2e-06);
   vector<Hex> results = {};
   double step = 1.0 / max(N, 1);
   for (int i = 0; i <= N; i++) {
      results.push_back(a_nudge.Lerp(b_nudge, step * i).Round());
   }
   return results;
}

/*
const int EVEN = 1;
const int ODD = -1;
OffsetCoord qoffset_from_cube(int offset, Hex h)
{
    int col = h.q;
    int row = h.r + int((h.q + offset * (h.q & 1)) / 2);
    if (offset != EVEN && offset != ODD)
    {
        throw "offset must be EVEN (+1) or ODD (-1)";
    }
    return OffsetCoord(col, row);
}


Hex qoffset_to_cube(int offset, OffsetCoord h)
{
    int q = h.col;
    int r = h.row - int((h.col + offset * (h.col & 1)) / 2);
    int s = -q - r;
    if (offset != EVEN && offset != ODD)
    {
        throw "offset must be EVEN (+1) or ODD (-1)";
    }
    return Hex(q, r, s);
}


OffsetCoord roffset_from_cube(int offset, Hex h)
{
    int col = h.q + int((h.r + offset * (h.r & 1)) / 2);
    int row = h.r;
    if (offset != EVEN && offset != ODD)
    {
        throw "offset must be EVEN (+1) or ODD (-1)";
    }
    return OffsetCoord(col, row);
}


Hex roffset_to_cube(int offset, OffsetCoord h)
{
    int q = h.col - int((h.row + offset * (h.row & 1)) / 2);
    int r = h.row;
    int s = -q - r;
    if (offset != EVEN && offset != ODD)
    {
        throw "offset must be EVEN (+1) or ODD (-1)";
    }
    return Hex(q, r, s);
}



DoubledCoord qdoubled_from_cube(Hex h)
{
    int col = h.q;
    int row = 2 * h.r + h.q;
    return DoubledCoord(col, row);
}


Hex qdoubled_to_cube(DoubledCoord h)
{
    int q = h.col;
    int r = int((h.row - h.col) / 2);
    int s = -q - r;
    return Hex(q, r, s);
}


DoubledCoord rdoubled_from_cube(Hex h)
{
    int col = 2 * h.q + h.r;
    int row = h.r;
    return DoubledCoord(col, row);
}


Hex rdoubled_to_cube(DoubledCoord h)
{
    int q = int((h.col - h.row) / 2);
    int r = h.row;
    int s = -q - r;
    return Hex(q, r, s);
}




const Orientation layout_pointy = Orientation(sqrt(3.0), sqrt(3.0) / 2.0, 0.0, 3.0 / 2.0, sqrt(3.0) / 3.0, -1.0 / 3.0, 0.0, 2.0 / 3.0, 0.5);
const Orientation layout_flat = Orientation(3.0 / 2.0, 0.0, sqrt(3.0) / 2.0, sqrt(3.0), 2.0 / 3.0, 0.0, -1.0 / 3.0, sqrt(3.0) / 3.0, 0.0);
Point hex_to_pixel(Layout layout, Hex h)
{
    Orientation M = layout.orientation;
    Point size = layout.size;
    Point origin = layout.origin;
    double x = (M.f0 * h.q + M.f1 * h.r) * size.x;
    double y = (M.f2 * h.q + M.f3 * h.r) * size.y;
    return Point(x + origin.x, y + origin.y);
}


FractionalHex pixel_to_hex(Layout layout, Point p)
{
    Orientation M = layout.orientation;
    Point size = layout.size;
    Point origin = layout.origin;
    Point pt = Point((p.x - origin.x) / size.x, (p.y - origin.y) / size.y);
    double q = M.b0 * pt.x + M.b1 * pt.y;
    double r = M.b2 * pt.x + M.b3 * pt.y;
    return FractionalHex(q, r, -q - r);
}


Point hex_corner_offset(Layout layout, int corner)
{
    Orientation M = layout.orientation;
    Point size = layout.size;
    double angle = 2.0 * M_PI * (M.start_angle - corner) / 6.0;
    return Point(size.x * cos(angle), size.y * sin(angle));
}


vector<Point> polygon_corners(Layout layout, Hex h)
{
    vector<Point> corners = {};
    Point center = hex_to_pixel(layout, h);
    for (int i = 0; i < 6; i++)
    {
        Point offset = hex_corner_offset(layout, i);
        corners.push_back(Point(center.x + offset.x, center.y + offset.y));
    }
    return corners;
}




// Tests

#include <iostream>

void complain(const char* name)
{
    std::cout << "FAIL " << name << std::endl;
}


void equal_hex(const char* name, Hex a, Hex b)
{
    if (!(a.q == b.q && a.s == b.s && a.r == b.r))
    {
        complain(name);
    }
}


void equal_offsetcoord(const char* name, OffsetCoord a, OffsetCoord b)
{
    if (!(a.col == b.col && a.row == b.row))
    {
        complain(name);
    }
}


void equal_doubledcoord(const char* name, DoubledCoord a, DoubledCoord b)
{
    if (!(a.col == b.col && a.row == b.row))
    {
        complain(name);
    }
}


void equal_int(const char* name, int a, int b)
{
    if (!(a == b))
    {
        complain(name);
    }
}


void equal_hex_array(const char* name, vector<Hex> a, vector<Hex> b)
{
    equal_int(name, a.size(), b.size());
    for (int i = 0; i < a.size(); i++)
    {
        equal_hex(name, a[i], b[i]);
    }
}

*/