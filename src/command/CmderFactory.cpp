#include "command/CmderFactory.hpp"

namespace adas {
CmderList CmderFactory::GetCmders(const std::string& commands) const
{
    CmderList cmders;
    for (const char command : ParseCommandString(commands)) {
        const auto it = cmderMap.find(command);
        if (it != cmderMap.end()) {
            cmders.push_back(it->second);
        }
    }
    return cmders;
}
std::string CmderFactory::ParseCommandString(const std::string& commands) const
{
    std::string result(commands);
    for (std::string::size_type pos = 0;
         (pos = result.find("TR", pos)) != std::string::npos; ++pos) {
        result.replace(pos, 2, "Z");
    }
    return result;
}
}  // namespace adas
