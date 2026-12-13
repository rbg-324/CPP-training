#pragma once
#include "command/Command.hpp"
#include "common/Singleton.hpp"
#include <functional>
#include <list>
#include <string>
#include <unordered_map>

namespace adas {
using Cmder = std::function<ActionGroup(const PoseHandler&)>;
using CmderList = std::list<Cmder>;

class CmderFactory final {
    friend class Singleton<CmderFactory>;
public:
    CmderFactory(const CmderFactory&) = delete;
    CmderFactory& operator=(const CmderFactory&) = delete;
    CmderList GetCmders(const std::string& commands) const;
private:
    std::string ParseCommandString(const std::string& commands) const;
    CmderFactory() = default;
    ~CmderFactory() = default;
    const std::unordered_map<char, Cmder> cmderMap{
        {'M', MoveCommand{}}, {'L', TurnLeftCommand{}},
        {'R', TurnRightCommand{}}, {'F', FastCommand{}},
        {'B', ReverseCommand{}}, {'Z', TurnRoundCommand{}},
    };
};
}  // namespace adas
