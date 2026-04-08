#include "StarException.h"
#include <sstream>


StarException::StarException(int line, const char* file) noexcept
	:
	line(line),
	file(file)
{}

const char* StarException::what() const noexcept
{
	std::ostringstream oss;
	oss << GetType() << std::endl
		<< GetOriginString();
	whatBuffer = oss.str();
	return whatBuffer.c_str();
}

const char* StarException::GetType() const noexcept
{
	return "Star Exception";
}

int StarException::GetLine() const noexcept
{
	return line;
}

const std::string& StarException::GetFile() const noexcept
{
	return file;
}

std::string StarException::GetOriginString() const noexcept
{
	std::ostringstream oss;
	oss << "[File] " << file << std::endl
		<< "[Line] " << line;
	return oss.str();
}