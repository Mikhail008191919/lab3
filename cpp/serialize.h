#pragma once
#include <string>
#include <vector>
namespace ser {
void write(const std::string &path, const std::string &type, const std::vector<int> &data,
           bool binary);
std::vector<int> read(const std::string &path, const std::string &type, bool binary);
} // namespace ser
namespace ser {
void writeStrings(const std::string &path, const std::string &type,
                  const std::vector<std::string> &data, bool binary);
std::vector<std::string> readStrings(const std::string &path, const std::string &type, bool binary);
} // namespace ser
