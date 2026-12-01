#include <string>
#include <vector>

// std::vector<std::string>::erase(first, last), emitted on its own.
template std::vector<std::string>::iterator std::vector<std::string>::erase(
    std::vector<std::string>::const_iterator, std::vector<std::string>::const_iterator);
