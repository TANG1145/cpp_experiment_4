#include "ExecutorImpl.hpp"
//#include "memory"
//#include <new>
//#include "Command.hpp"
#include "CmderFactory.hpp"
#include "Singleton.hpp"
#include <algorithm>
//#include <unordered_map>
namespace adas{
    using Cmder = std::function<void(PoseHandler& poseHandler)>;
    

    ExecutorImpl::ExecutorImpl(const Pose &pose) noexcept : poseHandler(pose) {}

    Pose ExecutorImpl::Query(void) const noexcept{
        return poseHandler.Query();
    }
    Executor *Executor::NewExecutor(const Pose &pose) noexcept{
        return new(std::nothrow) ExecutorImpl(pose);
    }
    void ExecutorImpl::Execute(const std::string &commands) noexcept{
        const auto cmders = Singleton<CmderFactory>::Instance().GetCmders(commands);//使用指令工厂获取指令字符串对应的操作列表
        std::for_each(
            cmders.begin(),
            cmders.end(),
            [this](const Cmder &cmder) noexcept {
                cmder(poseHandler);
            }
         );
    }
    
}