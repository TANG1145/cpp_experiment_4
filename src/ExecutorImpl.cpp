#include "ExecutorImpl.hpp"
#include "memory"
#include <new>
#include "Command.hpp"
#include <unordered_map>
namespace adas{
    ExecutorImpl::ExecutorImpl(const Pose &pose) noexcept : poseHandler(pose) {}

    Pose ExecutorImpl::Query(void) const noexcept{
        return poseHandler.Query();
    }
    Executor *Executor::NewExecutor(const Pose &pose) noexcept{
        return new(std::nothrow) ExecutorImpl(pose);
    }
    void ExecutorImpl::Execute(const std::string &commands) noexcept{
        //表驱动
        std::unordered_map<char, std::function<void(PoseHandler& PoseHandler)>> cmderMap{
            {'M', MoveCommand()},
            {'L', TurnLeftCommand()},
            {'R', TurnRightCommand()},
            {'F', FastCommand()},
            {'B',ReverseCommand()},
        };
        for(const auto cmd:commands)
        {
            //根据操作查找表驱动
            const auto it = cmderMap.find(cmd);
            //如果找到表驱动，执行操作对应的指令
            if(it !=cmderMap.end()){
                it->second(poseHandler);//可以直接作为函数使用
            }
        }
    }
    
}