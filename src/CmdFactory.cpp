#include "CmderFactory.hpp"
namespace adas {
    using Cmder = std::function<void(PoseHandler& poseHandler)>;
    using CmderList = std::list<Cmder>;
    
    std::list<std::function<void(PoseHandler& poseHandler)>>//构造std::list对象
    CmderFactory::GetCmders(const std::string& commands) const noexcept {
        //创建一个返回的list
        CmderList cmdersList;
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