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
        };
        //建立操作和指令的映射关系

        // //前进
        // //MoveCommand moveCommand;
        // cmderMap.emplace('M',moveCommand.operate);
        
        // //TurnLeftCommand turnLeftCommand;
        // cmderMap.emplace('L',turnLeftCommand.operate);

        // //TurnRightCommand turnRightCommand;
        // cmderMap.emplace('R',turnRightCommand.operate);

        // //FastCommand fastCommand;
        // cmderMap.emplace('F',fastCommand.operate);
        // cmderMap.emplace('M', MoveCommand());
        // cmderMap.emplace('L', TurnLeftCommand());
        // cmderMap.emplace('R', TurnRightCommand());
        // cmderMap.emplace('F', FastCommand());
        //遍历commands里面的每个指令cmd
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