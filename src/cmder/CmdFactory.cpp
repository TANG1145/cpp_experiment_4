#include "CmderFactory.hpp"
namespace adas {
    
    
    CmderList CmderFactory::GetCmders(const std::string& commands) const noexcept {
        //创建一个返回的list
        CmderList cmdersList;
        //遍历CmderMap里每一个命令键值对
        for(const char cmd:ParseCommandString(commands)) {
            const auto it = cmderMap.find(cmd);
            if(it!=cmderMap.end()) {
                cmdersList.push_back(it->second);
            }
        }
        return cmdersList;
    }
    std::string CmderFactory::ParseCommandString(std::string_view commands) const noexcept {
        std::string result(commands);
        ReplaceAll(result,"TR","Z");
        return result;
    }
    void CmderFactory::ReplaceAll(std::string &inout, std::string_view what, std::string_view with) const noexcept {
        for(
            std::string::size_type pos{};
            inout.npos != (pos = inout.find(what.data(),pos, what.length()));
            pos += with.length()
        ){
            inout.replace(pos, what.length(), with.data(), with.length());
        }
    }
}

