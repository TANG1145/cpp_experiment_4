#include "ExecutorImpl.hpp"
#include "memory"
#include <new>
#include "Command.hpp"

namespace adas{
    ExecutorImpl::ExecutorImpl(const Pose &pose) noexcept : poseHandler(pose) {}

    Pose ExecutorImpl::Query(void) const noexcept{
        return poseHandler.Query();
    }
    Executor *Executor::NewExecutor(const Pose &pose) noexcept{
        return new(std::nothrow) ExecutorImpl(pose);
    }
    void ExecutorImpl::Execute(const std::string &commands) noexcept{
        //遍历commands里面的每个指令cmd
        for(const auto cmd:commands)
        {
            std::unique_ptr<ICommand> cmder=nullptr;//声明一个ICommand类型的智能指针
            //如果是M指令
            if(cmd=='M')
            {
                //智能指针指向子类MoveCommand实例
                cmder=std::make_unique<MoveCommand>();
            }
            else if(cmd == 'L') //如果是L指令
            {  
                cmder=std::make_unique<TurnLeftCommand>();
            }
            else if(cmd=='R') //如果是R指令
            {
                cmder=std::make_unique<TurnRightCommand>();
            }
            else if(cmd=='F'){//F指令则切换加速状态
                cmder=std::make_unique<FastCommand>();
            }    
            if(cmder){
                cmder->DoOperate(poseHandler);
            }
        }
    }
    
}