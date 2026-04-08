#pragma once
#include "Winheader.h"
#include "StarIO.h"
#include <vector>
//#include <algorithm>

// Hexes are entered in absolute hex coordinates:
// q - up to down
// r - lower left to upper right - drives the x-y direction
// s - lower right to upper left
// they need to sum to zero
class Hex : public StarIO
{
   public:
      Hex(int q, int r, int s);
      Hex(const Hex& a) : q(a.q), r(a.r), s(a.s), m_i(a.m_i), m_j(a.m_j), m_name(Namer(q, r, s)) {; }

      Hex(Hex&&) = default;
      ~Hex();

      Hex() = delete;
      //Hex(const Hex&) = delete;
      //Hex& operator= (const Hex&) = delete;   //deleted copy-assignment operator
      //Hex& operator= (Hex&&) = default;   //added move assignment operator

      Hex& operator=(Hex other)
      {
         std::swap(s, other.s);
         std::swap(q, other.q);
         std::swap(r, other.r);
         std::swap(m_i, other.m_i);
         std::swap(m_j, other.m_j);
         std::swap(m_name, other.m_name);
         return *this;
      }

      static const Hex* Round(float q, float r, float s); // compute nearest hex

      inline Hex operator+(const Hex& b) { return Hex(q + b.q, r + b.r, s + b.s); }

      inline Hex operator-(const Hex& b) { return Hex(q - b.q, r - b.r, s - b.s); }

      inline Hex operator*(const int k){ return Hex(q * k, r * k, s * k); }

      Hex rotate_left() { return Hex(-s, -q, -r); }

      Hex rotate_right(){ return Hex(-r, -s, -q); }

      static std::vector<Hex> Directions ;
      static std::vector<Hex> Diagonals;
      static Hex Direction(int direction) { return Directions[direction]; }

      Hex neighbor(int direction) { return *this + Direction(direction); }

      Hex DiagonalNeighbor(int direction){ return *this + Diagonals[direction]; }

      int Length() { return int((abs(q) + abs(r) + abs(s)) / 2); }

      int Distance(Hex b){ return (*this-b).Length(); }

      std::vector<Hex> Linedraw(Hex b);

      const TCHAR* Name() { return m_name; }

      static TCHAR* Namer(int q, int r, int s);
      static int Tag(int q, int r, int s);

      int Tag() const { return Tag(q, r, s); }

      int Q() const { return q; }

      int R() const { return r; }

      int S() const { return s; }

      int I() const { return m_i; }

      int J() const { return m_j; }

      // StarIO
      virtual void Save(std::ofstream& output) const;

      Hex(std::ifstream& input);

   private:
      int q;
      int r;
      int s;
      int m_i;
      int m_j;
      TCHAR* m_name = nullptr;
};

struct Point {
   const double x;
   const double y;
   Point(double x_, double y_) : x(x_), y(y_) {}
};


class FractionalHex
{
   public:
      FractionalHex(double q_, double r_, double s_) : q(q_), r(r_), s(s_) {
         if (round(q + r + s) != 0) {
            throw "q + r + s must be 0";
         }
      }

      Hex Round();

      inline FractionalHex operator+(const FractionalHex& b) { return FractionalHex(q + b.q, r + b.r, s + b.s); }

      inline FractionalHex operator-(const FractionalHex& b) { return FractionalHex(q - b.q, r - b.r, s - b.s); }

      inline FractionalHex operator*(const double k) { return FractionalHex(q * k, r * k, s * k); }

      FractionalHex Lerp(FractionalHex b, double t) { return *this * (1.0 - t) + b * t; }

   private:
      const double q;
      const double r;
      const double s;
};

struct OffsetCoord {
   const int col;
   const int row;
   OffsetCoord(int col_, int row_) : col(col_), row(row_) {}
};


struct DoubledCoord {
   const int col;
   const int row;
   DoubledCoord(int col_, int row_) : col(col_), row(row_) {}
};


struct Orientation {
   const double f0;
   const double f1;
   const double f2;
   const double f3;
   const double b0;
   const double b1;
   const double b2;
   const double b3;
   const double start_angle;
   Orientation(double f0_, double f1_, double f2_, double f3_, double b0_, double b1_, double b2_, double b3_, double start_angle_) : f0(f0_), f1(f1_), f2(f2_), f3(f3_), b0(b0_), b1(b1_), b2(b2_), b3(b3_), start_angle(start_angle_) {}
};


struct Layout {
   const Orientation orientation;
   const Point size;
   const Point origin;
   Layout(Orientation orientation_, Point size_, Point origin_) : orientation(orientation_), size(size_), origin(origin_) {}
};
