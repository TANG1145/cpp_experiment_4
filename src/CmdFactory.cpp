#include "CmderFactory.hpp"
namespace adas {
    std::list<std::function<void(PoseHandler& poseHandler)>>
    CmderFactory::GetCmders(const std::string& commands) const noexcept {
        //创建一个返回的list
        std::list<std::function<void(PoseHandler& poseHandler)>> cmdersList;
        //遍历CmderMap里每一个命令键值对
        for(const char cmd:commands) {
            const auto it = cmderMap.find(cmd);
            if(it!=cmderMap.end()) {
                cmdersList.push_back(it->second);
            }
        }
        return cmdersList;
    }
}