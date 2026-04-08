#pragma once
#include <iostream>
#include <fstream>
class StarIO
{
   public:
      StarIO() { ; }

      virtual ~StarIO() = default;
      virtual void Save(std::ofstream& output) const = 0;

      template<class T> bool WriteData(std::ofstream& output, T& data) const { output.write((const char*)(&data), sizeof(T)); return true; }

      template<class T> static bool ReadData(std::ifstream& input, T & data) { input.read((char*)(&data), sizeof(T)); return input.eof(); }
};

