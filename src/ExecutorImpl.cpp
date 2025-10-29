#include "ExecutorImpl.hpp"
#include "memory"
#include <new>

namespace adas{
    ExecutorImpl::ExecutorImpl(const Pose &pose) noexcept :pose(pose), fast(false) {}

    Pose ExecutorImpl::Query(void) const noexcept{
        return pose;
    }
    Executor *Executor::NewExecutor(const Pose &pose) noexcept{
        return new(std::nothrow) ExecutorImpl(pose);
    }
    void ExecutorImpl::Move() noexcept{
        if(pose.heading == 'E') {++pose.x;}
        else if(pose.heading == 'W') {--pose.x;}
        else if(pose.heading == 'N') {++pose.y;}
        else if(pose.heading == 'S') {--pose.y;}
    }
    void ExecutorImpl::TurnLeft() noexcept{
        if(pose.heading=='E') {pose.heading='N';}
        else if(pose.heading=='N') {pose.heading='W';}
        else if(pose.heading=='W') {pose.heading='S';}
        else if(pose.heading=='S') {pose.heading='E';}
    }
    void ExecutorImpl::TurnRight() noexcept{
        if(pose.heading=='E') {pose.heading='S';}
        else if(pose.heading=='S') {pose.heading='W';}
        else if(pose.heading=='W') {pose.heading='N';}
        else if(pose.heading=='N') {pose.heading='E';}
    }
    void ExecutorImpl::Fast() noexcept{
        fast=!fast;
    }
    bool ExecutorImpl::IsFast() const noexcept{
        return fast;
    }
    void ExecutorImpl::Execute(const std::string &commands) noexcept{
        //遍历commands里面的每个指令cmd
        for(const auto cmd:commands)
        {
            std::unique_ptr<ICommand> cmder;//声明一个ICommand类型的智能指针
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
                cmder->DoOperate(*this);
            }
        }
    }
    
}