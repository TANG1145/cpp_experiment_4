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
        std::unordered_map<char, std::unique_ptr<ICommand>> cmderMap;
        //建立操作和指令的映射关系
        cmderMap.emplace('M',std::make_unique<MoveCommand>());
        cmderMap.emplace('L',std::make_unique<TurnLeftCommand>());
        cmderMap.emplace('R',std::make_unique<TurnRightCommand>());
        cmderMap.emplace('F',std::make_unique<FastCommand>());
        
        //遍历commands里面的每个指令cmd
        for(const auto cmd:commands)
        {
            //根据操作查找表驱动
            const auto it = cmderMap.find(cmd);
            //如果找到表驱动，执行操作对应的指令
            if(it !=cmderMap.end()){
                it->second->DoOperate(poseHandler);
            }
        }
    }
    
}